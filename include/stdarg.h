#ifndef _STDARG_H
#define _STDARG_H

// Variable arguments for GCC 2.95 on PowerPC (System V ABI), as in GCC's
// va-ppc.h. va_start copies the register save area with a struct assignment:
// GCC's own header uses __builtin_memcpy, which ProDG compiles to a memcpy call,
// but the game's code has the copy inline (three lwz/stw), like an assignment.
typedef struct __va_list_tag {
    char gpr;                // next GPR index (0 = r3)
    char fpr;                // next FPR index (0 = f1)
    char *overflow_arg_area; // next argument on the stack
    char *reg_save_area;     // where r3-r10 and f1-f8 were saved
} va_list[1];

#define va_start(AP, LASTARG) \
    (__builtin_next_arg(LASTARG), *(AP) = *(struct __va_list_tag *)__builtin_saveregs())
#define va_end(AP) ((void)0)

#endif
