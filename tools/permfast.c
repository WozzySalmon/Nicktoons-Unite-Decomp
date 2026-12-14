/*
 * tools/permfast.c — High-speed native accelerator for tools/permute.py.
 *
 * Four self-contained subsystems compiled into build/tools/libpermfast.so:
 *   1. Wibo cc1plus.exe Fork-Server (parses headers ONCE, clones per-worker
 *      sub-servers sharing COW header pages in L3, compiles candidates/batches
 *      in isolated forked children with zero wibo/header-parse overhead).
 *   2. Exact in-memory ProDG PPC .s -> masked 32-bit instruction word encoder
 *      (matches NgcAs.exe + fncmp.Elf + masked() bit-for-bit; falls back on
 *      any unrecognized mnemonic/directive).
 *   3. Exact in-memory masked 32-bit PPC word -> simplify_objdump() decoder +
 *      exact C port of decomp-permuter's Scorer.score (difflib SequenceMatcher
 *      with autojunk=False + diff_sameline + reordering/ins/del penalties).
 *   4. Lockless shared-memory dedup hash table + atomic cross-worker stats.
 *
 * Build:
 *   gcc -O3 -march=native -shared -fPIC -pthread -Wall tools/permfast.c \
 *       -o build/tools/libpermfast.so
 */

#define _GNU_SOURCE
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/prctl.h>
#include <sys/ptrace.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/uio.h>
#include <sys/user.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

/* ============================================================================
 * PART 1: WIBO CC1PLUS.EXE FORK-SERVER + SUB-SERVER CLONER
 * ============================================================================
 *
 * Remote RWX page layout (4096 bytes):
 *   0x000..0x6FF : position-independent x86-64 fork-server stub
 *   0x800..0x87F : SavedState (registers at exact read(0, buf, count) entry)
 *   0x900..0xA8F : FsReq (400 bytes: cmd + in_path + out_path + err_path)
 *   0xC00..0xC0F : FsResp (8 bytes: pid, status)
 *   0xD00..0xFF0 : stub's private 64-bit stack
 */

struct SavedState {
    uint64_t rdi;         /* +0x00 */
    uint64_t rsi;         /* +0x08 */
    uint64_t rdx;         /* +0x10 */
    uint64_t r10;         /* +0x18 */
    uint64_t r8;          /* +0x20 */
    uint64_t r9;          /* +0x28 */
    uint64_t rbx;         /* +0x30 */
    uint64_t rbp;         /* +0x38 */
    uint64_t r12;         /* +0x40 */
    uint64_t r13;         /* +0x48 */
    uint64_t r14;         /* +0x50 */
    uint64_t r15;         /* +0x58 */
    uint64_t rsp;         /* +0x60 */
    uint64_t rip_syscall; /* +0x68 */
    uint64_t eflags;      /* +0x70 */
};

/* Must be exactly 400 bytes to match stub read(100, r15+0x900, 400). */
struct FsReq {
    int32_t  cmd;          /* 0 = compile & wait, 1 = clone sub-server, 2 = exit */
    int32_t  reserved;
    char     in_path[128]; /* +0x08: compile in_path OR sub-server req FIFO */
    char     out_path[128];/* +0x88: compile out_path OR sub-server rsp FIFO */
    char     err_path[136];/* +0x108: compile err_path (empty => /dev/null) */
};

struct FsResp {
    int32_t pid;
    int32_t status;
};

_Static_assert(sizeof(struct FsReq) == 400, "FsReq must be 400 bytes");
_Static_assert(sizeof(struct FsResp) == 8, "FsResp must be 8 bytes");

extern char pf_fs_stub_start[], pf_fs_stub_end[];
__asm__(
".text\n"
".global pf_fs_stub_start\n"
".global pf_fs_stub_end\n"
"pf_fs_stub_start:\n"
".Lpfs_loop:\n"
/* read(100, r15 + 0x900, 400) — loop for full 400 bytes */
"    xor %r13d, %r13d\n"
".Lpfs_read_more:\n"
"    xor %eax, %eax\n"              /* SYS_read = 0 */
"    mov $100, %edi\n"
"    lea 0x900(%r15,%r13,1), %rsi\n"
"    mov $400, %edx\n"
"    sub %r13d, %edx\n"
"    syscall\n"
"    cmp $-4, %rax\n"               /* -EINTR */
"    je .Lpfs_read_more\n"
"    test %rax, %rax\n"
"    jle .Lpfs_exit\n"
"    add %rax, %r13\n"
"    cmp $400, %r13\n"
"    jl .Lpfs_read_more\n"

/* Check cmd at 0x900(%r15) */
"    mov 0x900(%r15), %r14d\n"
"    cmp $2, %r14d\n"
"    je .Lpfs_exit\n"

/* fork() = SYS_fork (57) */
"    mov $57, %eax\n"
"    syscall\n"
"    test %rax, %rax\n"
"    jz .Lpfs_child\n"
"    js .Lpfs_fork_err\n"

/* Parent */
"    mov %rax, %r12\n"
"    mov %eax, 0xC00(%r15)\n"
"    movl $0, 0xC04(%r15)\n"
/* If cmd == 1 (clone sub-server), do NOT wait4; reply immediately! */
"    cmp $1, %r14d\n"
"    je .Lpfs_reply\n"

/* cmd == 0: wait4(pid, r15+0xC04, 0, NULL) */
".Lpfs_wait:\n"
"    mov $61, %eax\n"               /* SYS_wait4 = 61 */
"    mov %r12, %rdi\n"
"    lea 0xC04(%r15), %rsi\n"
"    xor %edx, %edx\n"
"    xor %r10d, %r10d\n"
"    syscall\n"
"    cmp $-4, %rax\n"
"    je .Lpfs_wait\n"
"    jmp .Lpfs_reply\n"

".Lpfs_fork_err:\n"
"    mov %eax, 0xC00(%r15)\n"
"    movl $-1, 0xC04(%r15)\n"

".Lpfs_reply:\n"
"    mov $1, %eax\n"                /* SYS_write = 1 */
"    mov $101, %edi\n"
"    lea 0xC00(%r15), %rsi\n"
"    mov $8, %edx\n"
"    syscall\n"
"    jmp .Lpfs_loop\n"

".Lpfs_exit:\n"
"    mov $231, %eax\n"              /* SYS_exit_group = 231 */
"    xor %edi, %edi\n"
"    syscall\n"

/* Child (either compile child cmd==0, or cloned sub-server cmd==1) */
".Lpfs_child:\n"
/* prctl(PR_SET_PDEATHSIG=1, SIGKILL=9, 0, 0, 0) so child dies if parent dies */
"    mov $157, %eax\n"              /* SYS_prctl = 157 */
"    mov $1, %edi\n"
"    mov $9, %esi\n"
"    xor %edx, %edx\n"
"    xor %r10d, %r10d\n"
"    xor %r8d, %r8d\n"
"    syscall\n"

"    cmp $1, %r14d\n"
"    je .Lpfs_subserver\n"

/* --- cmd == 0: Compile child --- */
/* open(in_path = r15+0x908, O_RDONLY=0, 0) */
"    mov $2, %eax\n"
"    lea 0x908(%r15), %rdi\n"
"    xor %esi, %esi\n"
"    xor %edx, %edx\n"
"    syscall\n"
"    test %rax, %rax\n"
"    js .Lpfs_child_fail\n"
"    mov %rax, %r12\n"
"    mov $33, %eax\n"               /* SYS_dup2 */
"    mov %r12, %rdi\n"
"    xor %esi, %esi\n"
"    syscall\n"
"    mov $3, %eax\n"                /* SYS_close */
"    mov %r12, %rdi\n"
"    syscall\n"

/* open(out_path = r15+0x988, O_WRONLY|O_CREAT|O_TRUNC=0x241, 0600) */
"    mov $2, %eax\n"
"    lea 0x988(%r15), %rdi\n"
"    mov $0x241, %esi\n"
"    mov $0600, %edx\n"
"    syscall\n"
"    test %rax, %rax\n"
"    js .Lpfs_child_fail\n"
"    mov %rax, %r12\n"
"    mov $33, %eax\n"
"    mov %r12, %rdi\n"
"    mov $1, %esi\n"
"    syscall\n"
"    mov $3, %eax\n"
"    mov %r12, %rdi\n"
"    syscall\n"

/* if err_path[0] != 0 (r15+0xA08): open & dup2 to fd 2 */
"    cmpb $0, 0xA08(%r15)\n"
"    je .Lpfs_no_err\n"
"    mov $2, %eax\n"
"    lea 0xA08(%r15), %rdi\n"
"    mov $0x241, %esi\n"
"    mov $0600, %edx\n"
"    syscall\n"
"    test %rax, %rax\n"
"    js .Lpfs_no_err\n"
"    mov %rax, %r12\n"
"    mov $33, %eax\n"
"    mov %r12, %rdi\n"
"    mov $2, %esi\n"
"    syscall\n"
"    mov $3, %eax\n"
"    mov %r12, %rdi\n"
"    syscall\n"
".Lpfs_no_err:\n"

/* close(100), close(101) */
"    mov $3, %eax\n"
"    mov $100, %edi\n"
"    syscall\n"
"    mov $3, %eax\n"
"    mov $101, %edi\n"
"    syscall\n"

/* Restore SavedState from r15+0x800 and jump to wibo's read(0) syscall */
"    lea 0x800(%r15), %r11\n"
"    mov 0x70(%r11), %rax\n"
"    push %rax\n"
"    popfq\n"
"    mov 0x00(%r11), %rdi\n"
"    mov 0x08(%r11), %rsi\n"
"    mov 0x10(%r11), %rdx\n"
"    mov 0x18(%r11), %r10\n"
"    mov 0x20(%r11), %r8\n"
"    mov 0x28(%r11), %r9\n"
"    mov 0x30(%r11), %rbx\n"
"    mov 0x38(%r11), %rbp\n"
"    mov 0x40(%r11), %r12\n"
"    mov 0x48(%r11), %r13\n"
"    mov 0x50(%r11), %r14\n"
"    mov 0x58(%r11), %r15\n"
"    mov 0x60(%r11), %rsp\n"
"    mov 0x68(%r11), %r11\n"
"    xor %eax, %eax\n"
"    jmp *%r11\n"

/* --- cmd == 1: Cloned sub-server --- */
".Lpfs_subserver:\n"
/* Close master's ctrl fds 100, 101 first */
"    mov $3, %eax\n"
"    mov $100, %edi\n"
"    syscall\n"
"    mov $3, %eax\n"
"    mov $101, %edi\n"
"    syscall\n"
/* Open req FIFO (r15+0x908, O_RDWR=2 so open never blocks) -> dup2 to 100 */
"    mov $2, %eax\n"
"    lea 0x908(%r15), %rdi\n"
"    mov $2, %esi\n"                /* O_RDWR = 2 */
"    xor %edx, %edx\n"
"    syscall\n"
"    test %rax, %rax\n"
"    js .Lpfs_child_fail\n"
"    mov %rax, %r12\n"
"    mov $33, %eax\n"
"    mov %r12, %rdi\n"
"    mov $100, %esi\n"
"    syscall\n"
"    cmp $100, %r12\n"
"    je .Lpfs_sub_out\n"
"    mov $3, %eax\n"
"    mov %r12, %rdi\n"
"    syscall\n"
".Lpfs_sub_out:\n"
/* Open rsp FIFO (r15+0x988, O_RDWR=2) -> dup2 to 101 */
"    mov $2, %eax\n"
"    lea 0x988(%r15), %rdi\n"
"    mov $2, %esi\n"
"    xor %edx, %edx\n"
"    syscall\n"
"    test %rax, %rax\n"
"    js .Lpfs_child_fail\n"
"    mov %rax, %r12\n"
"    mov $33, %eax\n"
"    mov %r12, %rdi\n"
"    mov $101, %esi\n"
"    syscall\n"
"    cmp $101, %r12\n"
"    je .Lpfs_sub_go\n"
"    mov $3, %eax\n"
"    mov %r12, %rdi\n"
"    syscall\n"
".Lpfs_sub_go:\n"
"    jmp .Lpfs_loop\n"

".Lpfs_child_fail:\n"
"    mov $231, %eax\n"
"    mov $99, %edi\n"
"    syscall\n"
"pf_fs_stub_end:\n"
);

typedef struct {
    pid_t pid;
    int req_fd;
    int rsp_fd;
    int in_pipe_w;  /* only master holds these; -1 for sub-servers */
    int out_pipe_r;
    int is_master;
    char req_fifo[128];
    char rsp_fifo[128];
} PfForkServer;

struct PipeWriterArgs {
    int fd;
    const char *buf;
    size_t len;
    atomic_int done;
};

static void *pipe_writer_thread(void *arg) {
    struct PipeWriterArgs *a = arg;
    size_t off = 0;
    while (off < a->len) {
        ssize_t n = write(a->fd, a->buf + off, a->len - off);
        if (n < 0) {
            if (errno == EINTR) continue;
            break;
        }
        off += (size_t)n;
    }
    atomic_store_explicit(&a->done, 1, memory_order_release);
    return NULL;
}

static void *pipe_drainer_thread(void *arg) {
    int fd = *(int *)arg;
    char buf[4096];
    while (read(fd, buf, sizeof(buf)) > 0) {}
    return NULL;
}

static int ptrace_write_mem(pid_t pid, uint64_t addr, const void *data, size_t len) {
    struct iovec local = { (void *)data, len };
    struct iovec remote = { (void *)addr, len };
    ssize_t n = process_vm_writev(pid, &local, 1, &remote, 1, 0);
    return (n == (ssize_t)len) ? 0 : -1;
}

