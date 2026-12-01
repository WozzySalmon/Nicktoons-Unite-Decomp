#ifndef GAME_AWEAPONFOAMGLOVES_H
#define GAME_AWEAPONFOAMGLOVES_H

#include "game/AWeapon.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F1F53C4.h"
#include "game/ANTWorldEntity.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F2A7624.h"
#include "game/TUnk7F1E6BEC.h"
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

    virtual TINT Unk7F18BA04();
    virtual void Unk7F18BA0C(TFLOAT a_fDeltaTime);
    virtual void Unk7F18BA10(const TVector4 &a_rVec, TBOOL a_bUnk);
    virtual void Unk7F18BA14(void *a_pEntity);
    virtual void Unk7F18B490(TBOOL a_bUnk);

    void Unk7F190778(TFLOAT a_fScale);
    void Unk7F190DB8();
    void Unk7F1913E0(TBOOL a_bUnk1, TBOOL a_bUnk2, TFLOAT a_fUnk);
    void Unk7F19144C(TINT a_iIndex);
    void Unk7F1914BC(TFLOAT a_fDeltaTime);
    void Unk7F191768();
    void Unk7F191A30(const TVector4 *a_pVec, TMatrix44 &a_rMatrix);

    // Strings left in this unit's .rodata by inline functions whose code
    // the original linker removed. No function here calls them.
    const TCHAR *UnkStrippedHAL1() TSTRIPPED;
    const TCHAR *UnkStrippedHAL2() TSTRIPPED;
    const TCHAR *UnkStrippedRibbon1() TSTRIPPED;
    const TCHAR *UnkStrippedRibbon2() TSTRIPPED;
    const TCHAR *UnkStrippedRibbon3() TSTRIPPED;

    TINT m_iUnk10;              // 0x10
    TINT m_iUnk14;              // 0x14
    TINT m_iUnk18;              // 0x18
    TINT m_iUnk1C;              // 0x1C
    TFLOAT m_fUnk20;            // 0x20
    TINT m_iUnk24;              // 0x24
    TRef<AModelInstance> m_pUnk28;  // 0x28
    TRef<AModelInstance> m_pUnk2C;  // 0x2C
    TINT m_iUnk30;              // 0x30
    TINT m_iUnk34;              // 0x34
    TINT m_iUnk38;              // 0x38
    TINT m_iUnk3C;              // 0x3C
    TUnk7F1E6BEC *m_pUnk40;     // 0x40
    TUnk7F1E6BEC *m_pUnk44;     // 0x44
    AParticleEmitter *m_pUnk48;  // 0x48
    TFLOAT m_fUnk4C;            // 0x4C
    TFLOAT m_fUnk50;            // 0x50
    TINT m_iUnk54;              // 0x54
    TRef<AModelInstance> m_apUnk58[2]; // 0x58
    TFLOAT m_afUnk60[2];        // 0x60
    TINT m_iUnk68;              // 0x68
    TFLOAT m_fUnk6C;            // 0x6C
    void *m_pUnk70;             // 0x70
};

inline TINT AWeaponFoamGloves::Unk7F18BA04() { return 7; }
inline const TCHAR *AWeaponFoamGloves::UnkStrippedHAL1() { return "TTextureFactoryHAL"; }
inline const TCHAR *AWeaponFoamGloves::UnkStrippedHAL2() { return "TTextureResourceHAL"; }
inline const TCHAR *AWeaponFoamGloves::UnkStrippedRibbon1() { return "ribbon_particles"; }
inline const TCHAR *AWeaponFoamGloves::UnkStrippedRibbon2() { return "interp_ribbon_particles"; }
inline const TCHAR *AWeaponFoamGloves::UnkStrippedRibbon3() { return "bone_ribbon_particles"; }

extern TVector4 s_oFoamGloveScale;
extern const TFLOAT s_fFoamGloveAngle;
extern TFLOAT s_fFoamGlovesAimCache;
extern TINT s_iFoamGlovesAimInitialised;
// 4-byte pooled names in .sbss (the code reaches them through r13).
extern TPString8 lbl_801970FC __asm__("lbl_801970FC");
extern TPString8 lbl_80196F48 __asm__("lbl_80196F48");

#endif
