#ifndef GAME_AMODELINSTANCE_H
#define GAME_AMODELINSTANCE_H

#include "toshi/Defines.h"
#include "toshi/TEvent.h"
#include "toshi/TMatrix44.h"
#include "toshi/TRef.h"
#include "toshi/TRefCounted.h"
#include "toshi/TVector4.h"

class TString8;
class TVector4;
class TUnk7F05BBAC;
class TUnk7F2A7624;
class TUnk7F05ABDC; // the model cache that made the instance
class TSkeletonInstance;

// A model instance (its unit, game/Unk7F055728.cpp, is not decompiled yet).
// It is reference counted (TRefCounted, the count at 0; TRef<AModelInstance>
// holds it: the destructor sets the count to -1 after the emitter's) and
// has one virtual function, its destructor (the only entry of
// its vtable lbl_8004F450). The class itself introduces the virtual, so GCC
// puts the vtable pointer after its data, at 0xB8: `delete pModel` reads it
// there with no offset (the constructor stores it at 0xB8).
class AModelInstance : public TRefCounted {
public:
    AModelInstance(TUnk7F05ABDC *a_pModel, TUnk7F2A7624 *a_pTransform, TINT a_iUnk);
    virtual ~AModelInstance();

    // What TRef<AModelInstance> calls when the count reaches 0.
    void Delete() TSTRIPPED;

    // OpenBarnyard's; inlined everywhere.
    class TUnk7F2A40E0 *GetSceneObject() const TSTRIPPED;