static int write_full(int fd, const void *buf, size_t len) {
    const char *p = buf;
    while (len > 0) {
        ssize_t n = write(fd, p, len);
        if (n < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        p += n;
        len -= (size_t)n;
    }
    return 0;
}

static int read_full_timeout(int fd, void *buf, size_t len, int timeout_ms) {
    char *p = buf;
    while (len > 0) {
        if (timeout_ms >= 0) {
            struct pollfd pfd = { .fd = fd, .events = POLLIN };
            int pr = poll(&pfd, 1, timeout_ms);
            if (pr == 0) return -2; /* timeout */
            if (pr < 0) {
                if (errno == EINTR) continue;
                return -1;
            }
        }
        ssize_t n = read(fd, p, len);
        if (n < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (n == 0) return -1;
        p += n;
        len -= (size_t)n;
    }
    return 0;
}

PfForkServer *pf_fs_start_master(const char *preamble_path, char *const wibo_argv[],
                                 const char *sn_ngc_path, const char *tmp_dir) {
    FILE *fp = fopen(preamble_path, "rb");
    if (!fp) return NULL;
    fseek(fp, 0, SEEK_END);
    size_t plen = (size_t)ftell(fp);
    fseek(fp, 0, SEEK_SET);
    const char *fence = "\nextern int __nu_fs_fence;\n";
    size_t flen = strlen(fence);
    char *pbuf = malloc(plen + flen);
    if (!pbuf) { fclose(fp); return NULL; }
    if (plen > 0 && fread(pbuf, 1, plen, fp) != plen) {
        fclose(fp); free(pbuf); return NULL;
    }
    fclose(fp);
    memcpy(pbuf + plen, fence, flen);
    plen += flen;

    int in_pipe[2], out_pipe[2], ctrl_req[2], ctrl_rsp[2];
    if (pipe(in_pipe) || pipe(out_pipe) || pipe(ctrl_req) || pipe(ctrl_rsp)) {
        free(pbuf);
        return NULL;
    }

    pid_t pid = fork();
    if (pid < 0) {
        free(pbuf);
        return NULL;
    }
    if (pid == 0) {
        prctl(PR_SET_PDEATHSIG, SIGKILL);
        if (sn_ngc_path && sn_ngc_path[0]) setenv("SN_NGC_PATH", sn_ngc_path, 1);
        if (tmp_dir && tmp_dir[0]) {
            setenv("TMP", tmp_dir, 1);
            setenv("TEMP", tmp_dir, 1);
            setenv("TMPDIR", tmp_dir, 1);
        }
        dup2(in_pipe[0], 0);
        dup2(out_pipe[1], 1);
        int dn = open("/dev/null", O_WRONLY);
        if (dn >= 0) { dup2(dn, 2); close(dn); }
        dup2(ctrl_req[0], 100);
        dup2(ctrl_rsp[1], 101);
        close(in_pipe[0]); close(in_pipe[1]);
        close(out_pipe[0]); close(out_pipe[1]);
        close(ctrl_req[0]); close(ctrl_req[1]);
        close(ctrl_rsp[0]); close(ctrl_rsp[1]);
        if (ptrace(PTRACE_TRACEME, 0, 0, 0) < 0) _exit(1);
        raise(SIGSTOP);
        execv(wibo_argv[0], wibo_argv);
        _exit(127);
    }
    close(in_pipe[0]);
    close(out_pipe[1]);
    close(ctrl_req[0]);
    close(ctrl_rsp[1]);

    int status = 0;
    if (waitpid(pid, &status, 0) < 0 || !WIFSTOPPED(status)) goto fail;
    ptrace(PTRACE_SETOPTIONS, pid, 0, PTRACE_O_TRACESYSGOOD | PTRACE_O_TRACEEXEC);

    struct PipeWriterArgs wargs = { .fd = in_pipe[1], .buf = pbuf, .len = plen, .done = 0 };
    pthread_t wtid, dtid;
    pthread_create(&wtid, NULL, pipe_writer_thread, &wargs);
    pthread_create(&dtid, NULL, pipe_drainer_thread, &out_pipe[0]);

    int seen_exec = 0;
    int hooked = 0;
    struct user_regs_struct orig_regs;
    ptrace(PTRACE_SYSCALL, pid, 0, 0);
    while (1) {
        if (waitpid(pid, &status, 0) < 0) break;
        if (WIFEXITED(status) || WIFSIGNALED(status)) break;
        if ((status >> 8) == (SIGTRAP | (PTRACE_EVENT_EXEC << 8))) {
            seen_exec = 1;
            ptrace(PTRACE_SYSCALL, pid, 0, 0);
            continue;
        }
        int sig = WSTOPSIG(status);
        if (sig == (SIGTRAP | 0x80)) {
            if (!seen_exec) {
                ptrace(PTRACE_SYSCALL, pid, 0, 0);
                continue;
            }
            struct user_regs_struct regs;
            ptrace(PTRACE_GETREGS, pid, 0, &regs);
            if ((int64_t)regs.rax == -ENOSYS &&
                regs.orig_rax == SYS_read && regs.rdi == 0 &&
                atomic_load_explicit(&wargs.done, memory_order_acquire)) {
                int avail = 0;
                ioctl(in_pipe[1], FIONREAD, &avail);
                if (avail == 0) {
                    orig_regs = regs;
                    hooked = 1;
                    break;
                }
            }
            ptrace(PTRACE_SYSCALL, pid, 0, 0);
        } else {
            ptrace(PTRACE_SYSCALL, pid, 0, sig);
        }
    }

    if (!hooked) {
        kill(pid, SIGKILL);
        waitpid(pid, &status, 0);
        close(in_pipe[1]);
        close(out_pipe[0]);
        pthread_join(wtid, NULL);
        pthread_join(dtid, NULL);
        goto fail_closed;
    }

    /* Hijack syscall-enter to SYS_mmap(0, 4096, RWX, PRIVATE|ANON, -1, 0) */
    struct user_regs_struct mregs = orig_regs;
    mregs.orig_rax = SYS_mmap;
    mregs.rax = SYS_mmap;
    mregs.rdi = 0;
    mregs.rsi = 4096;
    mregs.rdx = PROT_READ | PROT_WRITE | PROT_EXEC;
    mregs.r10 = MAP_PRIVATE | MAP_ANONYMOUS;
    mregs.r8  = (uint64_t)-1;
    mregs.r9  = 0;
    ptrace(PTRACE_SETREGS, pid, 0, &mregs);
    ptrace(PTRACE_SYSCALL, pid, 0, 0);
    waitpid(pid, &status, 0);
    ptrace(PTRACE_GETREGS, pid, 0, &mregs);
    uint64_t page = mregs.rax;
    if ((int64_t)page < 0 && (int64_t)page > -4096) {
        kill(pid, SIGKILL);
        waitpid(pid, &status, 0);
        close(in_pipe[1]);
        close(out_pipe[0]);
        pthread_join(wtid, NULL);
        pthread_join(dtid, NULL);
        goto fail_closed;
    }

    size_t stub_len = (size_t)(pf_fs_stub_end - pf_fs_stub_start);
    struct SavedState st = {
        .rdi = orig_regs.rdi, .rsi = orig_regs.rsi, .rdx = orig_regs.rdx,
        .r10 = orig_regs.r10, .r8  = orig_regs.r8,  .r9  = orig_regs.r9,
        .rbx = orig_regs.rbx, .rbp = orig_regs.rbp, .r12 = orig_regs.r12,
        .r13 = orig_regs.r13, .r14 = orig_regs.r14, .r15 = orig_regs.r15,
        .rsp = orig_regs.rsp, .rip_syscall = orig_regs.rip - 2,
        .eflags = orig_regs.eflags,
    };
    if (ptrace_write_mem(pid, page, pf_fs_stub_start, stub_len) < 0 ||
        ptrace_write_mem(pid, page + 0x800, &st, sizeof(st)) < 0) {
        kill(pid, SIGKILL);
        waitpid(pid, &status, 0);
        close(in_pipe[1]);
        close(out_pipe[0]);
        pthread_join(wtid, NULL);
        pthread_join(dtid, NULL);
        goto fail_closed;
    }

    mregs.rip = page;
    mregs.r15 = page;
    mregs.rsp = page + 0xF80;
    ptrace(PTRACE_SETREGS, pid, 0, &mregs);
    ptrace(PTRACE_DETACH, pid, 0, 0);

    /* Writer is already done; join it. Detach drainer since out_pipe stays open until master exits. */
    pthread_join(wtid, NULL);
    pthread_detach(dtid);
    free(pbuf);

    PfForkServer *fs = calloc(1, sizeof(*fs));
    fs->pid = pid;
    fs->req_fd = ctrl_req[1];
    fs->rsp_fd = ctrl_rsp[0];
    fs->in_pipe_w = in_pipe[1];
    fs->out_pipe_r = out_pipe[0];
    fs->is_master = 1;
    return fs;

fail:
    kill(pid, SIGKILL);
    waitpid(pid, &status, 0);
    close(in_pipe[1]);
    close(out_pipe[0]);
fail_closed:
    close(ctrl_req[1]);
    close(ctrl_rsp[0]);
    free(pbuf);
    return NULL;
}

/* Clone an independent worker fork-server from master using two FIFOs in fifo_dir.
 * Returns a handle the caller can use or pass to a worker via req_fifo/rsp_fifo paths. */
int pf_fs_clone_worker(PfForkServer *master, const char *req_fifo, const char *rsp_fifo) {
    unlink(req_fifo);
    unlink(rsp_fifo);
    if (mkfifo(req_fifo, 0600) < 0 || mkfifo(rsp_fifo, 0600) < 0) return -1;
    struct FsReq req;
    memset(&req, 0, sizeof(req));
    req.cmd = 1;
    snprintf(req.in_path, sizeof(req.in_path), "%s", req_fifo);
    snprintf(req.out_path, sizeof(req.out_path), "%s", rsp_fifo);
    if (write_full(master->req_fd, &req, sizeof(req)) < 0) return -1;
    struct FsResp resp;
    if (read_full_timeout(master->rsp_fd, &resp, sizeof(resp), 10000) < 0) return -1;
    return resp.pid;
}

PfForkServer *pf_fs_attach_worker(int pid, const char *req_fifo, const char *rsp_fifo) {
    /* Open both FIFOs O_RDWR to avoid open() ordering deadlocks. */
    int req_fd = open(req_fifo, O_RDWR);
    if (req_fd < 0) return NULL;
    int rsp_fd = open(rsp_fifo, O_RDWR);
    if (rsp_fd < 0) { close(req_fd); return NULL; }
    PfForkServer *fs = calloc(1, sizeof(*fs));
    fs->pid = pid;
    fs->req_fd = req_fd;
    fs->rsp_fd = rsp_fd;
    fs->in_pipe_w = -1;
    fs->out_pipe_r = -1;
    fs->is_master = 0;
    snprintf(fs->req_fifo, sizeof(fs->req_fifo), "%s", req_fifo);
    snprintf(fs->rsp_fifo, sizeof(fs->rsp_fifo), "%s", rsp_fifo);
    return fs;
}

int pf_fs_compile_start(PfForkServer *fs, const char *in_path, const char *out_path,
                        const char *err_path) {
    struct FsReq req;
    memset(&req, 0, sizeof(req));
    req.cmd = 0;
    snprintf(req.in_path, sizeof(req.in_path), "%s", in_path);
    snprintf(req.out_path, sizeof(req.out_path), "%s", out_path);
    if (err_path && err_path[0]) {
        snprintf(req.err_path, sizeof(req.err_path), "%s", err_path);
    }
    return write_full(fs->req_fd, &req, sizeof(req));
}

int pf_fs_compile_wait(PfForkServer *fs, int timeout_ms) {
    struct FsResp resp;
    int r = read_full_timeout(fs->rsp_fd, &resp, sizeof(resp), timeout_ms);
    if (r < 0) return r; /* -2 = timeout, -1 = broken pipe */
    if (WIFEXITED(resp.status)) return WEXITSTATUS(resp.status);
    return 128 + (WIFSIGNALED(resp.status) ? WTERMSIG(resp.status) : 1);
}

int pf_fs_compile(PfForkServer *fs, const char *in_path, const char *out_path,
                  const char *err_path, int timeout_ms) {
    if (pf_fs_compile_start(fs, in_path, out_path, err_path) < 0) return -1;
    return pf_fs_compile_wait(fs, timeout_ms);
}

void pf_fs_close(PfForkServer *fs) {
    if (!fs) return;
    struct FsReq req;
    memset(&req, 0, sizeof(req));
    req.cmd = 2;
    (void)write_full(fs->req_fd, &req, sizeof(req));
    close(fs->req_fd);
    close(fs->rsp_fd);
    if (fs->is_master) {
        if (fs->in_pipe_w >= 0) close(fs->in_pipe_w);
        if (fs->out_pipe_r >= 0) close(fs->out_pipe_r);
        int st;
        if (fs->pid > 0) {
            /* Give it 50ms to exit cleanly, else SIGKILL */
            for (int i = 0; i < 50; i++) {
                if (waitpid(fs->pid, &st, WNOHANG) != 0) break;
                usleep(1000);
            }
            kill(fs->pid, SIGKILL);
            waitpid(fs->pid, &st, 0);
        }
    } else {
        if (fs->pid > 0) kill(fs->pid, SIGTERM);
        if (fs->req_fifo[0]) unlink(fs->req_fifo);
        if (fs->rsp_fifo[0]) unlink(fs->rsp_fifo);
    }
    free(fs);
}

/* ============================================================================
 * PART 2: EXACT IN-MEMORY PRODG PPC .S -> MASKED 32-BIT PPC WORDS ASSEMBLER
 * ============================================================================
 */

static inline uint32_t enc_d(uint32_t op, uint32_t rd, uint32_t ra, int32_t d) {
    return (op << 26) | ((rd & 31) << 21) | ((ra & 31) << 16) | ((uint32_t)d & 0xFFFFu);
}

static inline uint32_t enc_x(uint32_t op, uint32_t a, uint32_t b, uint32_t c, uint32_t xo, uint32_t rc) {
    return (op << 26) | ((a & 31) << 21) | ((b & 31) << 16) | ((c & 31) << 11) | ((xo & 0x3FFu) << 1) | (rc & 1u);
}

static inline uint32_t enc_xo(uint32_t op, uint32_t d, uint32_t a, uint32_t b, uint32_t oe, uint32_t xo, uint32_t rc) {
    return (op << 26) | ((d & 31) << 21) | ((a & 31) << 16) | ((b & 31) << 11) | ((oe & 1u) << 10) | ((xo & 0x1FFu) << 1) | (rc & 1u);
}

static inline uint32_t enc_a(uint32_t op, uint32_t d, uint32_t a, uint32_t b, uint32_t c, uint32_t xo, uint32_t rc) {
    return (op << 26) | ((d & 31) << 21) | ((a & 31) << 16) | ((b & 31) << 11) | ((c & 31) << 6) | ((xo & 31u) << 1) | (rc & 1u);
}

static inline uint32_t enc_m(uint32_t op, uint32_t rs, uint32_t ra, uint32_t rb_sh, uint32_t mb, uint32_t me, uint32_t rc) {
    return (op << 26) | ((rs & 31) << 21) | ((ra & 31) << 16) | ((rb_sh & 31) << 11) | ((mb & 31) << 6) | ((me & 31) << 1) | (rc & 1u);
}

static inline uint32_t enc_xl(uint32_t op, uint32_t bo, uint32_t bi, uint32_t bb, uint32_t xo, uint32_t lk) {
    return (op << 26) | ((bo & 31) << 21) | ((bi & 31) << 16) | ((bb & 31) << 11) | ((xo & 0x3FFu) << 1) | (lk & 1u);
}

typedef struct {
    char name[32];
    int32_t offset; /* byte offset from function start */
} LocalLabel;

static int parse_int_token(const char *s, int64_t *out) {
    while (*s == ' ' || *s == '\t') s++;
    if (!*s) return 0;
    char *end = NULL;
    int64_t v = strtoll(s, &end, 0);
    while (end && (*end == ' ' || *end == '\t')) end++;
    if (!end || *end != '\0') return 0;
    *out = v;
    return 1;
}

static int parse_reg(const char *s, uint32_t *out) {
    while (*s == ' ' || *s == '\t') s++;
    if (*s == 'r' || *s == 'f' || *s == 'R' || *s == 'F') s++;
    int64_t v = 0;
    if (!parse_int_token(s, &v) || v < 0 || v > 31) return 0;
    *out = (uint32_t)v;
    return 1;
}

static int parse_cr(const char *s, uint32_t *out) {
    while (*s == ' ' || *s == '\t') s++;
    if ((s[0] == 'c' || s[0] == 'C') && (s[1] == 'r' || s[1] == 'R')) s += 2;
    int64_t v = 0;
    if (!parse_int_token(s, &v) || v < 0 || v > 7) return 0;
    *out = (uint32_t)v;
    return 1;
}

/* Split comma-separated operands (in-place on scratch copy), respecting parens. */
static int split_ops(char *s, char *ops[], int max_ops) {
    int n = 0;
    while (*s == ' ' || *s == '\t') s++;
    if (!*s) return 0;
    while (*s && n < max_ops) {
        while (*s == ' ' || *s == '\t') s++;
        ops[n++] = s;
        int depth = 0;
        while (*s) {
            if (*s == '(') depth++;
            else if (*s == ')') depth--;
            else if (*s == ',' && depth == 0) {
                *s++ = '\0';
                break;
            }
            s++;
        }
        /* rtrim ops[n-1] */
        char *e = ops[n - 1] + strlen(ops[n - 1]);
        while (e > ops[n - 1] && (e[-1] == ' ' || e[-1] == '\t')) *--e = '\0';
    }
    return n;
}

/* Parse d(rA), handling @l / @ha / @h / @sda21 relocations!
 * reloc_kind: 0=none, 1=addr16 (@l/@ha/@h), 2=sda21 */
static int parse_mem_op(const char *s, int32_t *out_d, uint32_t *out_ra, int *out_reloc) {
    const char *lp = strchr(s, '(');
    if (!lp) return 0;
    const char *rp = strchr(lp + 1, ')');
    if (!rp) return 0;
    char dstr[512], rstr[32];
    size_t dlen = (size_t)(lp - s);
    size_t rlen = (size_t)(rp - lp - 1);
    if (dlen >= sizeof(dstr) || rlen >= sizeof(rstr)) return 0;
    memcpy(dstr, s, dlen); dstr[dlen] = '\0';
    memcpy(rstr, lp + 1, rlen); rstr[rlen] = '\0';
    if (!parse_reg(rstr, out_ra)) return 0;

    if (strstr(dstr, "@sda21")) {
        *out_d = 0;
        *out_ra = 0; /* masked sda21 zeros bits 0..20 (ra + d) */
        *out_reloc = 2;
        return 1;
    }
    if (strstr(dstr, "@l") || strstr(dstr, "@ha") || strstr(dstr, "@h")) {
        *out_d = 0;
        *out_reloc = 1;
        return 1;
    }
    int64_t v = 0;
    if (!parse_int_token(dstr, &v)) return 0;
    *out_d = (int32_t)v;
    *out_reloc = 0;
    return 1;
}

/* Parse immediate that may have @ha/@h/@l/@sda21 relocation. */
static int parse_imm_reloc(const char *s, int32_t *out_imm, int *out_reloc) {
    if (strstr(s, "@sda21")) { *out_imm = 0; *out_reloc = 2; return 1; }
    if (strstr(s, "@ha") || strstr(s, "@h") || strstr(s, "@l")) {
        *out_imm = 0; *out_reloc = 1; return 1;
    }
    int64_t v = 0;
    if (!parse_int_token(s, &v)) return 0;
    *out_imm = (int32_t)v;
    *out_reloc = 0;
    return 1;
}

/* Convert 32-bit PPC bitmask (like 0xff or 0xf0000000) to (MB, ME). */
static int mask_to_mb_me(uint32_t mask, uint32_t *mb, uint32_t *me) {
    if (mask == 0) return 0;
    if (mask == 0xFFFFFFFFu) { *mb = 0; *me = 31; return 1; }
    /* Find contiguous 1s (possibly wrapping around bit 31->0) */
    int transitions = 0;
    int start = -1, end = -1;
    for (int i = 0; i < 32; i++) {
        int cur = (mask >> (31 - i)) & 1;
        int prev = (mask >> (31 - ((i + 31) & 31))) & 1;
        if (cur && !prev) { start = i; transitions++; }
        if (!cur && prev) { end = (i + 31) & 31; transitions++; }
    }
    if (transitions != 2 || start < 0 || end < 0) return 0;
    *mb = (uint32_t)start;
    *me = (uint32_t)end;
    return 1;
}

static int find_local_label(const LocalLabel *labels, int n_labels, const char *name, int32_t *out_off) {
    for (int i = 0; i < n_labels; i++) {
        if (strcmp(labels[i].name, name) == 0) {
            *out_off = labels[i].offset;
            return 1;
        }
    }
    return 0;
}

/* Encode one ProDG PPC assembly line into its exact masked 32-bit word.
 * Returns 1 on success, 0 if unsupported (triggers fallback to NgcAs). */
static int encode_ppc_line(const char *mnem, char *ops[], int nops,
                           int32_t cur_off, const char *fn_sym,
                           const LocalLabel *labels, int n_labels,
                           uint32_t *out_word) {
    uint32_t r0, r1, r2, r3, cr;
    int32_t imm;
    int reloc = 0;
    int64_t v0, v1, v2;

    /* Determine trailing '.' (Rc) if present */
    size_t mlen = strlen(mnem);
    uint32_t rc = (mlen > 1 && mnem[mlen - 1] == '.') ? 1u : 0u;
    char base[24];
    if (mlen >= sizeof(base)) return 0;
    memcpy(base, mnem, mlen - rc);
    base[mlen - rc] = '\0';

    /* --- Most common load/store D-form (opcodes 32..55) --- */
    if (!rc && nops == 2) {
        uint32_t dop = 0;
        if (strcmp(base, "lwz") == 0) dop = 32;
        else if (strcmp(base, "lwzu") == 0) dop = 33;
        else if (strcmp(base, "lbz") == 0) dop = 34;
        else if (strcmp(base, "lbzu") == 0) dop = 35;
        else if (strcmp(base, "stw") == 0) dop = 36;
        else if (strcmp(base, "stwu") == 0) dop = 37;
        else if (strcmp(base, "stb") == 0) dop = 38;
        else if (strcmp(base, "stbu") == 0) dop = 39;
        else if (strcmp(base, "lhz") == 0) dop = 40;
        else if (strcmp(base, "lhzu") == 0) dop = 41;
        else if (strcmp(base, "lha") == 0) dop = 42;
        else if (strcmp(base, "lhau") == 0) dop = 43;
        else if (strcmp(base, "sth") == 0) dop = 44;
        else if (strcmp(base, "sthu") == 0) dop = 45;
        else if (strcmp(base, "lmw") == 0) dop = 46;
        else if (strcmp(base, "stmw") == 0) dop = 47;
        else if (strcmp(base, "lfs") == 0) dop = 48;
        else if (strcmp(base, "lfsu") == 0) dop = 49;
        else if (strcmp(base, "lfd") == 0) dop = 50;
        else if (strcmp(base, "lfdu") == 0) dop = 51;
        else if (strcmp(base, "stfs") == 0) dop = 52;
        else if (strcmp(base, "stfsu") == 0) dop = 53;
        else if (strcmp(base, "stfd") == 0) dop = 54;
        else if (strcmp(base, "stfdu") == 0) dop = 55;
        else if (strcmp(base, "la") == 0) dop = 14;
        if (dop) {
            if (!parse_reg(ops[0], &r0)) return 0;
            if (!parse_mem_op(ops[1], &imm, &r1, &reloc)) return 0;
            *out_word = enc_d(dop, r0, r1, imm);
            return 1;
        }
    }

    /* --- li / lis --- */
    if (!rc && nops == 2 && (strcmp(base, "li") == 0 || strcmp(base, "lis") == 0)) {
        if (!parse_reg(ops[0], &r0) || !parse_imm_reloc(ops[1], &imm, &reloc)) return 0;
        *out_word = enc_d(base[2] == 's' ? 15u : 14u, r0, 0, imm);
        return 1;
    }

    /* --- addi / addis / addic / addic. / subfic / mulli / subi / subis / subic / subic. --- */
    if (nops == 3) {
        if (!rc && strcmp(base, "addi") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_imm_reloc(ops[2], &imm, &reloc)) return 0;
            if (reloc == 2) r1 = 0;
            *out_word = enc_d(14, r0, r1, imm); return 1;
        }
        if (!rc && strcmp(base, "addis") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_imm_reloc(ops[2], &imm, &reloc)) return 0;
            *out_word = enc_d(15, r0, r1, imm); return 1;
        }
        if (!rc && strcmp(base, "subi") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_imm_reloc(ops[2], &imm, &reloc)) return 0;
            *out_word = enc_d(14, r0, r1, -imm); return 1;
        }
        if (!rc && strcmp(base, "subis") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_imm_reloc(ops[2], &imm, &reloc)) return 0;
            *out_word = enc_d(15, r0, r1, -imm); return 1;
        }
        if (strcmp(base, "addic") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_imm_reloc(ops[2], &imm, &reloc)) return 0;
            *out_word = enc_d(rc ? 13u : 12u, r0, r1, imm); return 1;
        }
        if (strcmp(base, "subic") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_imm_reloc(ops[2], &imm, &reloc)) return 0;
            *out_word = enc_d(rc ? 13u : 12u, r0, r1, -imm); return 1;
        }
        if (!rc && strcmp(base, "subfic") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_imm_reloc(ops[2], &imm, &reloc)) return 0;
            *out_word = enc_d(8, r0, r1, imm); return 1;
        }
        if (!rc && strcmp(base, "mulli") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_imm_reloc(ops[2], &imm, &reloc)) return 0;
            *out_word = enc_d(7, r0, r1, imm); return 1;
        }
        /* Logical immediates: ori, oris, xori, xoris, andi., andis. (rA, rS, UIMM -> rs in bits 21..25, ra in bits 16..20!) */
        uint32_t lop = 0;
        if (!rc && strcmp(base, "ori") == 0) lop = 24;
        else if (!rc && strcmp(base, "oris") == 0) lop = 25;
        else if (!rc && strcmp(base, "xori") == 0) lop = 26;
        else if (!rc && strcmp(base, "xoris") == 0) lop = 27;
        else if (rc && strcmp(base, "andi") == 0) lop = 28;
        else if (rc && strcmp(base, "andis") == 0) lop = 29;
        if (lop) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_imm_reloc(ops[2], &imm, &reloc)) return 0;
            *out_word = enc_d(lop, r1, r0, imm); return 1;
        }
    }

    /* --- Branches: b, bl, bc, bdnz, bdz, blr, blrl, bclr, bctr, bctrl, bcctr --- */
    if (!rc && strcmp(base, "b") == 0 && nops == 1) {
        int32_t dest = 0;
        if (find_local_label(labels, n_labels, ops[0], &dest)) {
            *out_word = (18u << 26) | ((uint32_t)(dest - cur_off) & 0x03FFFFFCu);
        } else if (strcmp(ops[0], fn_sym) == 0) {
            *out_word = (18u << 26) | ((uint32_t)(0 - cur_off) & 0x03FFFFFCu);
        } else {
            *out_word = (18u << 26); /* rel24 masked */
        }
        return 1;
    }
    if (!rc && strcmp(base, "bl") == 0 && nops == 1) {
        int32_t dest = 0;
        if (find_local_label(labels, n_labels, ops[0], &dest)) {
            *out_word = (18u << 26) | ((uint32_t)(dest - cur_off) & 0x03FFFFFCu) | 1u;
        } else if (strcmp(ops[0], fn_sym) == 0) {
            *out_word = (18u << 26) | ((uint32_t)(0 - cur_off) & 0x03FFFFFCu) | 1u;
        } else {
            *out_word = (18u << 26) | 1u; /* rel24 masked */
        }
        return 1;
    }
    if (!rc && strcmp(base, "bc") == 0 && nops == 3) {
        if (!parse_int_token(ops[0], &v0) || !parse_int_token(ops[1], &v1)) return 0;
        int32_t dest = 0;
        if (find_local_label(labels, n_labels, ops[2], &dest)) {
            *out_word = (16u << 26) | (((uint32_t)v0 & 31u) << 21) | (((uint32_t)v1 & 31u) << 16)
                      | ((uint32_t)(dest - cur_off) & 0xFFFCu);
        } else {
            *out_word = (16u << 26) | (((uint32_t)v0 & 31u) << 21) | (((uint32_t)v1 & 31u) << 16);
        }
        return 1;
    }
    if (!rc && (strcmp(base, "bdnz") == 0 || strcmp(base, "bdz") == 0) && nops == 1) {
        uint32_t bo = (base[2] == 'n') ? 16u : 18u;
        int32_t dest = 0;
        if (find_local_label(labels, n_labels, ops[0], &dest)) {
            *out_word = (16u << 26) | (bo << 21) | ((uint32_t)(dest - cur_off) & 0xFFFCu);
        } else {
            *out_word = (16u << 26) | (bo << 21);
        }
        return 1;
    }
    if (!rc && strcmp(base, "blr") == 0 && nops == 0)  { *out_word = 0x4E800020u; return 1; }
    if (!rc && strcmp(base, "blrl") == 0 && nops == 0) { *out_word = 0x4E800021u; return 1; }
    if (!rc && strcmp(base, "bctr") == 0 && nops == 0) { *out_word = 0x4E800420u; return 1; }
    if (!rc && strcmp(base, "bctrl") == 0 && nops == 0){ *out_word = 0x4E800421u; return 1; }
    if (!rc && strcmp(base, "bclr") == 0 && nops == 2) {
        if (!parse_int_token(ops[0], &v0) || !parse_int_token(ops[1], &v1)) return 0;
        *out_word = enc_xl(19, (uint32_t)v0, (uint32_t)v1, 0, 16, 0); return 1;
    }
    if (!rc && strcmp(base, "bclrl") == 0 && nops == 2) {
        if (!parse_int_token(ops[0], &v0) || !parse_int_token(ops[1], &v1)) return 0;
        *out_word = enc_xl(19, (uint32_t)v0, (uint32_t)v1, 0, 16, 1); return 1;
    }
    if (!rc && strcmp(base, "bcctr") == 0 && nops == 2) {
        if (!parse_int_token(ops[0], &v0) || !parse_int_token(ops[1], &v1)) return 0;
        *out_word = enc_xl(19, (uint32_t)v0, (uint32_t)v1, 0, 528, 0); return 1;
    }
    if (!rc && strcmp(base, "bcctrl") == 0 && nops == 2) {
        if (!parse_int_token(ops[0], &v0) || !parse_int_token(ops[1], &v1)) return 0;
        *out_word = enc_xl(19, (uint32_t)v0, (uint32_t)v1, 0, 528, 1); return 1;
    }
    if (!rc && strcmp(base, "nop") == 0 && nops == 0) { *out_word = 0x60000000u; return 1; }

    /* --- Compares --- */
    if (!rc && (strcmp(base, "cmpwi") == 0 || strcmp(base, "cmplwi") == 0)) {
        uint32_t op = (base[3] == 'l') ? 10u : 11u;
        if (nops == 3) {
            if (!parse_cr(ops[0], &cr) || !parse_reg(ops[1], &r1) || !parse_imm_reloc(ops[2], &imm, &reloc)) return 0;
        } else if (nops == 2) {
            cr = 0;
            if (!parse_reg(ops[0], &r1) || !parse_imm_reloc(ops[1], &imm, &reloc)) return 0;
        } else return 0;
        *out_word = (op << 26) | (cr << 23) | (r1 << 16) | ((uint32_t)imm & 0xFFFFu);
        return 1;
    }
    if (!rc && (strcmp(base, "cmpw") == 0 || strcmp(base, "cmplw") == 0)) {
        uint32_t xo = (base[3] == 'l') ? 32u : 0u;
        if (nops == 3) {
            if (!parse_cr(ops[0], &cr) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0;
        } else if (nops == 2) {
            cr = 0;
            if (!parse_reg(ops[0], &r1) || !parse_reg(ops[1], &r2)) return 0;
        } else return 0;
        *out_word = (31u << 26) | (cr << 23) | (r1 << 16) | (r2 << 11) | (xo << 1);
        return 1;
    }
    if (!rc && (strcmp(base, "fcmpu") == 0 || strcmp(base, "fcmpo") == 0) && nops == 3) {
        if (!parse_cr(ops[0], &cr) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0;
        *out_word = (63u << 26) | (cr << 23) | (r1 << 16) | (r2 << 11) | ((base[4] == 'o' ? 32u : 0u) << 1);
        return 1;
    }

    /* --- mr / not / neg / cntlzw / extsb / extsh --- */
    if (nops == 2) {
        if (strcmp(base, "mr") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0;
            *out_word = enc_x(31, r1, r0, r1, 444, rc); return 1;
        }
        if (strcmp(base, "not") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0;
            *out_word = enc_x(31, r1, r0, r1, 124, rc); return 1;
        }
        if (strcmp(base, "neg") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0;
            *out_word = enc_xo(31, r0, r1, 0, 0, 104, rc); return 1;
        }
        if (strcmp(base, "cntlzw") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0;
            *out_word = enc_x(31, r1, r0, 0, 26, rc); return 1;
        }
        if (strcmp(base, "extsb") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0;
            *out_word = enc_x(31, r1, r0, 0, 954, rc); return 1;
        }
        if (strcmp(base, "extsh") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0;
            *out_word = enc_x(31, r1, r0, 0, 922, rc); return 1;
        }
        if (strcmp(base, "addze") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0;
            *out_word = enc_xo(31, r0, r1, 0, 0, 202, rc); return 1;
        }
        if (strcmp(base, "addme") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0;
            *out_word = enc_xo(31, r0, r1, 0, 0, 234, rc); return 1;
        }
        if (strcmp(base, "subfze") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0;
            *out_word = enc_xo(31, r0, r1, 0, 0, 200, rc); return 1;
        }
        if (strcmp(base, "subfme") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0;
            *out_word = enc_xo(31, r0, r1, 0, 0, 232, rc); return 1;
        }
        /* FP unary: fmr, fneg, fabs, fnabs, frsp, fctiw, fctiwz, frsqrte, fres */
        if (strcmp(base, "fmr") == 0)    { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0; *out_word = enc_x(63, r0, 0, r1, 72, rc); return 1; }
        if (strcmp(base, "fneg") == 0)   { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0; *out_word = enc_x(63, r0, 0, r1, 40, rc); return 1; }
        if (strcmp(base, "fabs") == 0)   { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0; *out_word = enc_x(63, r0, 0, r1, 264, rc); return 1; }
        if (strcmp(base, "fnabs") == 0)  { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0; *out_word = enc_x(63, r0, 0, r1, 136, rc); return 1; }
        if (strcmp(base, "frsp") == 0)   { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0; *out_word = enc_x(63, r0, 0, r1, 12, rc); return 1; }
        if (strcmp(base, "fctiw") == 0)  { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0; *out_word = enc_x(63, r0, 0, r1, 14, rc); return 1; }
        if (strcmp(base, "fctiwz") == 0) { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0; *out_word = enc_x(63, r0, 0, r1, 15, rc); return 1; }
        if (strcmp(base, "frsqrte") == 0){ if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0; *out_word = enc_a(63, r0, 0, r1, 0, 26, rc); return 1; }
        if (strcmp(base, "fres") == 0)   { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1)) return 0; *out_word = enc_a(59, r0, 0, r1, 0, 24, rc); return 1; }
        /* CR / SPR moves */
        if (!rc && strcmp(base, "mcrf") == 0) {
            if (!parse_cr(ops[0], &r0) || !parse_cr(ops[1], &r1)) return 0;
            *out_word = (19u << 26) | (r0 << 23) | (r1 << 18); return 1;
        }
        if (!rc && strcmp(base, "mtcrf") == 0) {
            if (!parse_int_token(ops[0], &v0) || !parse_reg(ops[1], &r1)) return 0;
            *out_word = (31u << 26) | (r1 << 21) | (((uint32_t)v0 & 0xFFu) << 12) | (144u << 1); return 1;
        }
    }

    /* --- 1-operand SPR / CR moves --- */
    if (!rc && nops == 1) {
        if (!parse_reg(ops[0], &r0)) return 0;
        if (strcmp(base, "mflr") == 0)  { *out_word = enc_x(31, r0, 8, 0, 339, 0); return 1; }
        if (strcmp(base, "mtlr") == 0)  { *out_word = enc_x(31, r0, 8, 0, 467, 0); return 1; }
        if (strcmp(base, "mfctr") == 0) { *out_word = enc_x(31, r0, 9, 0, 339, 0); return 1; }
        if (strcmp(base, "mtctr") == 0) { *out_word = enc_x(31, r0, 9, 0, 467, 0); return 1; }
        if (strcmp(base, "mfxer") == 0) { *out_word = enc_x(31, r0, 1, 0, 339, 0); return 1; }
        if (strcmp(base, "mtxer") == 0) { *out_word = enc_x(31, r0, 1, 0, 467, 0); return 1; }
        if (strcmp(base, "mfcr") == 0)  { *out_word = enc_x(31, r0, 0, 0, 19, 0); return 1; }
        if (strcmp(base, "mtcr") == 0)  { *out_word = (31u << 26) | (r0 << 21) | (0xFFu << 12) | (144u << 1); return 1; }
    }

    /* --- 3-operand integer arithmetic XO-form (rD, rA, rB) --- */
    if (nops == 3) {
        uint32_t xo = 0;
        if (strcmp(base, "add") == 0) xo = 266;
        else if (strcmp(base, "addc") == 0) xo = 10;
        else if (strcmp(base, "adde") == 0) xo = 138;
        else if (strcmp(base, "subf") == 0) xo = 40;
        else if (strcmp(base, "subfc") == 0) xo = 8;
        else if (strcmp(base, "subfe") == 0) xo = 136;
        else if (strcmp(base, "mullw") == 0) xo = 235;
        else if (strcmp(base, "mulhw") == 0) xo = 75;
        else if (strcmp(base, "mulhwu") == 0) xo = 11;
        else if (strcmp(base, "divw") == 0) xo = 491;
        else if (strcmp(base, "divwu") == 0) xo = 459;
        if (xo) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0;
            *out_word = enc_xo(31, r0, r1, r2, 0, xo, rc); return 1;
        }
        /* sub rD, rA, rB == subf rD, rB, rA */
        if (strcmp(base, "sub") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0;
            *out_word = enc_xo(31, r0, r2, r1, 0, 40, rc); return 1;
        }

        /* 3-operand logical / shift X-form (rA, rS, rB -> rs in 21..25, ra in 16..20, rb in 11..15!) */
        uint32_t lxo = 0;
        if (strcmp(base, "and") == 0) lxo = 28;
        else if (strcmp(base, "andc") == 0) lxo = 60;
        else if (strcmp(base, "or") == 0) lxo = 444;
        else if (strcmp(base, "orc") == 0) lxo = 412;
        else if (strcmp(base, "xor") == 0) lxo = 316;
        else if (strcmp(base, "eqv") == 0) lxo = 284;
        else if (strcmp(base, "nand") == 0) lxo = 476;
        else if (strcmp(base, "nor") == 0) lxo = 124;
        else if (strcmp(base, "slw") == 0) lxo = 24;
        else if (strcmp(base, "srw") == 0) lxo = 536;
        else if (strcmp(base, "sraw") == 0) lxo = 792;
        if (lxo) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0;
            *out_word = enc_x(31, r1, r0, r2, lxo, rc); return 1;
        }
        /* srawi rA, rS, SH */
        if (strcmp(base, "srawi") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_int_token(ops[2], &v0)) return 0;
            *out_word = enc_x(31, r1, r0, (uint32_t)v0, 824, rc); return 1;
        }
        /* Indexed loads / stores (rD/rS, rA, rB) */
        if (!rc) {
            uint32_t ixo = 0;
            if (strcmp(base, "lwzx") == 0) ixo = 23;
            else if (strcmp(base, "lwzux") == 0) ixo = 55;
            else if (strcmp(base, "lbzx") == 0) ixo = 87;
            else if (strcmp(base, "lbzux") == 0) ixo = 119;
            else if (strcmp(base, "lhzx") == 0) ixo = 279;
            else if (strcmp(base, "lhzux") == 0) ixo = 311;
            else if (strcmp(base, "lhax") == 0) ixo = 343;
            else if (strcmp(base, "lhaux") == 0) ixo = 375;
            else if (strcmp(base, "stwx") == 0) ixo = 151;
            else if (strcmp(base, "stwux") == 0) ixo = 183;
            else if (strcmp(base, "stbx") == 0) ixo = 215;
            else if (strcmp(base, "stbux") == 0) ixo = 247;
            else if (strcmp(base, "sthx") == 0) ixo = 407;
            else if (strcmp(base, "sthux") == 0) ixo = 439;
            else if (strcmp(base, "lfsx") == 0) ixo = 535;
            else if (strcmp(base, "lfsux") == 0) ixo = 567;
            else if (strcmp(base, "lfdx") == 0) ixo = 599;
            else if (strcmp(base, "lfdux") == 0) ixo = 631;
            else if (strcmp(base, "stfsx") == 0) ixo = 663;
            else if (strcmp(base, "stfsux") == 0) ixo = 695;
            else if (strcmp(base, "stfdx") == 0) ixo = 727;
            else if (strcmp(base, "stfdux") == 0) ixo = 759;
            else if (strcmp(base, "lwbrx") == 0) ixo = 534;
            else if (strcmp(base, "lhbrx") == 0) ixo = 790;
            else if (strcmp(base, "stwbrx") == 0) ixo = 662;
            else if (strcmp(base, "sthbrx") == 0) ixo = 918;
            if (ixo) {
                if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0;
                *out_word = enc_x(31, r0, r1, r2, ixo, 0); return 1;
            }
        }
        /* FP 3-operand A-form: fadd/fsub/fdiv/fmul + single variants */
        if (strcmp(base, "fadd") == 0)  { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0; *out_word = enc_a(63, r0, r1, r2, 0, 21, rc); return 1; }
        if (strcmp(base, "fsub") == 0)  { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0; *out_word = enc_a(63, r0, r1, r2, 0, 20, rc); return 1; }
        if (strcmp(base, "fdiv") == 0)  { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0; *out_word = enc_a(63, r0, r1, r2, 0, 18, rc); return 1; }
        if (strcmp(base, "fmul") == 0)  { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0; *out_word = enc_a(63, r0, r1, 0, r2, 25, rc); return 1; }
        if (strcmp(base, "fadds") == 0) { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0; *out_word = enc_a(59, r0, r1, r2, 0, 21, rc); return 1; }
        if (strcmp(base, "fsubs") == 0) { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0; *out_word = enc_a(59, r0, r1, r2, 0, 20, rc); return 1; }
        if (strcmp(base, "fdivs") == 0) { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0; *out_word = enc_a(59, r0, r1, r2, 0, 18, rc); return 1; }
        if (strcmp(base, "fmuls") == 0) { if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0; *out_word = enc_a(59, r0, r1, 0, r2, 25, rc); return 1; }

        /* CR logical ops (crD, crA, crB) */
        if (!rc) {
            uint32_t cxo = 0;
            if (strcmp(base, "crand") == 0) cxo = 257;
            else if (strcmp(base, "crandc") == 0) cxo = 129;
            else if (strcmp(base, "creqv") == 0) cxo = 289;
            else if (strcmp(base, "crnand") == 0) cxo = 225;
            else if (strcmp(base, "crnor") == 0) cxo = 33;
            else if (strcmp(base, "cror") == 0) cxo = 449;
            else if (strcmp(base, "crorc") == 0) cxo = 417;
            else if (strcmp(base, "crxor") == 0) cxo = 193;
            if (cxo) {
                if (!parse_int_token(ops[0], &v0) || !parse_int_token(ops[1], &v1) || !parse_int_token(ops[2], &v2)) return 0;
                *out_word = enc_xl(19, (uint32_t)v0, (uint32_t)v1, (uint32_t)v2, cxo, 0); return 1;
            }
        }

        /* Rotate extended mnemonics: slwi, srwi, clrlwi, clrrwi, rotlwi, rotrwi, rotlw */
        if (strcmp(base, "slwi") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_int_token(ops[2], &v0)) return 0;
            *out_word = enc_m(21, r1, r0, (uint32_t)v0, 0, (uint32_t)(31 - v0), rc); return 1;
        }
        if (strcmp(base, "srwi") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_int_token(ops[2], &v0)) return 0;
            *out_word = enc_m(21, r1, r0, (uint32_t)((32 - v0) & 31), (uint32_t)v0, 31, rc); return 1;
        }
        if (strcmp(base, "clrlwi") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_int_token(ops[2], &v0)) return 0;
            *out_word = enc_m(21, r1, r0, 0, (uint32_t)v0, 31, rc); return 1;
        }
        if (strcmp(base, "clrrwi") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_int_token(ops[2], &v0)) return 0;
            *out_word = enc_m(21, r1, r0, 0, 0, (uint32_t)(31 - v0), rc); return 1;
        }
        if (strcmp(base, "rotlwi") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_int_token(ops[2], &v0)) return 0;
            *out_word = enc_m(21, r1, r0, (uint32_t)v0, 0, 31, rc); return 1;
        }
        if (strcmp(base, "rotrwi") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_int_token(ops[2], &v0)) return 0;
            *out_word = enc_m(21, r1, r0, (uint32_t)((32 - v0) & 31), 0, 31, rc); return 1;
        }
        if (strcmp(base, "rotlw") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) || !parse_reg(ops[2], &r2)) return 0;
            *out_word = enc_m(23, r1, r0, r2, 0, 31, rc); return 1;
        }
    }

    /* --- 4-operand FP fused multiply-add + fsel: fmadd(s), fmsub(s), fnmadd(s), fnmsub(s), fsel --- */
    if (nops == 4) {
        uint32_t fop = 0, fxo = 0;
        if (strcmp(base, "fmadd") == 0)   { fop = 63; fxo = 29; }
        else if (strcmp(base, "fmsub") == 0)  { fop = 63; fxo = 28; }
        else if (strcmp(base, "fnmadd") == 0) { fop = 63; fxo = 31; }
        else if (strcmp(base, "fnmsub") == 0) { fop = 63; fxo = 30; }
        else if (strcmp(base, "fmadds") == 0) { fop = 59; fxo = 29; }
        else if (strcmp(base, "fmsubs") == 0) { fop = 59; fxo = 28; }
        else if (strcmp(base, "fnmadds") == 0){ fop = 59; fxo = 31; }
        else if (strcmp(base, "fnmsubs") == 0){ fop = 59; fxo = 30; }
        else if (strcmp(base, "fsel") == 0)   { fop = 63; fxo = 23; }
        if (fop) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) ||
                !parse_reg(ops[2], &r2) || !parse_reg(ops[3], &r3)) return 0;
            /* Note A-form: fmadd frD, frA, frC, frB -> a=frA, b=frB, c=frC!
             * fsel frD, frA, frC, frB -> same operand order! */
            *out_word = enc_a(fop, r0, r1, r3, r2, fxo, rc); return 1;
        }
        /* 4-operand rlwinm / rlwimi / rlwnm with bitmask */
        if (strcmp(base, "rlwinm") == 0 || strcmp(base, "rlwimi") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) ||
                !parse_int_token(ops[2], &v0) || !parse_int_token(ops[3], &v1)) return 0;
            uint32_t mb, me;
            if (!mask_to_mb_me((uint32_t)v1, &mb, &me)) return 0;
            *out_word = enc_m(base[4] == 'm' ? 20u : 21u, r1, r0, (uint32_t)v0, mb, me, rc);
            return 1;
        }
        if (strcmp(base, "rlwnm") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) ||
                !parse_reg(ops[2], &r2) || !parse_int_token(ops[3], &v1)) return 0;
            uint32_t mb, me;
            if (!mask_to_mb_me((uint32_t)v1, &mb, &me)) return 0;
            *out_word = enc_m(23, r1, r0, r2, mb, me, rc);
            return 1;
        }
    }

    /* --- 5-operand rlwinm / rlwimi / rlwnm --- */
    if (nops == 5) {
        if (strcmp(base, "rlwinm") == 0 || strcmp(base, "rlwimi") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) ||
                !parse_int_token(ops[2], &v0) || !parse_int_token(ops[3], &v1) || !parse_int_token(ops[4], &v2)) return 0;
            *out_word = enc_m(base[4] == 'm' ? 20u : 21u, r1, r0, (uint32_t)v0, (uint32_t)v1, (uint32_t)v2, rc);
            return 1;
        }
        if (strcmp(base, "rlwnm") == 0) {
            if (!parse_reg(ops[0], &r0) || !parse_reg(ops[1], &r1) ||
                !parse_reg(ops[2], &r2) || !parse_int_token(ops[3], &v1) || !parse_int_token(ops[4], &v2)) return 0;
            *out_word = enc_m(23, r1, r0, r2, (uint32_t)v1, (uint32_t)v2, rc);
            return 1;
        }
    }

    return 0;
}

