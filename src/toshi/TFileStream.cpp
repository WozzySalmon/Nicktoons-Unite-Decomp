// Unit 0x7F29BE50-0x7F29C090 (split from game/Unk7F29ACF0.cpp): Toshi's file
// stream thread and its TRB loading job (include/toshi/TFileStream.h), as in
// OpenBarnyard's TFileStream.cpp.

#pragma implementation "TFileStream.h"
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TFileStream.h"
#include "toshi/TTRB.h"
#include "toshi/TStringManager.h"

TFileStream::TFileStream()
{
}

TFileStream::~TFileStream()
{
}

// Runs the jobs, one at a time, forever.
void TFileStream::Main()
{
    TFileStreamJob *pJob;
    while (TTRUE) {
        m_Jobs.Pop(pJob);
        pJob->Process();
        pJob->m_bIsProcessed = TTRUE;
        if (pJob->m_pSemaphore != TNULL)
            pJob->m_pSemaphore->Signal();
    }
}

void TFileStream::AddStream(TFileStreamJob *a_pJob)
{
    a_pJob->m_bIsProcessed = TFALSE;
    m_Jobs.Push(&a_pJob);
}

TTRBStreamJob::TTRBStreamJob() : TFileStreamJob(TNULL)
{
    m_pTRB = TNULL;
    m_szFileName[0] = '\0';
}

void TTRBStreamJob::Init(TTRB *a_pTRB, const TCHAR *a_szFileName)
{
    m_pTRB = a_pTRB;
    TStringManager::String8Copy(m_szFileName, a_szFileName, -1);
}

void TTRBStreamJob::Process()
{
    m_pTRB->Load(m_szFileName, 0);
}
