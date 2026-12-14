// Unit 0x7F19421C-0x7F1948BC (was game/Unk7F19421C.cpp): AWeaponGhostWail
// (include/game/AWeaponGhostWail.h).
#include <new>
// TRenderName.h's "[ERROR]" string follows "bad_alloc" in this unit's .rodata.
#include "toshi/TRenderName.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "toshi/TMatrix44.h"
#include "game/AWeaponGhostWail.h"
#include "game/AProjectileGhostWail.h"
#include "game/APlayerEntity.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195960.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195C40.h"

extern const TFLOAT lbl_801984CC;

// The four keyframe values of each wail's projectile.
struct AWeaponGhostWailKeys {
    TFLOAT fUnk1;
    TFLOAT fTime1;
    TFLOAT fUnk2;
    TFLOAT fTime2;
};

static const TFLOAT s_afSpeed[2] = { 3.0f, 4.0f };
static const TFLOAT s_afSpeedUpgraded[2] = { 6.0f, 7.5f };
static const TFLOAT s_afUnk168[2] = { 2.9f, 4.5f };
static const TFLOAT s_afUnk170[2] = { 5.5f, 5.5f };
static const TFLOAT s_afUnk178[2] = { 10.0f, 10.0f };
static const TFLOAT s_afUnk180[2] = { 1.0f, 0.75f };

TDEFINE_CLASS(AWeaponGhostWail, TObject, 0x10000, 4);

// Written in place in .rodata (a static table would go to the end), after
// GetClass so that the static initialiser keeps its GetClass name.
extern const AWeaponGhostWailKeys s_aAWeaponGhostWailKeys[2];
const AWeaponGhostWailKeys s_aAWeaponGhostWailKeys[2] = {
    { 3.0f, 1.125f, -0.87f, 0.0f },
    { 2.1f, 0.89f, -1.127f, 0.0f },
};

AWeaponGhostWail::AWeaponGhostWail()
{
    m_bActive = TFALSE;
    m_iUnk20 = 0;
    m_fUnk24 = 0.0f;
    for (TINT i = 0; i < 2; i++) {
    }
}

AWeaponGhostWail::~AWeaponGhostWail()
{
}

void AWeaponGhostWail::Unk7F19431C()
{
    if (!m_bActive) {
        m_bActive = TTRUE;
        for (TINT i = 0; i < 2; i++)
            m_afTimers[i] = -TUnk8019599C::ms_pSingleton->m_pUnk34->m_afUnk15C[i];
    }
}

void AWeaponGhostWail::Unk7F194364()
{
    m_bActive = TFALSE;
}

void AWeaponGhostWail::Unk7F194370()
{
    if (m_bActive) {
        m_bActive = TFALSE;
        Unk7F1947B4(0);
        m_fUnk24 = 0.0f;
    }
}

void AWeaponGhostWail::Unk7F18BA14(void *a_pEntity)
{
    m_iHeadBone = ((APlayerEntity *)a_pEntity)->m_pAnimD0->GetModelRef()->Unk7F05C1C0(TString8("c_head", TNULL));
    m_pEntity = a_pEntity;
}

void AWeaponGhostWail::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    if (m_bActive == TTRUE) {
        const AWeaponGhostWailKeys *pKeys = s_aAWeaponGhostWailKeys;
        for (TINT i = 0; i < 2; pKeys++, i++) {
            m_afTimers[i] += a_fDeltaTime;
            TFLOAT fInterval = TUnk8019599C::ms_pSingleton->m_pUnk34->m_afUnk164[i];
            if (!(fInterval >= m_afTimers[i])) {
                m_afTimers[i] -= fInterval;

                TMatrix44 oMatrix;
                {
                    TRef<AModelInstance> ref = ((APlayerEntity *)m_pEntity)->m_pAnimD0->GetModelRef();
                    ref->Unk7F05C25C(m_iHeadBone, oMatrix);
                }
                oMatrix.Unk7F293218(-lbl_801984CC);
                const TVector4 &rPosition = oMatrix.GetTranslation();

                TINT iUpgraded = TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(3), 3);
                // The original takes s_afSpeed when this is nonzero and the
                // larger s_afSpeedUpgraded when it is 0 (li s_afSpeed; bne;
                // li s_afSpeedUpgraded), so one of the two names is backwards.
                // Still 13 off: the result is copied with mr. (r27) where the
                // original keeps mr r28 and a separate cmpwi.
                AProjectileGhostWail *pWail = (AProjectileGhostWail *)TUnk80195C20::ms_pSingleton->Unk7F16D5C4(
                    0xE, rPosition,
                    oMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * (iUpgraded == 0 ? s_afSpeedUpgraded : s_afSpeed)[i]);
                if (pWail) {
                    pWail->Unk7F185CA8(s_afUnk168[i], (ANTWorldEntity *)m_pEntity, s_afUnk170[i], oMatrix,
                                       s_afUnk178[i], pKeys->fUnk1, pKeys->fTime1, pKeys->fUnk2,
                                       pKeys->fTime2, s_afUnk180[i], iUpgraded);
                    Unk7F18B8E0(1, 2, 2);
                }
                TUnk80195960::ms_pSingleton->Unk7F071F60(2, 0.06f, fInterval * 0.5f);
            }
        }

        m_fUnk24 += a_fDeltaTime;
        TFLOAT fDrain = m_fUnk24 * TUnk80195C40::ms_pSingleton->Unk7F1965B0(Unk7F18BA04(), 1);
        if (!(fDrain < 1.0f)) {
            ((APlayerEntity *)m_pEntity)->Unk7F0A0190(-(TINT)fDrain);
            m_fUnk24 = 0.0f;
        }
    }
}

void AWeaponGhostWail::Unk7F1947B4(TINT a_iUnk)
{
    m_iUnk20 = a_iUnk;
}