typedef struct {
    const char *start;
    size_t len;
} LineSlice;

/* Assemble one function `sym_name` from a ProDG .s buffer into masked 32-bit PPC words.
 * Returns n_words (>=0), -1 if symbol not found, -2 if unsupported instruction/directive. */
int pf_ppc_assemble_fn(const char *s_buf, size_t s_len, const char *sym_name,
                       uint32_t *out_words, int max_words) {
    size_t sym_len = strlen(sym_name);
    const char *p = s_buf;
    const char *end = s_buf + s_len;

    /* Find "\n<sym_name>:" or start "<sym_name>:" */
    const char *fn_body_start = NULL;
    while (p < end) {
        const char *nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        const char *ls = p;
        while (ls < le && (*ls == ' ' || *ls == '\t')) ls++;
        const char *lt = le;
        while (lt > ls && (lt[-1] == '\r' || lt[-1] == ' ' || lt[-1] == '\t')) lt--;
        if ((size_t)(lt - ls) == sym_len + 1 && lt[-1] == ':' && memcmp(ls, sym_name, sym_len) == 0) {
            fn_body_start = nl ? (nl + 1) : end;
            break;
        }
        p = nl ? (nl + 1) : end;
    }
    if (!fn_body_start) return -1;

    /* Pass 1: collect instruction line slices and local labels up to `.size <sym_name>` */
    LocalLabel labels[512];
    int n_labels = 0;
    LineSlice insns[4096];
    int n_insns = 0;

    p = fn_body_start;
    while (p < end) {
        const char *nl = memchr(p, '\n', (size_t)(end - p));
        const char *le = nl ? nl : end;
        const char *ls = p;
        while (ls < le && (*ls == ' ' || *ls == '\t')) ls++;
        const char *lt = le;
        while (lt > ls && (lt[-1] == '\r' || lt[-1] == ' ' || lt[-1] == '\t')) lt--;
        size_t llen = (size_t)(lt - ls);
        p = nl ? (nl + 1) : end;

        if (llen == 0) continue;
        /* Check for #APP (inline asm) -> bail to fallback */
        if (llen >= 4 && memcmp(ls, "#APP", 4) == 0) return -2;
        /* Strip trailing # comment */
        const char *hash = memchr(ls, '#', llen);
        if (hash) {
            lt = hash;
            while (lt > ls && (lt[-1] == ' ' || lt[-1] == '\t')) lt--;
            llen = (size_t)(lt - ls);
            if (llen == 0) continue;
        }

        /* End of function: .size <sym_name>,... or .section */
        if (ls[0] == '.') {
            if (llen > 5 && memcmp(ls, ".size", 5) == 0) {
                /* Check if this .size mentions sym_name */
                if (memmem(ls, llen, sym_name, sym_len) != NULL) break;
                continue;
            }
            if (llen > 8 && memcmp(ls, ".section", 8) == 0) break;
            if (lt[-1] == ':') {
                /* Local label e.g. .L2911: */
                size_t nlen = llen - 1;
                if (n_labels < 512 && nlen < sizeof(labels[0].name)) {
                    memcpy(labels[n_labels].name, ls, nlen);
                    labels[n_labels].name[nlen] = '\0';
                    labels[n_labels].offset = n_insns * 4;
                    n_labels++;
                }
                continue;
            }
            /* Ignore harmless debug/align directives, bail on data directives (.long/.byte/.word/.space) */
            if ((llen >= 5 && memcmp(ls, ".long", 5) == 0) ||
                (llen >= 5 && memcmp(ls, ".word", 5) == 0) ||
                (llen >= 5 && memcmp(ls, ".byte", 5) == 0) ||
                (llen >= 6 && memcmp(ls, ".short", 6) == 0) ||
                (llen >= 6 && memcmp(ls, ".space", 6) == 0) ||
                (llen >= 6 && memcmp(ls, ".4byte", 6) == 0)) {
                return -2;
            }
            continue;
        }
        /* Another non-local label ends function */
        if (lt[-1] == ':') break;

        if (n_insns >= max_words || n_insns >= 4096) return -2;
        insns[n_insns].start = ls;
        insns[n_insns].len = llen;
        n_insns++;
    }

    /* Pass 2: encode each instruction */
    char line_buf[1024];
    for (int i = 0; i < n_insns; i++) {
        if (insns[i].len >= sizeof(line_buf)) return -2;
        memcpy(line_buf, insns[i].start, insns[i].len);
        line_buf[insns[i].len] = '\0';
        char *sp = line_buf;
        while (*sp && *sp != ' ' && *sp != '\t') sp++;
        char *ops_str = sp;
        if (*sp) { *sp++ = '\0'; ops_str = sp; }
        char *ops[8];
        int nops = split_ops(ops_str, ops, 8);
        if (!encode_ppc_line(line_buf, ops, nops, i * 4, sym_name, labels, n_labels, &out_words[i])) {
            return -2;
        }
    }
    return n_insns;
}

