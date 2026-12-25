#ifndef TOSHI_TGLOBALEMITTER_H
#define TOSHI_TGLOBALEMITTER_H

#include "toshi/TQList.h"

// Global events (OpenBarnyard's TGlobalEmitter.h): every event type T has a
// static list of listeners, TGlobalEmitter<T>::sm_oListeners. Here the events
// derive from TGenericGlobalEvent, and an event's ThrowGlobal sends it to the
// listeners of its own type, then to those of TGenericGlobalEvent
// (game/AGameStateController.cpp's AGameStateControllerEvent::ThrowGlobal is one). The code that
// isn't inline is in src/toshi/TGlobalEmitter.cpp.
template <class T>
class TGenericGlobalListener : public TQList<TGenericGlobalListener<T> >::TNode {
public:
    typedef void (*t_Callback)(void *, const T &);

    void Execute(const T &a_rData) { m_fnCallback(m_pReceiver, a_rData); }

    void *m_pReceiver;       // 0x8
    t_Callback m_fnCallback; // 0xC
};

template <class T>
class TGlobalEmitter {
public:
    // As in OpenBarnyard (a class, not a typedef).
    class ListenerList : public TQList<TGenericGlobalListener<T> > {
    public:
        ~ListenerList() { this->Clear(); }
    };

    static void Throw(const T &a_rData);

    static ListenerList sm_oListeners;
};

template <class T>
void TGlobalEmitter<T>::Throw(const T &a_rData)
{
    // The next listener is read before the callback: a listener can
    // disconnect itself. The three pointers are on the stack in the
    // original (0x8, 0xC, 0x10), as one object. The first listener matched
    // only through the root's inline Next(): read directly, GCC loads it
    // through the register that holds the root's address.
    struct {
        TGenericGlobalListener<T> *m_pCur;
        TGenericGlobalListener<T> *m_pNext;
        typename ListenerList::TNode *m_pEnd;
    } it;
    it.m_pNext = TNULL;
    it.m_pCur = sm_oListeners.m_oRoot.Next();
    it.m_pEnd = &sm_oListeners.m_oRoot;
    while (it.m_pCur != it.m_pEnd) {
        it.m_pNext = it.m_pCur->Next();
        it.m_pCur->Execute(a_rData);
        it.m_pCur = it.m_pNext;
    }
}

template <class T>
typename TGlobalEmitter<T>::ListenerList TGlobalEmitter<T>::sm_oListeners;

// The base of every global event. Its vtable (the one pure virtual function)
// is in toshi/TGlobalEmitter.cpp's .rodata.
class TGenericGlobalEvent {
public:
    TGenericGlobalEvent();
    virtual void ThrowGlobal() const = 0;
};

#endif
