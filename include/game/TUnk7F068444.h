#ifndef GAME_TUNK7F068444_H
#define GAME_TUNK7F068444_H

#include "toshi/T2DList.h"
#include "toshi/TMemory.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

class TUnk7F067DE0;

// The collision object built by fn_7F068444: every world entity owns one at
// its 0x20 (ANTWorldEntity::m_pUnk20), and the ray casts in TUnk801958E8
// return the one they hit. 0x40 bytes of data, then its vtable pointer at 0x40 (lbl_8004FE78, one slot: the destructor fn_7F0685D4).
// The original allocates 0x50 bytes for it, more than the 0x44 this
// layout gives, hence the class's own operator new.
class TUnk7F068444 {
public:
    static void *operator new(unsigned int) { return TMalloc(0x50, TNULL, TNULL, -1); }
    TUnk7F068444(TObject *a_pOwner, TINT a_iUnk) __asm__("fn_7F068444");
    virtual ~TUnk7F068444();

    T2DList<TUnk7F068444>::Node m_oNode; // 0x0
    TUINT8 m_aUnk08[0x8];               // 0x8
    TVector4 m_vUnk10;     // 0x10: ACalamitousCollisionEntity copies slot 29 here
    TVector4 m_vUnk20;     // 0x20: AActorJorgen writes its colour vector here
    TUnk7F067DE0 *m_pList; // 0x30
    // The owner given to the constructor: the TObject part of the entity
    // (or terrain section) this collision object belongs to. The ray casts
    // (TUnk801958E8) return collision objects, so their callers read the
    // entity hit here.
    TObject *m_pUnk34;     // 0x34
    TINT m_iUnk38;         // 0x38: flags (the constructor's second argument; APropGlowStatic sets 0x10)
    // The owner's kind, set by the constructor from IsA tests on the owner
    // (ATerrainSection, ACameraCollisionEdge, ...).
    TINT m_iUnk3C;         // 0x3C

    // The collision query; r3 is this component. The vector at r5 is the
    // filter built by the entity's slot 28.
    TINT Unk7F068608(const TVector4 &a_rEnd, void *a_pUnk,
                     const TVector4 &a_rDirection, const TFLOAT *a_pDistance,
                     const TVector4 &a_rVelocity, TVector4 *a_pOut,
                     TINT a_iUnk, TINT a_iStack, TFLOAT a_fUnk) __asm__("fn_7F068608");
}; // 0x44

#endif