/* ============================================================================
 * PART 3: EXACT MASKED PPC WORD -> SIMPLIFY_OBJDUMP DECODER + EXACT C SCORER
 * ============================================================================
 */

static inline int32_t sext16(uint32_t v) { return (int32_t)(int16_t)(v & 0xFFFFu); }
static inline int32_t sext26(uint32_t v) { return ((int32_t)(v << 6)) >> 6; }

static void fmt_crbit(char *dst, uint32_t bit) {
    static const char *const names[4] = {"lt", "gt", "eq", "so"};
    if (bit < 4) {
        strcpy(dst, names[bit]);
    } else {
        sprintf(dst, "4*cr%u+%s", bit >> 2, names[bit & 3]);
    }
}

/* Format signed/unsigned integer as objdump prints it, then apply simplify_objdump's re_int:
 * In simplify_objdump: any match of `-?[0-9]+` of length >= 2 not adjacent to [a-zA-Z_]
 * is replaced by `hex(int(s))` (e.g. "16" -> "0x10", "-1" -> "-0x1", "1" -> "1", "0" -> "0"). */
static void fmt_simp_int(char *dst, int32_t v) {
    if (v >= 0 && v <= 9) {
        dst[0] = (char)('0' + v);
        dst[1] = '\0';
    } else if (v < 0) {
        sprintf(dst, "-0x%x", (unsigned)(-v));
    } else {
        sprintf(dst, "0x%x", (unsigned)v);
    }
}

