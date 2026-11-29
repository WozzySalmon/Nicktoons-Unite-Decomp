#ifndef GAME_AGUIGAMEHUDCHANGE_H
#define GAME_AGUIGAMEHUDCHANGE_H

#include "toshi/TObject.h"
#include "toshi/TGlobalEmitter.h"

// The out-of-line instance lives in src/toshi/TGlobalEmitter.cpp.
extern template void TGlobalEmitter<TGenericGlobalEvent>::Throw(const TGenericGlobalEvent &);

// The event base of OpenBarnyard's AGUIGameHudChange: an object with one
// virtual function, thrown to a list of listeners and then to the catch-all
// global event listeners. Its vtable is the secondary one of
// AGUIGameHudChange (the base sits at +4).
class AThrowableEvent {
public:
    virtual void Throw() = 0;
};

// OpenBarnyard's AGUIGameHudChange, with the same layout (0xC bytes): a
// TObject, the AThrowableEvent base at +4, and one word at +8. Two global
// listener lists are involved: this event's (0x80197BE8) and the
// catch-all TGenericGlobalEvent's. Code in src/game/AGUIGameHudChange.cpp.
class AGUIGameHudChange : public TObject, public AThrowableEvent {
    TDECLARE_CLASS();

public:
    // The original linker left the inline constructor's copy out.
    AGUIGameHudChange() TSTRIPPED;
    virtual ~AGUIGameHudChange();

    // AThrowableEvent
    virtual void Throw();

private:
    TINT m_iUnk8; // 0x8
};

#endif
