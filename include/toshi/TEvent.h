#ifndef TOSHI_TEVENT_H
#define TOSHI_TEVENT_H

#include "toshi/TDList.h"

class TGenericEmitter;

// Toshi's events (as in OpenJPOG's TEvent.h): an emitter keeps a priority
// list of listeners, and Throw calls each listener's callback until one
// returns TFALSE. The code is in src/toshi/TEvent.cpp. A listener is 0x14
// bytes, an emitter 0xC.
class TGenericListener : public TPriList<TGenericListener>::TNode {
public:
    typedef TBOOL (*t_Callback)(void *a_pCaller, void *a_pOwner, void *a_pData);

    TGenericListener();
    ~TGenericListener();

    void Connect(TGenericEmitter *a_pEmitter, void *a_pCaller, t_Callback a_pCallback, TINT a_iPriority);
    void Disconnect();

    void *m_pCaller;        // 0xC
    t_Callback m_pCallback; // 0x10
};

class TGenericEmitter {
public:
    TGenericEmitter() {}
    TGenericEmitter(void *a_pOwner);
    ~TGenericEmitter();

    void Create(void *a_pOwner);
    void Destroy();
    void Throw(void *a_pData);

    TPriList<TGenericListener> m_Listeners; // 0x0
    void *m_pOwner;                         // 0x8
};

// A typed emitter (OpenJPOG's TEmitter): only inline wrappers.
template <class Owner, class Data>
class TEmitter : public TGenericEmitter {
public:
    TEmitter() {}
    TEmitter(Owner *a_pOwner) : TGenericEmitter(a_pOwner) {}

    void Throw(const Data &a_rData) { TGenericEmitter::Throw((void *)&a_rData); }
};

#endif