/* Format objdump hex address (e.g. `168` or `2c8` or `1c`) after simplify_objdump's re_int!
 * If the hex string consists purely of digits [0-9] AND len >= 2, Python's re_int treats it
 * as a decimal integer and replaces it with hex(int(s))! Otherwise it stays unchanged. */
static void fmt_simp_hexaddr(char *dst, uint32_t addr) {
    char tmp[16];
    sprintf(tmp, "%x", addr);
    size_t n = strlen(tmp);
    int all_digits = (n >= 2);
    for (size_t i = 0; i < n; i++) {
        if (tmp[i] < '0' || tmp[i] > '9') { all_digits = 0; break; }
    }
    if (all_digits) {
        unsigned dec_val = (unsigned)strtoul(tmp, NULL, 10);
        sprintf(dst, "0x%x", dec_val);
    } else {
        strcpy(dst, tmp);
    }
}

static void fmt_mem(char *dst, int32_t d, uint32_t ra, int stack_diffs) {
    if (ra == 0) {
        char dbuf[20];
        fmt_simp_int(dbuf, d);
        sprintf(dst, "%s(0)", dbuf);
    } else if (ra == 1 && !stack_diffs) {
        strcpy(dst, "addr(sp)");
    } else {
        char dbuf[20];
        fmt_simp_int(dbuf, d);
        sprintf(dst, "%s(r%u)", dbuf, ra);
    }
}

static int is_ppc_branch_mnemonic(const char *m) {
    /* Exact set PPC_BRANCH_INSTRUCTIONS from decomp-permuter/src/objdump.py */
    if (m[0] != 'b') return 0;
    if (m[1] == '\0') return 1; /* "b" */
    static const char *const brs[] = {
        "beq", "beq+", "beq-", "bne", "bne+", "bne-",
        "blt", "blt+", "blt-", "ble", "ble+", "ble-",
        "bdnz", "bdnz+", "bdnz-", "bge", "bge+", "bge-",
        "bgt", "bgt+", "bgt-"
    };
    for (size_t i = 0; i < sizeof(brs)/sizeof(brs[0]); i++) {
        if (strcmp(m, brs[i]) == 0) return 1;
    }
    return 0;
}

/* Decode one masked 32-bit PPC word at byte offset `off` into exact simplify_objdump
 * mnemonic and row (`mnemonic\targs`). Returns 1 on success, 0 if unknown opcode. */
