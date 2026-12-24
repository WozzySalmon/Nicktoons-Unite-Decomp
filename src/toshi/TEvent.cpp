// Unit 0x7F28E724-0x7F28E91C (split from game/TLoadingCallback.cpp): Toshi's
// event emitters and listeners, as in OpenJPOG (here the emitter's functions
// are out of line too).

#include <new>
#include "toshi/TEvent.h"
#include "toshi/TMemory.h"

TGenericEmitter::TGenericEmitter(void *a_pOwner)
{
    Create(a_pOwner);
}

TGenericEmitter::~TGenericEmitter()
{
    Destroy();
}

void TGenericEmitter::Create(void *a_pOwner)
{
    m_pOwner = a_pOwner;
}

void TGenericEmitter::Destroy()
{
    TGenericListener *pListener = m_Listeners.Begin();
    while (pListener != m_Listeners.End()) {
        pListener->Disconnect();
        pListener = m_Listeners.Begin();
    }
    m_pOwner = TNULL;
}

void TGenericEmitter::Throw(void *a_pData)
{
    TGenericDList::TNode *pNext;
    for (TGenericDList::TNode *pNode = m_Listeners.Begin(); pNode != m_Listeners.End(); pNode = pNext) {
        TGenericListener *pListener = static_cast<TGenericListener *>(pNode);
        pNext = pNode->m_pNext;
        if (!pListener->m_pCallback(pListener->m_pCaller, m_pOwner, a_pData))
            break;
    }
}

TGenericListener::TGenericListener()
{
    m_pCaller = TNULL;
    m_pCallback = TNULL;
}

TGenericListener::~TGenericListener()
{
    Disconnect();
}

void TGenericListener::Connect(TGenericEmitter *a_pEmitter, void *a_pCaller, t_Callback a_pCallback, TINT a_iPriority)
{
    m_pCaller = a_pCaller;
    m_pCallback = a_pCallback;
    SetPriority(a_iPriority);
    a_pEmitter->m_Listeners.Insert(this);
}

void TGenericListener::Disconnect()
{
    Remove();
    m_pCaller = TNULL;
    m_pCallback = TNULL;
}
