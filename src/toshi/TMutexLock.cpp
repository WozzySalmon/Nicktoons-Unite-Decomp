// Unit 0x7F296B00-0x7F296B70 (split from toshi/TMutexLock.cpp): the out-of-line
// part of Toshi's TMutexLock (OpenBarnyard's).

#include <new>
#include "toshi/TMutex.h"

void TMutexLock::Create(TMutex *a_pMutex)
{
    m_pMutex = a_pMutex;
    m_pMutex->Lock();
}

void TMutexLock::Destroy()
{
    if (m_pMutex) {
        m_pMutex->Unlock();
        m_pMutex = TNULL;
    }
}