int pf_ppc_disasm_one(uint32_t w, uint32_t off, int stack_diffs, int ign_branch_targets,
                      char *out_mnem, char *out_row) {
    uint32_t op = w >> 26;
    uint32_t rd = (w >> 21) & 31;
    uint32_t ra = (w >> 16) & 31;
    uint32_t rb = (w >> 11) & 31;
    uint32_t rc = w & 1;
    const char *dot = rc ? "." : "";
    char args[80];
    args[0] = '\0';
    out_mnem[0] = '\0';

    char ibuf[24], ibuf2[24], ibuf3[24];

    switch (op) {
    case 7: /* mulli */
        strcpy(out_mnem, "mulli");
        fmt_simp_int(ibuf, sext16(w));
        sprintf(args, "r%u,r%u,%s", rd, ra, ibuf);
        break;
    case 8: /* subfic */
        strcpy(out_mnem, "subfic");
        fmt_simp_int(ibuf, sext16(w));
        sprintf(args, "r%u,r%u,%s", rd, ra, ibuf);
        break;
    case 10: /* cmplwi */
    case 11: /* cmpwi */ {
        uint32_t bf = (w >> 23) & 7;
        strcpy(out_mnem, op == 10 ? "cmplwi" : "cmpwi");
        int32_t iv = (op == 10) ? (int32_t)(w & 0xFFFFu) : sext16(w);
        fmt_simp_int(ibuf, iv);
        if (bf == 0) sprintf(args, "r%u,%s", ra, ibuf);
        else sprintf(args, "cr%u,r%u,%s", bf, ra, ibuf);
        break;
    }
    case 12: /* addic */
    case 13: /* addic. */
        strcpy(out_mnem, op == 13 ? "addic." : "addic");
        fmt_simp_int(ibuf, sext16(w));
        sprintf(args, "r%u,r%u,%s", rd, ra, ibuf);
        break;
    case 14: /* addi / li */
    case 15: /* addis / lis */
        fmt_simp_int(ibuf, sext16(w));
        if (ra == 0) {
            strcpy(out_mnem, op == 15 ? "lis" : "li");
            sprintf(args, "r%u,%s", rd, ibuf);
        } else {
            strcpy(out_mnem, op == 15 ? "addis" : "addi");
            sprintf(args, "r%u,r%u,%s", rd, ra, ibuf);
        }
        break;
    case 16: /* bc */ {
        uint32_t bo = rd, bi = ra;
        int32_t bd = (int32_t)(int16_t)(w & 0xFFFCu);
        uint32_t aa = (w >> 1) & 1;
        uint32_t lk = w & 1;
        if (aa || lk) return 0; /* rare; fallback */
        uint32_t target = off + (uint32_t)bd;
        uint32_t crf = bi >> 2;
        uint32_t cc = bi & 3;
        /* Prediction hint from objdump -M gekko:
         * bit 0 of bo is y (hint bit): if y==1, '+' for forward (bd>=0) or '-' for backward (bd<0)?
         * Actually in PowerPC: y=0 means default (backward=taken, forward=not-taken -> no suffix);
         * y=1 means reverse prediction: '+' if bd>=0, '-' if bd<0! */
        const char *hint = (bo & 1) ? (bd < 0 ? "-" : "+") : "";
        uint32_t bo_base = bo & ~1u;
        if (bo_base == 16 && bi == 0) {
            sprintf(out_mnem, "bdnz%s", hint);
            if (ign_branch_targets) strcpy(args, "<target>");
            else fmt_simp_hexaddr(args, target);
        } else if (bo_base == 18 && bi == 0) {
            sprintf(out_mnem, "bdz%s", hint);
            fmt_simp_hexaddr(args, target);
        } else if (bo_base == 12 || bo_base == 4) {
            static const char *const t_names[4] = {"blt", "bgt", "beq", "bso"};
            static const char *const f_names[4] = {"bge", "ble", "bne", "bns"};
            const char *base_m = (bo_base == 12) ? t_names[cc] : f_names[cc];
            sprintf(out_mnem, "%s%s", base_m, hint);
            char tstr[24];
            if (ign_branch_targets && is_ppc_branch_mnemonic(out_mnem)) strcpy(tstr, "<target>");
            else fmt_simp_hexaddr(tstr, target);
            if (crf == 0) strcpy(args, tstr);
            else sprintf(args, "cr%u,%s", crf, tstr);
        } else {
            return 0; /* fallback for unusual bc */
        }
        break;
    }
    case 18: /* b / bl */ {
        int32_t li = sext26(w & 0x03FFFFFCu);
        uint32_t aa = (w >> 1) & 1;
        uint32_t lk = w & 1;
        if (aa) return 0;
        uint32_t target = off + (uint32_t)li;
        strcpy(out_mnem, lk ? "bl" : "b");
        if (!lk && ign_branch_targets) strcpy(args, "<target>");
        else fmt_simp_hexaddr(args, target);
        break;
    }
    case 19: /* XL-form */ {
        uint32_t xo = (w >> 1) & 0x3FFu;
        uint32_t lk = w & 1;
        if (xo == 0 && !lk) { /* mcrf */
            strcpy(out_mnem, "mcrf");
            sprintf(args, "cr%u,cr%u", (w >> 23) & 7, (w >> 18) & 7);
        } else if (xo == 16) { /* bclr */
            uint32_t bo = rd, bi = ra;
            const char *l = lk ? "l" : "";
            if (bo == 20 && bi == 0) {
                sprintf(out_mnem, "blr%s", l);
            } else if ((bo & ~1u) == 12 || (bo & ~1u) == 4) {
                static const char *const t_names[4] = {"blt", "bgt", "beq", "bso"};
                static const char *const f_names[4] = {"bge", "ble", "bne", "bns"};
                const char *bm = ((bo & ~1u) == 12) ? t_names[bi & 3] : f_names[bi & 3];
                const char *hint = (bo & 1) ? "+" : "";
                sprintf(out_mnem, "%slr%s%s", bm, l, hint);
                if (bi >> 2) sprintf(args, "cr%u", bi >> 2);
            } else return 0;
        } else if (xo == 528) { /* bcctr */
            if (rd == 20 && ra == 0) {
                strcpy(out_mnem, lk ? "bctrl" : "bctr");
            } else return 0;
        } else if (!lk && (xo == 257 || xo == 129 || xo == 289 || xo == 225 ||
                           xo == 33  || xo == 449 || xo == 417 || xo == 193)) {
            char c0[16], c1[16], c2[16];
            fmt_crbit(c0, rd); fmt_crbit(c1, ra); fmt_crbit(c2, rb);
            if (xo == 193 && rd == ra && ra == rb) {
                strcpy(out_mnem, "crclr"); strcpy(args, c0);
            } else if (xo == 289 && rd == ra && ra == rb) {
                strcpy(out_mnem, "crset"); strcpy(args, c0);
            } else if (xo == 449 && ra == rb) {
                strcpy(out_mnem, "crmove"); sprintf(args, "%s,%s", c0, c1);
            } else if (xo == 33 && ra == rb) {
                strcpy(out_mnem, "crnot"); sprintf(args, "%s,%s", c0, c1);
            } else {
                const char *cn = (xo==257)?"crand":(xo==129)?"crandc":(xo==289)?"creqv":
                                 (xo==225)?"crnand":(xo==33)?"crnor":(xo==449)?"cror":
                                 (xo==417)?"crorc":"crxor";
                strcpy(out_mnem, cn);
                sprintf(args, "%s,%s,%s", c0, c1, c2);
            }
        } else return 0;
        break;
    }
    case 20: /* rlwimi */ {
        uint32_t sh = rb, mb = (w >> 6) & 31, me = (w >> 1) & 31;
        sprintf(out_mnem, "rlwimi%s", dot);
        fmt_simp_int(ibuf, (int32_t)sh); fmt_simp_int(ibuf2, (int32_t)mb); fmt_simp_int(ibuf3, (int32_t)me);
        sprintf(args, "r%u,r%u,%s,%s,%s", ra, rd, ibuf, ibuf2, ibuf3);
        break;
    }
    case 21: /* rlwinm */ {
        uint32_t sh = rb, mb = (w >> 6) & 31, me = (w >> 1) & 31;
        if (mb == 0 && me == 31 - sh && sh != 0) {
            sprintf(out_mnem, "slwi%s", dot);
            fmt_simp_int(ibuf, (int32_t)sh);
            sprintf(args, "r%u,r%u,%s", ra, rd, ibuf);
        } else if (me == 31 && mb == 32 - sh && sh != 0) {
            sprintf(out_mnem, "srwi%s", dot);
            fmt_simp_int(ibuf, (int32_t)mb);
            sprintf(args, "r%u,r%u,%s", ra, rd, ibuf);
        } else if (sh == 0 && me == 31 && mb != 0) {
            sprintf(out_mnem, "clrlwi%s", dot);
            fmt_simp_int(ibuf, (int32_t)mb);
            sprintf(args, "r%u,r%u,%s", ra, rd, ibuf);
        } else if (sh == 0 && mb == 0 && me != 31) {
            sprintf(out_mnem, "clrrwi%s", dot);
            fmt_simp_int(ibuf, (int32_t)(31 - me));
            sprintf(args, "r%u,r%u,%s", ra, rd, ibuf);
        } else if (mb == 0 && me == 31) {
            sprintf(out_mnem, "rotlwi%s", dot);
            fmt_simp_int(ibuf, (int32_t)sh);
            sprintf(args, "r%u,r%u,%s", ra, rd, ibuf);
        } else {
            sprintf(out_mnem, "rlwinm%s", dot);
            fmt_simp_int(ibuf, (int32_t)sh); fmt_simp_int(ibuf2, (int32_t)mb); fmt_simp_int(ibuf3, (int32_t)me);
            sprintf(args, "r%u,r%u,%s,%s,%s", ra, rd, ibuf, ibuf2, ibuf3);
        }
        break;
    }
    case 23: /* rlwnm */ {
        uint32_t mb = (w >> 6) & 31, me = (w >> 1) & 31;
        if (mb == 0 && me == 31) {
            sprintf(out_mnem, "rotlw%s", dot);
            sprintf(args, "r%u,r%u,r%u", ra, rd, rb);
        } else {
            sprintf(out_mnem, "rlwnm%s", dot);
            fmt_simp_int(ibuf2, (int32_t)mb); fmt_simp_int(ibuf3, (int32_t)me);
            sprintf(args, "r%u,r%u,r%u,%s,%s", ra, rd, rb, ibuf2, ibuf3);
        }
        break;
    }
    case 24: case 25: case 26: case 27: case 28: case 29: {
        if (w == 0x60000000u) {
            strcpy(out_mnem, "nop");
            break;
        }
        static const char *const lnames[6] = {"ori", "oris", "xori", "xoris", "andi.", "andis."};
        strcpy(out_mnem, lnames[op - 24]);
        fmt_simp_int(ibuf, (int32_t)(w & 0xFFFFu));
        sprintf(args, "r%u,r%u,%s", ra, rd, ibuf);
        break;
    }
    case 31: {
        uint32_t xo = (w >> 1) & 0x3FFu;
        if (xo == 0 || xo == 32) { /* cmpw / cmplw */
            if (rc) return 0;
            uint32_t bf = (w >> 23) & 7;
            strcpy(out_mnem, xo == 32 ? "cmplw" : "cmpw");
            if (bf == 0) sprintf(args, "r%u,r%u", ra, rb);
            else sprintf(args, "cr%u,r%u,r%u", bf, ra, rb);
        } else if (xo == 444 && rd == rb) {
            sprintf(out_mnem, "mr%s", dot);
            sprintf(args, "r%u,r%u", ra, rd);
        } else if (xo == 124 && rd == rb) {
            sprintf(out_mnem, "not%s", dot);
            sprintf(args, "r%u,r%u", ra, rd);
        } else if (xo == 28 || xo == 60 || xo == 444 || xo == 412 || xo == 316 ||
                   xo == 284 || xo == 476 || xo == 124 || xo == 24 || xo == 536 || xo == 792) {
            const char *nm = (xo==28)?"and":(xo==60)?"andc":(xo==444)?"or":(xo==412)?"orc":
                             (xo==316)?"xor":(xo==284)?"eqv":(xo==476)?"nand":(xo==124)?"nor":
                             (xo==24)?"slw":(xo==536)?"srw":"sraw";
            sprintf(out_mnem, "%s%s", nm, dot);
            sprintf(args, "r%u,r%u,r%u", ra, rd, rb);
        } else if (xo == 824) { /* srawi */
            sprintf(out_mnem, "srawi%s", dot);
            fmt_simp_int(ibuf, (int32_t)rb);
            sprintf(args, "r%u,r%u,%s", ra, rd, ibuf);
        } else if (xo == 266 || xo == 10 || xo == 138 || xo == 40 || xo == 8 || xo == 136 ||
                   xo == 235 || xo == 75 || xo == 11 || xo == 491 || xo == 459) {
            const char *nm = (xo==266)?"add":(xo==10)?"addc":(xo==138)?"adde":(xo==40)?"subf":
                             (xo==8)?"subfc":(xo==136)?"subfe":(xo==235)?"mullw":(xo==75)?"mulhw":
                             (xo==11)?"mulhwu":(xo==491)?"divw":"divwu";
            sprintf(out_mnem, "%s%s", nm, dot);
            sprintf(args, "r%u,r%u,r%u", rd, ra, rb);
        } else if (xo == 104 || xo == 202 || xo == 234 || xo == 200 || xo == 232) {
            const char *nm = (xo==104)?"neg":(xo==202)?"addze":(xo==234)?"addme":
                             (xo==200)?"subfze":"subfme";
            sprintf(out_mnem, "%s%s", nm, dot);
            sprintf(args, "r%u,r%u", rd, ra);
        } else if (xo == 26 || xo == 954 || xo == 922) {
            const char *nm = (xo==26)?"cntlzw":(xo==954)?"extsb":"extsh";
            sprintf(out_mnem, "%s%s", nm, dot);
            sprintf(args, "r%u,r%u", ra, rd);
        } else if (!rc && xo == 19) {
            strcpy(out_mnem, "mfcr");
            sprintf(args, "r%u", rd);
        } else if (!rc && xo == 144) {
            uint32_t crm = (w >> 12) & 0xFFu;
            if (crm == 0xFFu) {
                strcpy(out_mnem, "mtcr");
                sprintf(args, "r%u", rd);
            } else {
                strcpy(out_mnem, "mtcrf");
                fmt_simp_int(ibuf, (int32_t)crm);
                sprintf(args, "%s,r%u", ibuf, rd);
            }
        } else if (!rc && (xo == 339 || xo == 467)) {
            uint32_t spr = (ra & 31) | ((rb & 31) << 5);
            const char *dir = (xo == 339) ? "mf" : "mt";
            if (spr == 8) sprintf(out_mnem, "%slr", dir);
            else if (spr == 9) sprintf(out_mnem, "%sctr", dir);
            else if (spr == 1) sprintf(out_mnem, "%sxer", dir);
            else return 0;
            sprintf(args, "r%u", rd);
        } else if (!rc) {
            const char *inm = NULL;
            int is_fp = 0;
            switch (xo) {
            case 23: inm = "lwzx"; break;   case 55: inm = "lwzux"; break;
            case 87: inm = "lbzx"; break;   case 119: inm = "lbzux"; break;
            case 279: inm = "lhzx"; break;  case 311: inm = "lhzux"; break;
            case 343: inm = "lhax"; break;  case 375: inm = "lhaux"; break;
            case 151: inm = "stwx"; break;  case 183: inm = "stwux"; break;
            case 215: inm = "stbx"; break;  case 247: inm = "stbux"; break;
            case 407: inm = "sthx"; break;  case 439: inm = "sthux"; break;
            case 534: inm = "lwbrx"; break; case 790: inm = "lhbrx"; break;
            case 662: inm = "stwbrx"; break;case 918: inm = "sthbrx"; break;
            case 535: inm = "lfsx"; is_fp = 1; break;  case 567: inm = "lfsux"; is_fp = 1; break;
            case 599: inm = "lfdx"; is_fp = 1; break;  case 631: inm = "lfdux"; is_fp = 1; break;
            case 663: inm = "stfsx"; is_fp = 1; break; case 695: inm = "stfsux"; is_fp = 1; break;
            case 727: inm = "stfdx"; is_fp = 1; break; case 759: inm = "stfdux"; is_fp = 1; break;
            default: return 0;
            }
            strcpy(out_mnem, inm);
            if (ra == 0) sprintf(args, "%c%u,0,r%u", is_fp ? 'f' : 'r', rd, rb);
            else sprintf(args, "%c%u,r%u,r%u", is_fp ? 'f' : 'r', rd, ra, rb);
        } else return 0;
        break;
    }
    case 32: case 33: case 34: case 35: case 36: case 37: case 38: case 39:
    case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47:
    case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55: {
        static const char *const ls_names[24] = {
            "lwz","lwzu","lbz","lbzu","stw","stwu","stb","stbu",
            "lhz","lhzu","lha","lhau","sth","sthu","lmw","stmw",
            "lfs","lfsu","lfd","lfdu","stfs","stfsu","stfd","stfdu"
        };
        int is_fp = (op >= 48);
        strcpy(out_mnem, ls_names[op - 32]);
        char mbuf[32];
        fmt_mem(mbuf, sext16(w), ra, stack_diffs);
        sprintf(args, "%c%u,%s", is_fp ? 'f' : 'r', rd, mbuf);
        break;
    }
    case 59: /* single-precision FP A-form */ {
        uint32_t xo = (w >> 1) & 31;
        uint32_t frc = (w >> 6) & 31;
        if (xo == 18) { sprintf(out_mnem, "fdivs%s", dot); sprintf(args, "f%u,f%u,f%u", rd, ra, rb); }
        else if (xo == 20) { sprintf(out_mnem, "fsubs%s", dot); sprintf(args, "f%u,f%u,f%u", rd, ra, rb); }
        else if (xo == 21) { sprintf(out_mnem, "fadds%s", dot); sprintf(args, "f%u,f%u,f%u", rd, ra, rb); }
        else if (xo == 24) { sprintf(out_mnem, "fres%s", dot); sprintf(args, "f%u,f%u", rd, rb); }
        else if (xo == 25) { sprintf(out_mnem, "fmuls%s", dot); sprintf(args, "f%u,f%u,f%u", rd, ra, frc); }
        else if (xo == 28) { sprintf(out_mnem, "fmsubs%s", dot); sprintf(args, "f%u,f%u,f%u,f%u", rd, ra, frc, rb); }
        else if (xo == 29) { sprintf(out_mnem, "fmadds%s", dot); sprintf(args, "f%u,f%u,f%u,f%u", rd, ra, frc, rb); }
        else if (xo == 30) { sprintf(out_mnem, "fnmsubs%s", dot); sprintf(args, "f%u,f%u,f%u,f%u", rd, ra, frc, rb); }
        else if (xo == 31) { sprintf(out_mnem, "fnmadds%s", dot); sprintf(args, "f%u,f%u,f%u,f%u", rd, ra, frc, rb); }
        else return 0;
        break;
    }
    case 63: /* double-precision FP A-form & X-form */ {
        uint32_t xo5 = (w >> 1) & 31;
        uint32_t xo10 = (w >> 1) & 0x3FFu;
        uint32_t frc = (w >> 6) & 31;
        if (xo10 == 0 || xo10 == 32) {
            if (rc) return 0;
            strcpy(out_mnem, xo10 == 32 ? "fcmpo" : "fcmpu");
            sprintf(args, "cr%u,f%u,f%u", (w >> 23) & 7, ra, rb);
        } else if (xo10 == 12) { sprintf(out_mnem, "frsp%s", dot); sprintf(args, "f%u,f%u", rd, rb); }
        else if (xo10 == 14) { sprintf(out_mnem, "fctiw%s", dot); sprintf(args, "f%u,f%u", rd, rb); }
        else if (xo10 == 15) { sprintf(out_mnem, "fctiwz%s", dot); sprintf(args, "f%u,f%u", rd, rb); }
        else if (xo10 == 40) { sprintf(out_mnem, "fneg%s", dot); sprintf(args, "f%u,f%u", rd, rb); }
        else if (xo10 == 72) { sprintf(out_mnem, "fmr%s", dot); sprintf(args, "f%u,f%u", rd, rb); }
        else if (xo10 == 136){ sprintf(out_mnem, "fnabs%s", dot); sprintf(args, "f%u,f%u", rd, rb); }
        else if (xo10 == 264){ sprintf(out_mnem, "fabs%s", dot); sprintf(args, "f%u,f%u", rd, rb); }
        else if (xo5 == 18)  { sprintf(out_mnem, "fdiv%s", dot); sprintf(args, "f%u,f%u,f%u", rd, ra, rb); }
        else if (xo5 == 20)  { sprintf(out_mnem, "fsub%s", dot); sprintf(args, "f%u,f%u,f%u", rd, ra, rb); }
        else if (xo5 == 21)  { sprintf(out_mnem, "fadd%s", dot); sprintf(args, "f%u,f%u,f%u", rd, ra, rb); }
        else if (xo5 == 23)  { sprintf(out_mnem, "fsel%s", dot); sprintf(args, "f%u,f%u,f%u,f%u", rd, ra, frc, rb); }
        else if (xo5 == 25)  { sprintf(out_mnem, "fmul%s", dot); sprintf(args, "f%u,f%u,f%u", rd, ra, frc); }
        else if (xo5 == 26)  { sprintf(out_mnem, "frsqrte%s", dot); sprintf(args, "f%u,f%u", rd, rb); }
        else if (xo5 == 28)  { sprintf(out_mnem, "fmsub%s", dot); sprintf(args, "f%u,f%u,f%u,f%u", rd, ra, frc, rb); }
        else if (xo5 == 29)  { sprintf(out_mnem, "fmadd%s", dot); sprintf(args, "f%u,f%u,f%u,f%u", rd, ra, frc, rb); }
        else if (xo5 == 30)  { sprintf(out_mnem, "fnmsub%s", dot); sprintf(args, "f%u,f%u,f%u,f%u", rd, ra, frc, rb); }
        else if (xo5 == 31)  { sprintf(out_mnem, "fnmadd%s", dot); sprintf(args, "f%u,f%u,f%u,f%u", rd, ra, frc, rb); }
        else return 0;
        break;
    }
    default:
        return 0;
    }

    sprintf(out_row, "%s\t%s", out_mnem, args);
    return 1;
}

