#ifndef GAME_TUNK7F0899C0_H
#define GAME_TUNK7F0899C0_H

#include "game/TUnk7F08861C.h"
#include "game/ANTWorldEntity.h"

// A player component (vtable lbl_80055C40, constructor fn_7F0899C0).
class TUnk7F0899C0 : public TUnk7F08861C {
public:
    TUnk7F0899C0(ANTWorldEntity *a_pOwner) __asm__("fn_7F0899C0");
    virtual ~TUnk7F0899C0();

    virtual TINT GetMarkerSlot();
    virtual void *CreateMarker();
    virtual TINT GetMode();
    virtual TINT GetMaxTargets() { return 1; }
    virtual TFLOAT GetRange() { return GetOwner()->m_fUnk80 + 0.75f; }
    virtual TINT RateTarget(ANTWorldEntity &a_rTarget);
};

// Emitted after Unk7 and Unk9 in the original.
inline TINT TUnk7F0899C0::GetMarkerSlot() { return 0; }

#endif
