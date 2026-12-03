#ifndef GAME_AMODELINSTANCE_H
#define GAME_AMODELINSTANCE_H

#include "toshi/Defines.h"
#include "toshi/TEvent.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"

class TString8;
class TVector4;
class TUnk7F05BBAC;
class TUnk7F2A7624;
class TUnk7F022F6C; // APropBall's Unk7F1244CC reads m_iUnk44 at model + 0x18
class TSkeletonInstance;

// A model instance (its unit, game/Unk7F055728.cpp, is not decompiled yet).
// It is reference counted (the count at 0; TRef<AModelInstance> holds it) and
// has one virtual function, its destructor (fn_7F05BB40, the only entry of
// its vtable lbl_8004F450). The class itself introduces the virtual, so GCC
// puts the vtable pointer after its data, at 0xB8: `delete pModel` reads it
// there with no offset (fn_7F05B9F8, the constructor, stores it at 0xB8).
class AModelInstance {
public:
    AModelInstance(TUnk7F022F6C *a_pUnk18, TUnk7F2A7624 *a_pTransform, TINT a_iUnk) __asm__("fn_7F05B9F8");
    virtual ~AModelInstance();

    TINT IncRefCount() { return m_iRefCount++; }
    TINT DecRefCount() { return --m_iRefCount; }
    // What TRef<AModelInstance> calls when the count reaches 0.
    void Delete() { delete this; }

    TINT m_iRefCount;       // 0x0
    TUnk7F2A7624 *m_pUnk04; // 0x4: the transform object a bone matrix is read from
    TGenericEmitter m_oEmitter8; // 0x8..0x13: AActor listens to this
    // 0x14: flag bits. A signed byte: clearing a bit (`&= ~8`) then gives the
    // original's `rlwinm` (an unsigned byte gives `andi.`).
    TINT8 m_uiUnk14;
    TUINT8 m_aUnk15[0x3];  // 0x15..0x17
    TUnk7F022F6C *m_pUnk18; // 0x18
    TUINT8 m_aUnk1C[0x4];   // 0x1C..0x1F
    TVector4 m_vUnk20;     // 0x20..0x2F: the four floats fn_7F1EDF00 writes
    TFLOAT m_fUnk30;       // 0x30: AProjectileVlad's charge spread
    TUINT8 m_aUnk34[0xC];  // 0x34..0x3F
    // APropDoorElectric's electric beams reflect this position.
    TVector4 m_vUnk40;     // 0x40..0x4F
    // ACalamitousTurret clears this vector when its timer expires.
    TVector4 m_vUnk50;     // 0x50
    TVector4 m_vUnk60;     // 0x60: the model's aim position
    TVector4 m_vUnk70;     // 0x70: AMultiViewportManager reads these two
    TVector4 m_vUnk80;     // 0x80
    TVector4 *m_pUnk90;    // 0x90: set to 0x20 (the transform object's hook)
    AModelInstance *m_pUnk94; // 0x94
    TINT m_aiUnk98[6];     // 0x98..0xAF
    TFLOAT m_fUnkB0;       // 0xB0
    TFLOAT m_fUnkB4;       // 0xB4
    // 0xB8: the vtable pointer

