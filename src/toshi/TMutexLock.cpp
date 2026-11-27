// Unit 0x7F296B00-0x7F296B70 (split from game/Unk7F296B00.cpp): the out-of-line
// part of Toshi's TMutexLock (OpenBarnyard's).

#include <new>
#include "toshi/TMutex.h"

TBOOL TMutexLock::Create(TMutex *a_pMutex)
{
    m_pMutex = a_pMutex;
    return m_pMutex->Lock();
}

void TMutexLock::Destroy()
{
    if (m_pMutex) {
        m_pMutex->Unlock();
        m_pMutex = TNULL;
    }
}
