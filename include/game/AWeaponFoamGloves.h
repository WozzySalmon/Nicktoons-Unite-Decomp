#ifndef GAME_AWEAPONFOAMGLOVES_H
#define GAME_AWEAPONFOAMGLOVES_H

#include "game/AWeapon.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AGameplayData.h"
#include "game/AWeaponManager.h"
#include "game/AModelManager.h"
#include "game/ASoakSlamShockwave.h"
#include "game/ANTWorldEntity.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TModelSceneObjectView.h"
#include "game/AMissileEffect.h"
#include "game/AWeaponFlareGunImpl.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

// The one-argument declaration of fn_7F312390 from AWeaponGhostFist.h;
// the callee only reads f1. Including that header here would emit its
// ribbon strings twice in this unit's .rodata.
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

// Jimmy's foam gloves (0x74 bytes). No Toshi decomp has this class, so its
// own functions keep their addresses' names. It keeps two glove models and
// two effects, and trails the fists with a ribbon effect.
class AWeaponFoamGloves : public AWeapon {
    TDECLARE_CLASS();

public:
    AWeaponFoamGloves();
    virtual ~AWeaponFoamGloves();

    virtual TINT GetWeaponType();
    virtual void Update(TFLOAT a_fDeltaTime);
    virtual void Fire(const TVector4 &a_rVec, TBOOL a_bUnk);
    virtual void SetOwner(void *a_pEntity);
    virtual void SetVisible(TBOOL a_bUnk);

    void SetGloveScale(TFLOAT a_fScale);
    void UpdateGloves();
    void StartInflating(TBOOL a_bUnk1, TBOOL a_bUnk2, TFLOAT a_fUnk);
    void InflateGlove(TINT a_iIndex);
    void UpdateInflateEffects(TFLOAT a_fDeltaTime);
    void ReleaseGloves();
    void MirrorMatrix(const TMatrix44 &a_rcIn, TMatrix44 &a_rMatrix);

    // Strings left in this unit's .rodata by inline functions whose code
    // the original linker removed. No function here calls them.

    TINT m_iRightGloveBone;              // 0x10
    TINT m_iLeftGloveBone;              // 0x14
    TINT m_iRightHandBone;              // 0x18
    TINT m_iLeftHandBone;              // 0x1C
    TFLOAT m_fGloveScale;            // 0x20
    TINT m_iPunching;              // 0x24
    TRef<AModelInstance> m_pLeftGlove;  // 0x28
    TRef<AModelInstance> m_pRightGlove;  // 0x2C
    TINT m_iRightBone;              // 0x30
    TINT m_iLeftBone;              // 0x34
    TINT m_iUnk38;              // 0x38
    TINT m_iInflating;              // 0x3C
    AMissileEffect *m_pRightRibbon;     // 0x40
    AMissileEffect *m_pLeftRibbon;     // 0x44
    AParticleEmitter *m_pEmitter;  // 0x48
    TFLOAT m_fLeftScale;            // 0x4C
    TFLOAT m_fRightScale;            // 0x50
    TINT m_iMainLocatorBone;              // 0x54
    TRef<AModelInstance> m_apTrailModels[2]; // 0x58
    TFLOAT m_afTrailTimes[2];        // 0x60
    TINT m_iEffectsActive;              // 0x68
    TFLOAT m_fScaleSpeed;            // 0x6C
    void *m_pMatrixBuffer;             // 0x70
};

inline TINT AWeaponFoamGloves::GetWeaponType() { return 7; }

extern TVector4 s_oFoamGloveScale;
extern TFLOAT s_fFoamGlovesAimCache;
extern TINT s_iFoamGlovesAimInitialised;
// 4-byte pooled names in .sbss (the code reaches them through r13).
extern TPString8 g_strJumpSlamBob __asm__("g_strJumpSlamBob");
extern TPString8 g_strDustRing __asm__("g_strDustRing");

#endif