    // Stores its float on the model and sets a bit in its flags (fn_7F05C5A0).
    void Unk7F05C5A0(TFLOAT a_fUnk) __asm__("fn_7F05C5A0");
    // Reads a float property from the model (AProjectileAirBlastGrenade).
    TFLOAT Unk7F05C5B8() __asm__("fn_7F05C5B8");
    // Writes the world transform from a matrix (fn_7F05BBDC).
    // Writes the world transform (the name and arguments are unknown).
    void Unk7F05BDBC(TMatrix44 &a_rMatrix) __asm__("fn_7F05BDBC");
    // Writes the model's transform into the argument; the vortex's helper
    // calls it with just the model, leaving the caller's r4 in place.
    void Unk7F05BF24() __asm__("fn_7F05BF24");
    // (fn_7F05BF24 writes the translation row into r4; the callers above leave r4 alone.)
    void Unk7F05BFBC(TVector4 &a_rOut) __asm__("fn_7F05BFBC");
    // Sets the model's transform from a matrix (AProjectileGhostRageVortex).
    // Finds a bone by name (its index, or -1).
    TINT Unk7F05C16C(const TString8 &a_rName) __asm__("fn_7F05C16C");
    // Marks its skin materials (fn_7F05D180 reads no arguments but this).
    void Unk7F05D180() __asm__("fn_7F05D180");
    void Unk7F05D414() __asm__("fn_7F05D414");
    void Unk7F05D508(TFLOAT a_fUnk) __asm__("fn_7F05D508");
    void Unk7F05D870() __asm__("fn_7F05D870");
    void Unk7F05C68C() __asm__("fn_7F05C68C");
    void Unk7F05D294(TFLOAT a_fScale) __asm__("fn_7F05D294");
    void Unk7F05D374() __asm__("fn_7F05D374");
    void Unk7F05D5AC() __asm__("fn_7F05D5AC");
    void Unk7F05D82C() __asm__("fn_7F05D82C");
    void Unk7F05D900(TFLOAT a_fDeltaTime) __asm__("fn_7F05D900");
    // Checks whether the model has a skin material (fn_7F05C628).
    TBOOL Unk7F05C628() __asm__("fn_7F05C628");
    void Unk7F05C808() __asm__("fn_7F05C808");
    // Writes the transform from a direction vector (APickupLife's slot 14).
    void Unk7F05BD54(const TVector4 &a_rVec, const TVector4 &a_rDir) __asm__("fn_7F05BD54");
    // Returns 1 when the model has a hierarchy to which the scroll/alpha
    // setters apply (fn_7F05C5C4).
    TINT Unk7F05C5C4() __asm__("fn_7F05C5C4");
    void Unk7F05D2F0(const TVector4 &a_rVec) __asm__("fn_7F05D2F0");
    void Unk7F05C010(TINT a_iUnk) __asm__("fn_7F05C010");
    // Applies a vector to the model's FX state (AProjectileDebris).
    void Unk7F05BF78(const TVector4 &a_rVec) __asm__("fn_7F05BF78");
    void Unk7F05D0AC() __asm__("fn_7F05D0AC");
    // Sets the owner's transform from a matrix built with a_rMatrix.
    // fn_7F05BBAC reads the named-animation chain through this object's
    // +4, +8 and +C pointers.
    TUnk7F05BBAC *Unk7F05BBAC() __asm__("fn_7F05BBAC");
    // The model's name (Toshi's name for the object at model+0x20).
    TString8 *Unk7F05BBD0() __asm__("fn_7F05BBD0");
    // Registers a callback and its argument on the model.
    void Unk7F05D948(void (*a_pCallback)(void *), void *a_pArg) __asm__("fn_7F05D948");
    // fn_7F05D9BC(a_iState, a_fTime) writes four fields at 0xA8..0xB4.
    void Unk7F05C0D0(TINT a_iUnk) __asm__("fn_7F05C0D0");
    void Unk7F05D988() __asm__("fn_7F05D988");
    void Unk7F05D9BC(TINT a_iState, TFLOAT a_fTime) __asm__("fn_7F05D9BC");
    void Unk7F05CA5C() __asm__("fn_7F05CA5C");
    // Called by APropLever's slot 34 through the animatable object's model.
    void Unk7F05CB24() __asm__("fn_7F05CB24");
    // Three pointers deep from 0x4: the skeleton instance. fn_7F05BBAC reads
    // one more level; ATimmyWeapon.h declares it on TUnk7F18AF44, the
    // "PowerupData" object, which may be a model instance too (open).
    TSkeletonInstance *Unk7F05BBC0() __asm__("fn_7F05BBC0");
    void Unk7F05BEC0(const TVector4 &a_rVec) __asm__("fn_7F05BEC0");
    void Unk7F05D584(const TVector4 &a_rVec) __asm__("fn_7F05D584");
    void Unk7F05CBEC() __asm__("fn_7F05CBEC");
    void Unk7F05D8B4() __asm__("fn_7F05D8B4");
    void Unk7F05C990() __asm__("fn_7F05C990");
    // Sets the model's transform from a_rcTransform (r3 is the model, r4
    // the matrix, which is only read).
    void Unk7F05BBDC(const TMatrix44 &a_rcTransform) __asm__("fn_7F05BBDC");
    // Returns fn_7F05C16C()'s result; on -1 it calls fn_7F2A247C with a_rName.
    TINT Unk7F05C1C0(const TString8 &a_rName) __asm__("fn_7F05C1C0");
    // Writes the transform of a bone into a_rMatrix (the bone index comes
    // from Unk7F05C1C0).
    void Unk7F05C214(TINT a_iBone, TMatrix44 &a_rMatrix) __asm__("fn_7F05C214");
    // Multiplies a_rMatrix by matrices built from the model's transform.
    void Unk7F05C25C(TINT a_iUnk, TMatrix44 &a_rMatrix) __asm__("fn_7F05C25C");
    // Walks the child list and sets two float properties on the AFXMesh
    // nodes (ACrystalFireCrack).
    void Unk7F05CFAC(TINT a_iUnk1, TINT a_iUnk2, TFLOAT a_fUnk1, TFLOAT a_fUnk2) __asm__("fn_7F05CFAC");
    // APropPrismMain's constructor and slot 34 call these three on its
    // two models; their arguments and return types come from those calls.
    void Unk7F05CEC8(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F05CEC8");
    void Unk7F05CD80(TINT a_iUnk) __asm__("fn_7F05CD80");
    // Scales the model's size (called by the two pickup helpers).
    void Unk7F05D520(TFLOAT a_fUnk) __asm__("fn_7F05D520");
};

// Compares the first word of a TRef's pointer with a_iUnk (defined in game/ADoomsdayTrooper.cpp).
TBOOL Unk7F0D11F4(TINT a_iUnk, TRef<AModelInstance> *a_pRef);

#endif