/* --- Exact C Port of decomp-permuter Scorer (difflib.SequenceMatcher autojunk=False) --- */

#define PENALTY_INF        1000000000
#define PENALTY_STACKDIFF  1
#define PENALTY_BRANCHDIFF 1
#define PENALTY_REGALLOC   5
#define PENALTY_REORDERING 60
#define PENALTY_INSERTION  100
#define PENALTY_DELETION   100

static inline uint64_t fnv1a_str(const char *s, size_t len) {
    uint64_t h = 14695981039346656037ULL;
    for (size_t i = 0; i < len; i++) {
        h ^= (uint8_t)s[i];
        h *= 1099511628211ULL;
    }
    return h;
}

typedef struct {
    char mnem[20];
    char row[96];
    uint64_t mnem_hash;
    uint64_t row_hash;
    uint8_t is_branch;
} SimpLine;

/* b2j inverted index for target mnemonics (exact Python difflib SequenceMatcher b2j) */
typedef struct {
    uint64_t key;
    int start;
    int count;
} B2JBucket;

typedef struct {
    uint32_t *target_words;
    int target_n;
    SimpLine *target_lines;
    int target_lines_n; /* after stripping trailing nops */
    uint64_t target_asm_hash;
    int stack_diffs;
    int ign_branch_targets;

    /* Precomputed b2j for target_lines */
    int *b2j_indices;
    B2JBucket *b2j_table;
    int b2j_mask;
} PfScorer;

static void build_b2j(PfScorer *sc) {
    int n = sc->target_lines_n;
    int cap = 16;
    while (cap < n * 4) cap <<= 1;
    sc->b2j_mask = cap - 1;
    sc->b2j_table = calloc((size_t)cap, sizeof(B2JBucket));
    sc->b2j_indices = malloc((size_t)(n > 0 ? n : 1) * sizeof(int));

    /* Count occurrences of each distinct mnemonic hash */
    for (int j = 0; j < n; j++) {
        uint64_t h = sc->target_lines[j].mnem_hash | 1ULL;
        int slot = (int)(h & (uint64_t)sc->b2j_mask);
        while (sc->b2j_table[slot].key && sc->b2j_table[slot].key != h) {
            slot = (slot + 1) & sc->b2j_mask;
        }
        sc->b2j_table[slot].key = h;
        sc->b2j_table[slot].count++;
    }
    /* Prefix sum into b2j_indices */
    int off = 0;
    for (int i = 0; i < cap; i++) {
        if (sc->b2j_table[i].key) {
            sc->b2j_table[i].start = off;
            off += sc->b2j_table[i].count;
            sc->b2j_table[i].count = 0; /* reuse as write cursor */
        }
    }
    for (int j = 0; j < n; j++) {
        uint64_t h = sc->target_lines[j].mnem_hash | 1ULL;
        int slot = (int)(h & (uint64_t)sc->b2j_mask);
        while (sc->b2j_table[slot].key != h) slot = (slot + 1) & sc->b2j_mask;
        sc->b2j_indices[sc->b2j_table[slot].start + sc->b2j_table[slot].count++] = j;
    }
}

static int decode_words_to_lines(const uint32_t *words, int n_words,
                                 int stack_diffs, int ign_branch_targets,
                                 SimpLine *lines, int *out_n, uint64_t *out_hash) {
    int n = n_words;
    for (int i = 0; i < n; i++) {
        if (!pf_ppc_disasm_one(words[i], (uint32_t)(i * 4), stack_diffs, ign_branch_targets,
                               lines[i].mnem, lines[i].row)) {
            return 0;
        }
        lines[i].mnem_hash = fnv1a_str(lines[i].mnem, strlen(lines[i].mnem));
        lines[i].row_hash = fnv1a_str(lines[i].row, strlen(lines[i].row));
        lines[i].is_branch = (uint8_t)is_ppc_branch_mnemonic(lines[i].mnem);
    }
    /* Remove trailing nops (exact match to simplify_objdump) */
    while (n > 0 && strcmp(lines[n - 1].mnem, "nop") == 0) n--;
    *out_n = n;

    uint64_t h = 14695981039346656037ULL;
    for (int i = 0; i < n; i++) {
        if (i > 0) { h ^= '\n'; h *= 1099511628211ULL; }
        for (const char *p = lines[i].row; *p; p++) {
            h ^= (uint8_t)*p;
            h *= 1099511628211ULL;
        }
    }
    *out_hash = h;
    return 1;
}

PfScorer *pf_scorer_create(const uint32_t *target_words, int target_n,
                           int stack_diffs, int ign_branch_targets) {
    PfScorer *sc = calloc(1, sizeof(*sc));
    sc->target_words = malloc((size_t)(target_n > 0 ? target_n : 1) * sizeof(uint32_t));
    memcpy(sc->target_words, target_words, (size_t)target_n * sizeof(uint32_t));
    sc->target_n = target_n;
    sc->stack_diffs = stack_diffs;
    sc->ign_branch_targets = ign_branch_targets;
    sc->target_lines = malloc((size_t)(target_n > 0 ? target_n : 1) * sizeof(SimpLine));
    if (!decode_words_to_lines(target_words, target_n, stack_diffs, ign_branch_targets,
                               sc->target_lines, &sc->target_lines_n, &sc->target_asm_hash)) {
        free(sc->target_words);
        free(sc->target_lines);
        free(sc);
        return NULL;
    }
    build_b2j(sc);
    return sc;
}

void pf_scorer_free(PfScorer *sc) {
    if (!sc) return;
    free(sc->target_words);
    free(sc->target_lines);
    free(sc->b2j_indices);
    free(sc->b2j_table);
    free(sc);
}

typedef struct { int i, j, size; } MatchBlock;
typedef struct { int alo, ahi, blo, bhi; } QueueSpan;

static int cmp_match_block(const void *a, const void *b) {
    const MatchBlock *ma = a, *mb = b;
    if (ma->i != mb->i) return ma->i - mb->i;
    return ma->j - mb->j;
}

/* Exact port of Python's difflib.SequenceMatcher(autojunk=False).find_longest_match */
static void find_longest_match(const PfScorer *sc, const SimpLine *a,
                               int alo, int ahi, int blo, int bhi,
                               int *j2len_buf, int *stamp_buf, int *cur_stamp,
                               int *besti, int *bestj, int *bestsize) {
    int bi = alo, bj = blo, bs = 0;
    int tn = sc->target_lines_n;
    int *prev_len = j2len_buf;
    int *curr_len = j2len_buf + tn;
    int *prev_st  = stamp_buf;
    int *curr_st  = stamp_buf + tn;
    int prev_stamp = -1;

    for (int i = alo; i < ahi; i++) {
        int new_stamp = ++(*cur_stamp);
        uint64_t h = a[i].mnem_hash | 1ULL;
        int slot = (int)(h & (uint64_t)sc->b2j_mask);
        while (sc->b2j_table[slot].key && sc->b2j_table[slot].key != h) {
            slot = (slot + 1) & sc->b2j_mask;
        }
        if (sc->b2j_table[slot].key == h) {
            int start = sc->b2j_table[slot].start;
            int cnt = sc->b2j_table[slot].count;
            for (int t = 0; t < cnt; t++) {
                int j = sc->b2j_indices[start + t];
                if (j < blo) continue;
                if (j >= bhi) break;
                int k = (j > 0 && prev_st[j - 1] == prev_stamp) ? (prev_len[j - 1] + 1) : 1;
                curr_len[j] = k;
                curr_st[j] = new_stamp;
                if (k > bs) {
                    bi = i - k + 1;
                    bj = j - k + 1;
                    bs = k;
                }
            }
        }
        int *tl = prev_len; prev_len = curr_len; curr_len = tl;
        int *ts = prev_st;  prev_st  = curr_st;  curr_st  = ts;
        prev_stamp = new_stamp;
    }
    *besti = bi;
    *bestj = bj;
    *bestsize = bs;
}

/* Exact port of Scorer.diff_sameline (when has_symbol == False, which is always true for our masked objects) */
static void diff_sameline(const SimpLine *old_line, const SimpLine *new_line,
                          int stack_diffs, int ign_branch_targets,
                          int *num_stack, int *num_branch, int *num_reg) {
    if (old_line->row_hash == new_line->row_hash && strcmp(old_line->row, new_line->row) == 0) {
        return;
    }
    int ignore_last = 0;
    if (stack_diffs) {
        /* Match (?<=,)(-?[0-9]+|-?0x[0-9a-f]+)\(r1\) */
        const char *o_sp = strstr(old_line->row, "(r1)");
        const char *n_sp = strstr(new_line->row, "(r1)");
        if (o_sp && n_sp) {
            const char *oc = o_sp;
            while (oc > old_line->row && oc[-1] != ',') oc--;
            const char *nc = n_sp;
            while (nc > new_line->row && nc[-1] != ',') nc--;
            if (oc > old_line->row && nc > new_line->row) {
                char ob[32], nb[32];
                size_t ol = (size_t)(o_sp - oc), nl = (size_t)(n_sp - nc);
                if (ol < sizeof(ob) && nl < sizeof(nb)) {
                    memcpy(ob, oc, ol); ob[ol] = '\0';
                    memcpy(nb, nc, nl); nb[nl] = '\0';
                    int64_t ov = 0, nv = 0;
                    if (parse_int_token(ob, &ov) && parse_int_token(nb, &nv)) {
                        *num_stack += (int)(ov > nv ? (ov - nv) : (nv - ov));
                        ignore_last = 1;
                    }
                }
            }
        }
    }
    if (!ign_branch_targets && old_line->is_branch &&
        strcmp(old_line->mnem, new_line->mnem) == 0) {
        const char *oc = strrchr(old_line->row, ',');
        const char *nc = strrchr(new_line->row, ',');
        const char *ot = oc ? oc + 1 : old_line->row;
        const char *nt = nc ? nc + 1 : new_line->row;
        if (strcmp(ot, nt) != 0) {
            (*num_branch)++;
            ignore_last = 1;
        }
    }

    /* Split fields on ',', splitting final field on '(' */
    char obuf[96], nbuf[96];
    const char *otab = strchr(old_line->row, '\t');
    const char *ntab = strchr(new_line->row, '\t');
    const char *oa = (otab && otab[1]) ? otab + 1 : "";
    const char *na = (ntab && ntab[1]) ? ntab + 1 : "";
    strcpy(obuf, oa);
    strcpy(nbuf, na);

    char *ofields[12], *nfields[12];
    int no = 0, nn = 0;
    if (obuf[0]) {
        char *p = obuf;
        while (no < 10) {
            ofields[no++] = p;
            char *c = strchr(p, ',');
            if (!c) break;
            *c = '\0'; p = c + 1;
        }
    }
    if (nbuf[0]) {
        char *p = nbuf;
        while (nn < 10) {
            nfields[nn++] = p;
            char *c = strchr(p, ',');
            if (!c) break;
            *c = '\0'; p = c + 1;
        }
    }
    if (ignore_last) {
        if (no > 0) no--;
        if (nn > 0) nn--;
    } else {
        if (no > 0) {
            char *lp = strchr(ofields[no - 1], '(');
            if (lp && no < 12) { *lp = '\0'; ofields[no++] = lp + 1; }
        }
        if (nn > 0) {
            char *lp = strchr(nfields[nn - 1], '(');
            if (lp && nn < 12) { *lp = '\0'; nfields[nn++] = lp + 1; }
        }
    }
    int mn = no < nn ? no : nn;
    for (int k = 0; k < mn; k++) {
        if (strcmp(nfields[k], ofields[k]) != 0) (*num_reg)++;
    }
    *num_reg += (no > nn ? (no - nn) : (nn - no));
}

typedef struct {
    uint64_t hash;
    const char *str;
    int ins;
    int del;
} DiffCountEntry;

static void diff_count_add(DiffCountEntry *tab, int mask, uint64_t hash, const char *str, int is_ins) {
    uint64_t k = hash | 1ULL;
    int slot = (int)(k & (uint64_t)mask);
    while (tab[slot].hash) {
        if (tab[slot].hash == k && strcmp(tab[slot].str, str) == 0) {
            if (is_ins) tab[slot].ins++; else tab[slot].del++;
            return;
        }
        slot = (slot + 1) & mask;
    }
    tab[slot].hash = k;
    tab[slot].str = str;
    tab[slot].ins = is_ins ? 1 : 0;
    tab[slot].del = is_ins ? 0 : 1;
}