    TUnk7F2A7624 *m_pUnk04; // 0x4: the transform object a bone matrix is read from
    TGenericEmitter m_oEmitter8; // 0x8..0x13: AActor listens to this
    // 0x14: flag bits. A signed byte: clearing a bit (`&= ~8`) then gives the
    // original's `rlwinm` (an unsigned byte gives `andi.`).
    TINT8 m_uiUnk14;
    TUINT8 m_aUnk15[0x3];  // 0x15..0x17
    // 0x18: the model cache that made it (TUnk7F05ABDC::CreateInstance passes
    // itself; its name at 0x8 and collision set at 0x44 are read through it).
    TUnk7F05ABDC *m_pUnk18;
    TUINT8 m_aUnk1C[0x4];   // 0x1C..0x1F
    // The original's TVector4 members are 16-aligned: the class is 0xC0
    // bytes (TUnk7F05ABDC::CreateInstance allocates 0xC0), not 0xBC.
    TVector4 m_vUnk20 __attribute__((aligned(16))); // 0x20..0x2F: the four floats fn_7F1EDF00 writes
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
    void SetOpacity(TFLOAT a_fUnk);
    // Reads a float property from the model (AProjectileAirBlastGrenade).
    TFLOAT GetOpacity();
    // Writes the world transform from a matrix (fn_7F05BBDC).
    // Writes the world transform (the name and arguments are unknown).
    void GetMatrix(TMatrix44 &a_rMatrix) __asm__("fn_7F05BDBC");
    // Writes the model's transform into the argument; the vortex's helper
    // calls it with just the model, leaving the caller's r4 in place.
    void GetModelPosition() __asm__("fn_7F05BF24");
    // (fn_7F05BF24 writes the translation row into r4; the callers above leave r4 alone.)
    // The same function with its argument: the split-screen viewfinder
    // passes a TVector4 for the model's position. (GCC 2.95 refuses two
    // overloads with one assembler name, so this one has its own name.)
    void Unk7F05BF24Out(TVector4 &a_rOut) __asm__("fn_7F05BF24");
    void GetUpAxis(TVector4 &a_rOut);
    // Sets the model's transform from a matrix (AProjectileGhostRageVortex).
    // Finds a bone by name (its index, or -1).
    TINT FindBone(const TString8 &a_rName);
    // Marks its skin materials (fn_7F05D180 reads no arguments but this).
    void Unk7F05D180();
    void SetUpOpacity() __asm__("fn_7F05D414");
    void Unk7F05D508(TFLOAT a_fUnk);
    void Unk7F05D870();
    void SetBlendModeOpaque() __asm__("fn_7F05C68C");
    void ScaleBoundingRadius(TFLOAT a_fScale) __asm__("fn_7F05D294");
    void Unk7F05D374();
    void FaceCamera() __asm__("fn_7F05D5AC");
    void Unk7F05D82C();
    void UpdateStateBlend(TFLOAT a_fDeltaTime);
    // Checks whether the model has a skin material (fn_7F05C628).
    TBOOL HasSkinMaterial() __asm__("fn_7F05C628");
    void SetBlendModeAlpha() __asm__("fn_7F05C808");
    // Writes the transform from a direction vector (APickupLife's slot 14).
    void SetPositionAndDirection(const TVector4 &a_rVec, const TVector4 &a_rDir);
    // Returns 1 when the model has a hierarchy to which the scroll/alpha
    // setters apply (fn_7F05C5C4).
    TINT HasFXMaterial() __asm__("fn_7F05C5C4");
    void SetBoundingSphere(const TVector4 &a_rVec) __asm__("fn_7F05D2F0");
    // Sets the vector at 0x20 (TUnk7F1D9EBC's glow scale goes through an
    // inline like this: the copy reads the source from the frame).
    void SetUnk20(const TVector4 &a_rVec) TSTRIPPED;
    void SetUnk50(const TVector4 &a_rVec) TSTRIPPED;
    // The three lighting vectors (TUnk7F053798::LightInstance).
    void SetUnk60(const TVector4 &a_rVec) TSTRIPPED;
    void SetUnk70(const TVector4 &a_rVec) TSTRIPPED;
    void SetUnk80(const TVector4 &a_rVec) TSTRIPPED;
    void SetVisible(TINT a_iUnk) __asm__("fn_7F05C010");
    // Applies a vector to the model's FX state (AProjectileDebris).
    void SetDirection(const TVector4 &a_rVec);
    void Unk7F05D0AC();
    // Sets the owner's transform from a matrix built with a_rMatrix.
    // fn_7F05BBAC reads the named-animation chain through this object's
    // +4, +8 and +C pointers.
    TUnk7F05BBAC *GetSkeleton();
    // The model's name (Toshi's name for the object at model+0x20).
    TString8 *GetModelName();
    // Registers a callback and its argument on the model.
    void SetCallback(void (*a_pCallback)(void *), void *a_pArg) __asm__("fn_7F05D948");
    // Sets the model cache's 0x48 flag.
    void MarkModelUsed();
    // fn_7F05D9BC(a_iState, a_fTime) writes four fields at 0xA8..0xB4.
    void SetCulled(TINT a_iUnk) __asm__("fn_7F05C0D0");
    void RunCallback();
    void BlendToState(TINT a_iState, TFLOAT a_fTime);
    void Unk7F05CA5C() __asm__("fn_7F05CA5C");
    // Called by APropLever's slot 34 through the animatable object's model.
    void Unk7F05CB24() __asm__("fn_7F05CB24");
    // Three pointers deep from 0x4: the skeleton instance. fn_7F05BBAC reads
    // one more level; ATimmyWeapon.h declares it on TUnk7F18AF44, the
    // "PowerupData" object, which may be a model instance too (open).
    TSkeletonInstance *GetSkeletonInstance();
    void SetPosition(const TVector4 &a_rVec);
    void SetBillboardUp(const TVector4 &a_rVec);
    void SetBlendModeByClass() __asm__("fn_7F05CBEC");
    void UpdateBillboard();
    void SetFXBlendMode2();
    // Sets the model's transform from a_rcTransform (r3 is the model, r4
    // the matrix, which is only read).
    void SetMatrix(const TMatrix44 &a_rcTransform) __asm__("fn_7F05BBDC");
    // Returns fn_7F05C16C()'s result; on -1 it calls fn_7F2A247C with a_rName.
    TINT GetBone(const TString8 &a_rName);
    // Writes the transform of a bone into a_rMatrix (the bone index comes
    // from GetBone).
    void GetBoneLocalMatrix(TINT a_iBone, TMatrix44 &a_rMatrix) __asm__("fn_7F05C214");
    // Multiplies a_rMatrix by matrices built from the model's transform.
    void GetBoneMatrix(TINT a_iUnk, TMatrix44 &a_rMatrix) __asm__("fn_7F05C25C");
    // Walks the child list and sets two float properties on the AFXMesh
    // nodes (ACrystalFireCrack).
    void SetFXMeshValues(TFLOAT a_fUnk1, TINT a_iUnk1, TFLOAT a_fUnk2, TINT a_iUnk2);
    // APropPrismMain's constructor and slot 34 call these three on its
    // two models; their arguments and return types come from those calls.
    void Unk7F05CEC8(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F05CEC8");
    void Unk7F05CD80(TINT a_iUnk) __asm__("fn_7F05CD80");
    // Scales the model's size (called by the two pickup helpers).
    void AddTurn(TFLOAT a_fUnk) __asm__("fn_7F05D520");
};

// Defined after the class: in-class definitions are also emitted out of
// line in AModelInstance.cpp (it has the vtable; -fno-weak), which the
// original doesn't have.
inline void AModelInstance::Delete()
{
    delete this;
}

inline void AModelInstance::SetUnk20(const TVector4 &a_rVec)
{
    m_vUnk20 = a_rVec;
}

inline void AModelInstance::SetUnk50(const TVector4 &a_rVec)
{
    m_vUnk50 = a_rVec;
}

inline void AModelInstance::SetUnk60(const TVector4 &a_rVec)
{
    m_vUnk60 = a_rVec;
}

inline void AModelInstance::SetUnk70(const TVector4 &a_rVec)
{
    m_vUnk70 = a_rVec;
}

inline void AModelInstance::SetUnk80(const TVector4 &a_rVec)
{
    m_vUnk80 = a_rVec;
}

// The same value in x, y and z of the vector at 0x20 and 1 in w (the glow
// scale of APropShieldGenerator and APropPortal). A free inline function,
// not a member: as a member of this class with a vtable it would get an
// out-of-line copy in AModelInstance's unit, whose original has no copy
// and no trailing 1.0f.
inline void SetModelUnk20(AModelInstance *a_pModel, TFLOAT a_fValue)
{
    a_pModel->m_vUnk20.Set(a_fValue, a_fValue, a_fValue, 1.0f);
}

// Compares the first word of a TRef's pointer with a_iUnk (defined in game/ADoomsdayTrooper.cpp).
TBOOL Unk7F0D11F4(TINT a_iUnk, TRef<AModelInstance> *a_pRef);

inline class TUnk7F2A40E0 *AModelInstance::GetSceneObject() const { return (class TUnk7F2A40E0 *)m_pUnk04; }

#endif
