#ifndef GAME_ACAMERACOLLISIONEDGE_H
#define GAME_ACAMERACOLLISIONEDGE_H

#include "toshi/T2DList.h"
#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TTransformObject.h"
#include "toshi/TVector4.h"

extern TMatrix44 lbl_80126A10;
extern const TFLOAT lbl_801984C8;
extern const TFLOAT lbl_801984CC;

// The objects of this unit have no constructors in Toshi decomps, so they
// are named after the functions that make or use them.
class ACameraCollisionEdge;
class TUnk7F2A2D4C;
class TResource;
class TUnk7F0674F8;

class TUnk7F05F25C {
public:
    TUINT8 m_aUnk00[0x4];
    TUnk7F0674F8 *m_pEntity; // 0x4
    TUINT8 m_aUnk08[0xC];    // 0x8..0x13
    TUINT8 m_uiFlags14;      // 0x14
};

// The entity behind the "camera_collision" lookup; its transform is at +0x10.
class TUnk7F0674F8 {
public:
    TUnk7F0674F8 **m_pUnk00;          // 0x0
    TUnk7F2A2D4C *m_pSkeleton04;      // 0x4
    TINT m_iMeshIndex14;              // 0x8
    TResource **m_apMeshes18;         // 0xC
    TTransformObject m_oTransform;    // 0x10
    TINT m_iFlags70;                  // 0x70
    TUINT8 m_aUnk74[0x8];             // 0x74
    TFLOAT m_fUnk7C;                  // 0x7C
    TFLOAT m_fUnk80;                  // 0x80
    TFLOAT m_fUnk84;                  // 0x84
    TFLOAT m_fUnk88;                  // 0x88
};

// The singleton's lookup and unregister functions.
class TUnk801958A0 {
public:
    TUnk7F05F25C *Unk7F05F25C(const TString8 &a_rName) __asm__("fn_7F05F25C");
    void Unk7F05F410(TUnk7F05F25C *a_pObject) __asm__("fn_7F05F410");

    static TUnk801958A0 *ms_pSingleton __asm__("lbl_801958A0");
};

// The 0x94-byte collision set built by fn_7F067434; its virtual slot at
// +0x90 is fn_7F06745C.
class TUnk7F067434 {
public:
    TUnk7F067434() __asm__("fn_7F067434");
    void Unk7F0674F8(void *a_pObject) __asm__("fn_7F0674F8");
    void Unk7F00FCC8() __asm__("fn_7F00FCC8");
    virtual void Unk7F06745C(TINT a_iMode) __asm__("fn_7F06745C");
    TUINT8 m_aUnk00[0x90];
};

// The 0x10-byte list built by fn_7F067DE0.
class TUnk7F067DE0 {
public:
    TUnk7F067DE0() __asm__("fn_7F067DE0");
    void Unk7F067E24(TUnk7F067434 *a_pSet, TUnk7F0674F8 *a_pEntity) __asm__("fn_7F067E24");
    void Unk7F067DFC(TINT a_iMode) __asm__("fn_7F067DFC");
    TUINT8 m_aUnk00[0x10];
};

// The filter built by fn_7F068444: 0x40 bytes of data, then its vtable
// pointer at 0x40 (lbl_8004FE78, one slot: the destructor fn_7F0685D4).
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
    TUINT8 m_aUnk34[0x4];
    TINT m_iUnk38;         // 0x38: flags (APropGlowStatic sets 0x10)
    TUINT8 m_aUnk3C[0x4];

    // The collision query; r3 is this component. The vector at r5 is the
    // filter built by the entity's slot 28.
    TINT Unk7F068608(const TVector4 &a_rEnd, void *a_pUnk,
                     const TVector4 &a_rDirection, const TFLOAT *a_pDistance,
                     const TVector4 &a_rVelocity, TVector4 *a_pOut,
                     TINT a_iUnk, TINT a_iStack, TFLOAT a_fUnk) __asm__("fn_7F068608");
}; // 0x44

// ACameraCollisionEdge's filter. It declares no destructor: the one the
// compiler writes (fn_7F06FA48, in its vtable lbl_80052B78) only calls the
// base destructor.
class TUnk7F06FA48 : public TUnk7F068444 {
public:
    TUnk7F06FA48(TObject *a_pOwner, TINT a_iUnk)
        : TUnk7F068444(a_pOwner, a_iUnk)
    {
    }
};

class ACameraCollisionEdge : public TObject {
    TDECLARE_CLASS();

public:
    ACameraCollisionEdge();
    virtual ~ACameraCollisionEdge();

    TUnk7F05F25C *m_pObject;     // 0x04
    TINT m_iUnk08;               // 0x08
    TUnk7F06FA48 *m_pFilter;     // 0x0C
    TUnk7F067434 *m_pSet;        // 0x10
    TUnk7F067DE0 *m_pList;       // 0x14
};


#endif