/* Score candidate masked PPC words. Returns 0 on success, -2 if unknown opcode (fallback). */
int pf_scorer_score_words(const PfScorer *sc, const uint32_t *cand_words, int cand_n,
                          int32_t *out_score, uint64_t *out_hash) {
    /* Ultra-fast exact-match check (~0.2 us!) */
    if (cand_n == sc->target_n &&
        (cand_n == 0 || memcmp(cand_words, sc->target_words, (size_t)cand_n * sizeof(uint32_t)) == 0)) {
        *out_score = 0;
        *out_hash = sc->target_asm_hash;
        return 0;
    }
    if (cand_n > 4096) return -2;

    SimpLine cand_lines_stack[512];
    SimpLine *cand_lines = (cand_n <= 512) ? cand_lines_stack : malloc((size_t)cand_n * sizeof(SimpLine));
    int cn = 0;
    uint64_t chash = 0;
    if (!decode_words_to_lines(cand_words, cand_n, sc->stack_diffs, sc->ign_branch_targets,
                               cand_lines, &cn, &chash)) {
        if (cand_lines != cand_lines_stack) free(cand_lines);
        return -2;
    }
    *out_hash = chash;

    int tn = sc->target_lines_n;
    /* SequenceMatcher get_matching_blocks (ping-pong buffers of size 2 * tn) */
    int j2len_stack[1024], stamp_stack[1024];
    int *j2len = (tn <= 512) ? j2len_stack : malloc((size_t)(tn > 0 ? tn * 2 : 2) * sizeof(int));
    int *j2len_stamp = (tn <= 512) ? stamp_stack : calloc((size_t)(tn > 0 ? tn * 2 : 2), sizeof(int));
    if (tn <= 512) memset(j2len_stamp, 0, (size_t)(tn * 2) * sizeof(int));
    int cur_stamp = 0;

    QueueSpan q[4096];
    int qn = 0;
    q[qn++] = (QueueSpan){0, cn, 0, tn};

    MatchBlock blocks[4096];
    int bn = 0;

    while (qn > 0) {
        QueueSpan sp = q[--qn];
        int i, j, k;
        find_longest_match(sc, cand_lines, sp.alo, sp.ahi, sp.blo, sp.bhi,
                           j2len, j2len_stamp, &cur_stamp, &i, &j, &k);
        if (k > 0) {
            if (bn < 4095) blocks[bn++] = (MatchBlock){i, j, k};
            if (sp.alo < i && sp.blo < j && qn < 4095) {
                q[qn++] = (QueueSpan){sp.alo, i, sp.blo, j};
            }
            if (i + k < sp.ahi && j + k < sp.bhi && qn < 4095) {
                q[qn++] = (QueueSpan){i + k, sp.ahi, j + k, sp.bhi};
            }
        }
    }
    if (j2len != j2len_stack) { free(j2len); free(j2len_stamp); }

    qsort(blocks, (size_t)bn, sizeof(MatchBlock), cmp_match_block);

    /* Collapse adjacent blocks + sentinel (cn, tn, 0) */
    MatchBlock merged[4096];
    int mn = 0;
    int i1 = 0, j1 = 0, k1 = 0;
    for (int idx = 0; idx < bn; idx++) {
        int i2 = blocks[idx].i, j2 = blocks[idx].j, k2 = blocks[idx].size;
        if (i1 + k1 == i2 && j1 + k1 == j2) {
            k1 += k2;
        } else {
            if (k1) merged[mn++] = (MatchBlock){i1, j1, k1};
            i1 = i2; j1 = j2; k1 = k2;
        }
    }
    if (k1) merged[mn++] = (MatchBlock){i1, j1, k1};
    merged[mn++] = (MatchBlock){cn, tn, 0};

    /* Walk opcodes exactly like Scorer.score */
    int num_stack = 0, num_branch = 0, num_reg = 0;
    int num_reord = 0, num_ins = 0, num_del = 0;

    int cap = 64;
    int max_diff_items = cn + tn + 4;
    while (cap < max_diff_items * 2) cap <<= 1;
    DiffCountEntry tab_stack[512];
    DiffCountEntry *tab = (cap <= 512) ? tab_stack : calloc((size_t)cap, sizeof(DiffCountEntry));
    if (cap <= 512) memset(tab, 0, (size_t)cap * sizeof(DiffCountEntry));
    int mask = cap - 1;

    int ci = 0, cj = 0;
    for (int idx = 0; idx < mn; idx++) {
        int ai = merged[idx].i, bj = merged[idx].j, sz = merged[idx].size;
        /* Non-equal region [ci..ai) vs [cj..bj) */
        for (int k = ci; k < ai; k++) {
            diff_count_add(tab, mask, cand_lines[k].row_hash, cand_lines[k].row, 1);
        }
        for (int k = cj; k < bj; k++) {
            diff_count_add(tab, mask, sc->target_lines[k].row_hash, sc->target_lines[k].row, 0);
        }
        /* Equal region of length sz */
        for (int k = 0; k < sz; k++) {
            diff_sameline(&sc->target_lines[bj + k], &cand_lines[ai + k],
                          sc->stack_diffs, sc->ign_branch_targets,
                          &num_stack, &num_branch, &num_reg);
        }
        ci = ai + sz;
        cj = bj + sz;
    }

    for (int s = 0; s < cap; s++) {
        if (!tab[s].hash) continue;
        int ins = tab[s].ins, del = tab[s].del;
        int common = ins < del ? ins : del;
        num_ins += ins - common;
        num_del += del - common;
        num_reord += common;
    }

    if (tab != tab_stack) free(tab);
    if (cand_lines != cand_lines_stack) free(cand_lines);

    *out_score = num_stack * PENALTY_STACKDIFF
               + num_branch * PENALTY_BRANCHDIFF
               + num_reg * PENALTY_REGALLOC
               + num_reord * PENALTY_REORDERING
               + num_ins * PENALTY_INSERTION
               + num_del * PENALTY_DELETION;
    return 0;
}

/* Score a batch of K compiled functions from a single .s file and optional stderr file.
 * out_status[i]: 0 = scored, 1 = compile error (PENALTY_INF), 2 = needs fallback (NgcAs/individual).
 * Returns 0 on success, -1 on I/O error. */
int pf_scorer_score_batch_files(const PfScorer *sc, const char *s_path, const char *err_path,
                                int cc1_rc, int k, const char *sym_prefix, const char *method_tag,
                                int32_t *out_scores, uint64_t *out_hashes, int32_t *out_status) {
    /* First determine which slots had errors if cc1_rc != 0 */
    uint8_t slot_err[128];
    memset(slot_err, 0, sizeof(slot_err));
    int unattributed_err = 0;
    int first_undecl_slot = 999999;

    if (cc1_rc != 0) {
        FILE *ef = err_path ? fopen(err_path, "rb") : NULL;
        if (!ef) {
            unattributed_err = 1;
        } else {
            char line[512];
            int cur_slot = -1;
            int saw_any_err = 0;
            size_t tag_len = method_tag ? strlen(method_tag) : 0;
            while (fgets(line, sizeof(line), ef)) {
                /* GCC 2.95 prints: "In method `... Method_p3(...)'" or "In function `... Fn_p3(...)'" */
                if (strstr(line, "In method `") || strstr(line, "In function `") ||
                    strstr(line, "At top level:")) {
                    cur_slot = -1;
                    if (tag_len > 0) {
                        const char *m = strstr(line, method_tag);
                        if (m) {
                            char *endp = NULL;
                            long idx = strtol(m + tag_len, &endp, 10);
                            if (endp > m + tag_len && idx >= 0 && idx < k && idx < 128) {
                                cur_slot = (int)idx;
                            }
                        }
                    }
                    continue;
                }
                /* Warning lines don't cause non-zero exit */
                if (strstr(line, "warning:")) continue;
                /* Real error line */
                if (strchr(line, ':')) {
                    saw_any_err = 1;
                    if (cur_slot >= 0) {
                        slot_err[cur_slot] = 1;
                        /* GCC 2.95 binds undeclared identifiers to error_mark_node at file scope,
                         * which can suppress errors in later functions referencing the same name! */
                        if (strstr(line, "undeclared") && cur_slot < first_undecl_slot) {
                            first_undecl_slot = cur_slot;
                        }
                    } else {
                        unattributed_err = 1;
                    }
                }
            }
            fclose(ef);
            if (!saw_any_err) unattributed_err = 1;
        }
    }

    if (unattributed_err) {
        /* If k == 1, it's simply a compile error for slot 0! */
        if (k == 1) {
            out_scores[0] = PENALTY_INF;
            out_hashes[0] = 0;
            out_status[0] = 1;
            return 0;
        }
        /* For k > 1, mark all non-errored slots as needing individual retry so no false errors occur */
        for (int i = 0; i < k; i++) {
            if (slot_err[i]) {
                out_scores[i] = PENALTY_INF;
                out_hashes[i] = 0;
                out_status[i] = 1;
            } else {
                out_scores[i] = PENALTY_INF;
                out_hashes[i] = 0;
                out_status[i] = 2; /* retry individually */
            }
        }
        return 0;
    }

    /* Read .s file into memory */
    FILE *sf = fopen(s_path, "rb");
    if (!sf) {
        for (int i = 0; i < k; i++) {
            out_scores[i] = PENALTY_INF; out_hashes[i] = 0; out_status[i] = 1;
        }
        return -1;
    }
    fseek(sf, 0, SEEK_END);
    long slen_l = ftell(sf);
    fseek(sf, 0, SEEK_SET);
    size_t slen = slen_l > 0 ? (size_t)slen_l : 0;
    char *sbuf = malloc(slen + 1);
    if (slen > 0 && fread(sbuf, 1, slen, sf) != slen) {
        fclose(sf); free(sbuf); return -1;
    }
    sbuf[slen] = '\0';
    fclose(sf);

    uint32_t words[4096];
    char sym[128];
    for (int i = 0; i < k; i++) {
        if (i < 128 && slot_err[i]) {
            out_scores[i] = PENALTY_INF;
            out_hashes[i] = 0;
            out_status[i] = 1;
            continue;
        }
        if (k == 1 && (!sym_prefix || sym_prefix[0] == '\0')) {
            /* Single-function mode passes exact symbol name in method_tag */
            snprintf(sym, sizeof(sym), "%s", method_tag);
        } else {
            snprintf(sym, sizeof(sym), "%s%d", sym_prefix, i);
        }
        int nw = pf_ppc_assemble_fn(sbuf, slen, sym, words, 4096);
        if (nw == -1) {
            out_scores[i] = PENALTY_INF;
            out_hashes[i] = 0;
            out_status[i] = (cc1_rc != 0) ? 1 : 2;
        } else if (nw == -2) {
            out_scores[i] = PENALTY_INF;
            out_hashes[i] = 0;
            out_status[i] = 2; /* unsupported insn -> fallback to NgcAs */
        } else {
            int r = pf_scorer_score_words(sc, words, nw, &out_scores[i], &out_hashes[i]);
            if (r == 0) {
                out_status[i] = 0;
            } else {
                out_scores[i] = PENALTY_INF;
                out_hashes[i] = 0;
                out_status[i] = 2;
            }
        }
    }
    free(sbuf);
    /* Return 1 if an undeclared-identifier error occurred (caller should check later slots
     * referencing any undeclared name); 0 otherwise. */
    return (first_undecl_slot < k) ? 1 : 0;
}

/* ============================================================================
 * PART 4: LOCKLESS SHARED-MEMORY DEDUP CACHE + ATOMIC STATS
 * ============================================================================
 */

typedef struct {
    _Atomic uint64_t key; /* 0 = empty; non-zero = (hash64 | 1) */
    _Atomic uint64_t val; /* upper 32: asm_hash32, lower 32: score */
} CacheSlot;

typedef struct {
    _Atomic uint64_t iterations;
    _Atomic uint64_t errors;
    _Atomic uint64_t perm_failures;
    _Atomic uint64_t cache_hits;
    _Atomic uint64_t fresh_compiles;
    _Atomic uint64_t fallbacks;
    _Atomic int32_t  best_score;
    _Atomic int32_t  stop_flag;
    uint32_t cache_mask;
    uint32_t _pad[13];
    CacheSlot slots[];
} PfSharedState;

PfSharedState *pf_shm_create(const char *path, uint32_t n_slots_pow2, int32_t base_score) {
    size_t sz = sizeof(PfSharedState) + (size_t)n_slots_pow2 * sizeof(CacheSlot);
    int fd = open(path, O_RDWR | O_CREAT | O_TRUNC, 0600);
    if (fd < 0) return NULL;
    if (ftruncate(fd, (off_t)sz) < 0) { close(fd); return NULL; }
    PfSharedState *st = mmap(NULL, sz, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    close(fd);
    if (st == MAP_FAILED) return NULL;
    st->cache_mask = n_slots_pow2 - 1;
    atomic_store(&st->best_score, base_score);
    atomic_store(&st->stop_flag, 0);
    return st;
}

PfSharedState *pf_shm_open(const char *path, uint32_t n_slots_pow2) {
    size_t sz = sizeof(PfSharedState) + (size_t)n_slots_pow2 * sizeof(CacheSlot);
    int fd = open(path, O_RDWR);
    if (fd < 0) return NULL;
    PfSharedState *st = mmap(NULL, sz, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    close(fd);
    if (st == MAP_FAILED) return NULL;
    return st;
}

void pf_shm_close(PfSharedState *st, uint32_t n_slots_pow2) {
    if (!st) return;
    size_t sz = sizeof(PfSharedState) + (size_t)n_slots_pow2 * sizeof(CacheSlot);
    munmap(st, sz);
}

/* Lockless probe (up to 4 linear slots). Returns 1 on hit, 0 on miss. */
int pf_cache_lookup(PfSharedState *st, uint64_t hash64, int32_t *out_score, uint32_t *out_asm_hash32) {
    uint64_t key = hash64 | 1ULL;
    uint32_t mask = st->cache_mask;
    uint32_t idx = (uint32_t)(hash64 & mask);
    for (int probe = 0; probe < 4; probe++) {
        uint64_t k = atomic_load_explicit(&st->slots[idx].key, memory_order_acquire);
        if (k == 0) return 0;
        if (k == key) {
            uint64_t v = atomic_load_explicit(&st->slots[idx].val, memory_order_relaxed);
            /* Re-verify key hasn't been evicted */
            if (atomic_load_explicit(&st->slots[idx].key, memory_order_acquire) == key) {
                *out_score = (int32_t)(uint32_t)(v & 0xFFFFFFFFu);
                *out_asm_hash32 = (uint32_t)(v >> 32);
                return 1;
            }
        }
        idx = (idx + 1) & mask;
    }
    return 0;
}

void pf_cache_insert(PfSharedState *st, uint64_t hash64, int32_t score, uint32_t asm_hash32) {
    uint64_t key = hash64 | 1ULL;
    uint64_t val = ((uint64_t)asm_hash32 << 32) | (uint32_t)score;
    uint32_t mask = st->cache_mask;
    uint32_t idx = (uint32_t)(hash64 & mask);
    for (int probe = 0; probe < 4; probe++) {
        uint64_t k = atomic_load_explicit(&st->slots[idx].key, memory_order_relaxed);
        if (k == 0 || k == key) {
            atomic_store_explicit(&st->slots[idx].val, val, memory_order_relaxed);
            atomic_store_explicit(&st->slots[idx].key, key, memory_order_release);
            return;
        }
        idx = (idx + 1) & mask;
    }
    /* Overwrite first slot on collision (simple clockless eviction) */
    uint32_t first = (uint32_t)(hash64 & mask);
    atomic_store_explicit(&st->slots[first].val, val, memory_order_relaxed);
    atomic_store_explicit(&st->slots[first].key, key, memory_order_release);
}

void pf_stats_add(PfSharedState *st, uint64_t iters, uint64_t errs, uint64_t pfail,
                  uint64_t hits, uint64_t fresh, uint64_t fallbacks) {
    if (iters) atomic_fetch_add_explicit(&st->iterations, iters, memory_order_relaxed);
    if (errs)  atomic_fetch_add_explicit(&st->errors, errs, memory_order_relaxed);
    if (pfail) atomic_fetch_add_explicit(&st->perm_failures, pfail, memory_order_relaxed);
    if (hits)  atomic_fetch_add_explicit(&st->cache_hits, hits, memory_order_relaxed);
    if (fresh) atomic_fetch_add_explicit(&st->fresh_compiles, fresh, memory_order_relaxed);
    if (fallbacks) atomic_fetch_add_explicit(&st->fallbacks, fallbacks, memory_order_relaxed);
}

void pf_stats_read(PfSharedState *st, uint64_t out[6], int32_t *out_best, int32_t *out_stop) {
    out[0] = atomic_load_explicit(&st->iterations, memory_order_relaxed);
    out[1] = atomic_load_explicit(&st->errors, memory_order_relaxed);
    out[2] = atomic_load_explicit(&st->perm_failures, memory_order_relaxed);
    out[3] = atomic_load_explicit(&st->cache_hits, memory_order_relaxed);
    out[4] = atomic_load_explicit(&st->fresh_compiles, memory_order_relaxed);
    out[5] = atomic_load_explicit(&st->fallbacks, memory_order_relaxed);
    *out_best = atomic_load_explicit(&st->best_score, memory_order_relaxed);
    *out_stop = atomic_load_explicit(&st->stop_flag, memory_order_relaxed);
}

void pf_shm_set_best(PfSharedState *st, int32_t score) {
    int32_t cur = atomic_load_explicit(&st->best_score, memory_order_relaxed);
    while (score < cur && !atomic_compare_exchange_weak(&st->best_score, &cur, score)) {}
}

void pf_shm_set_stop(PfSharedState *st) {
    atomic_store_explicit(&st->stop_flag, 1, memory_order_release);
}

int32_t pf_shm_get_stop(PfSharedState *st) {
    return atomic_load_explicit(&st->stop_flag, memory_order_acquire);
}

int32_t pf_shm_get_best(PfSharedState *st) {
    return atomic_load_explicit(&st->best_score, memory_order_relaxed);
}

uint64_t pf_hash64(const char *data, size_t len) {
    return fnv1a_str(data, len);
}
