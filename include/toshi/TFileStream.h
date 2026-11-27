#ifndef TOSHI_TFILESTREAM_H
#define TOSHI_TFILESTREAM_H

#pragma interface

#include "toshi/TThread.h"
#include "toshi/TFifo.h"
#include "toshi/TSemaphore.h"

class TTRB;

// A job for the file stream thread (OpenBarnyard's TFileStreamJob): the
// semaphore to signal when it is done, then the vtable pointer at 0x8.
class TFileStreamJob {
public:
    // #pragma implementation emits this copy too, but nothing calls it: the
    // original linker left it out (TSTRIPPED).
    TFileStreamJob(TSemaphore *a_pSemaphore) TSTRIPPED;
    virtual ~TFileStreamJob() {}
    virtual void Process() = 0;

    TSemaphore *m_pSemaphore; // 0x0
    TBOOL m_bIsProcessed;     // 0x4
};

inline TFileStreamJob::TFileStreamJob(TSemaphore *a_pSemaphore) : m_pSemaphore(a_pSemaphore), m_bIsProcessed(TTRUE)
{
}

// Loads a TRB file on the file stream thread.
class TTRBStreamJob : public TFileStreamJob {
public:
    TTRBStreamJob();
    virtual ~TTRBStreamJob() {}
    virtual void Process();

    void Init(TTRB *a_pTRB, const TCHAR *a_szFileName);

    TTRB *m_pTRB;           // 0xC
    TCHAR m_szFileName[64]; // 0x10
};

// A thread that runs file stream jobs from a queue of 32 (OpenBarnyard's
// TFileStream). The code is in src/toshi/TFileStream.cpp.
class TFileStream : public TThread {
public:
    TFileStream();
    virtual void Main();
    virtual ~TFileStream();

    // Queues a job.
    void AddStream(TFileStreamJob *a_pJob);

    TFifo<TFileStreamJob *, 32> m_Jobs; // 0x330
};

#endif
