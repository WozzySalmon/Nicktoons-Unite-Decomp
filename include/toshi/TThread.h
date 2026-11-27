#ifndef TOSHI_TTHREAD_H
#define TOSHI_TTHREAD_H

#include "toshi/TDList.h"
#include "toshi/TMutex.h"

struct OSThread;

// Toshi's thread (names as in OpenBarnyard's Windows version), on the
// GameCube's OS threads. The vtable pointer is at 0x328, after the data.
// The code is in src/toshi/TString.cpp.
class TThread : public TDList<TThread>::TNode {
public:
    typedef TUINT8 FLAGS;
    enum FLAGS_ {
        FLAGS_NONE = 0,
        FLAGS_SUSPENDED = 1, // don't start the thread after creating it
    };

    virtual void Main() = 0;
    // No destructor: TFileStream's destructor doesn't store a TThread vtable.

    TBOOL Create(TUINT a_uiStackSize, TINT a_iPriority, FLAGS a_eFlags);
    TBOOL Destroy();
    // The OS thread's entry point: runs Main, then Exit.
    static void *ThreadEntry(void *a_pThread) __asm__("fn_7F2A13CC");
    // Exit for the thread that is running. The name is unknown.
    static void ExitCurrent() __asm__("fn_7F2A1418");
    static void Exit(TThread *a_pThread);
    static void Sleep(TUINT a_uiMilliseconds);

    // 8-aligned (OSThread holds doubles), so a derived class's data starts
    // at 0x330 (TFileStream).
    TUINT m_oThread[0x318 / 4] __attribute__((aligned(8))); // 0x008, OSThread
    void *m_pStack;             // 0x320
    OSThread *m_hThreadHnd;     // 0x324, &m_oThread while the thread exists
};

// Keeps the list of threads (OpenBarnyard's TThreadManager), 0x20 bytes. The
// game has one global (lbl_8012F168); its pointer isn't a TSingleton's
// (.sbss, not .sdata).
class TThreadManager {
public:
    TThreadManager() { Create(); }
    ~TThreadManager() { Delete(); }

    void Create();
    void Delete();
    void InsertThread(TThread *a_pThread);
    void RemoveThread(TThread *a_pThread);
    // Doesn't match yet (the loop's shape), so it keeps its address name.
    TThread *FindThread(OSThread *a_hThreadHnd) __asm__("fn_7F2A1634");

    static TThreadManager *ms_pSingleton;

    TMutex m_oMutex;            // 0x00
    TDList<TThread> m_Threads; // 0x18
};

#endif
