// Unit 0x7F034AE8-0x7F034E94 (was game/AGUIGameHudChange.cpp): the HUD parameters
// of AGameState (AHUDParams::AHUDParams..AHUDParams::SetFlags) and AGUIGameHudChange, as in
// OpenBarnyard's GUI/AGUIGameHudChange.cpp.

#include <new>
#include "game/AGameState.h"
#include "game/AGUISystemView.h"
#include "game/AGUIGameHudChange.h"

// The HUD parameters (a class of its own here: it has its own source file
// and no TClass). OpenBarnyard's AGameState::HUDParams has ten words, this
// one nine. The constructor clears all nine.
AHUDParams::AHUDParams()
{
    m_uiFlags = 0;
    for (TINT i = 0; i < 4; i++) {
        m_aUnk04[i] = 0;
        m_aUnk14[i] = 0;
    }
}

AHUDParams::~AHUDParams()
{
}

void AHUDParams::Apply()
{
    AGUISystemView::ms_pSingleton->ApplyHUDParams();
}

void AHUDParams::Remove()
{
}

void AHUDParams::SetFlags(TUINT32 a_uiFlags)
{
    if (m_uiFlags != a_uiFlags)
        m_uiFlags = a_uiFlags;
}

inline AGUIGameHudChange::AGUIGameHudChange()
{
    m_iUnk8 = 0;
}

TDEFINE_CLASS(AGUIGameHudChange, TObject, 0x10000, 4);

// Inline: emitted after the static initialiser, as in the original.
inline AGUIGameHudChange::~AGUIGameHudChange()
{
}

inline void AGUIGameHudChange::Throw()
{
    // Notify this event's listeners (the next listener is read before the
    // callback, as in TGlobalEmitter<T>::Throw), then the catch-all ones.
    AThrowableEvent *pBase = static_cast<AThrowableEvent *>(this);
    AGUIGameHudChange *pEvent = static_cast<AGUIGameHudChange *>(pBase);
    typedef TGenericGlobalListener<AGUIGameHudChange> Listener;
    typedef TQList<Listener>::TNode Node;
    struct {
        Listener *m_pCur;
        Listener *m_pNext;
        Node *m_pEnd;
    } it;
    it.m_pNext = TNULL;
    it.m_pCur = TGlobalEmitter<AGUIGameHudChange>::sm_oListeners.m_oRoot.Next();
    it.m_pEnd = &TGlobalEmitter<AGUIGameHudChange>::sm_oListeners.m_oRoot;
    while (it.m_pCur != it.m_pEnd) {
        it.m_pNext = it.m_pCur->Next();
        it.m_pCur->Execute(*pEvent);
        it.m_pCur = it.m_pNext;
    }
    TGlobalEmitter<TGenericGlobalEvent>::Throw(*(const TGenericGlobalEvent *)pBase);
}
