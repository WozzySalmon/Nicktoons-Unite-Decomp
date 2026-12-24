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
#include "game/AGameplayData.h"
#include "game/ACameraController.h"
#include "game/AProjectileManager.h"
#include "game/AWeaponManager.h"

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
    m_iWailState = 0;
    m_fDrainTime = 0.0f;
    for (TINT i = 0; i < 2; i++) {
    }
}

AWeaponGhostWail::~AWeaponGhostWail()
{
}

void AWeaponGhostWail::StartWail()
{
    if (!m_bActive) {
        m_bActive = TTRUE;
        for (TINT i = 0; i < 2; i++)
            m_afTimers[i] = -AGameplayData::ms_pSingleton->m_pEffects->m_afWailDelays[i];
    }
}

void AWeaponGhostWail::EndWail()
{
    m_bActive = TFALSE;
}

void AWeaponGhostWail::CancelWail()
{
    if (m_bActive) {
        m_bActive = TFALSE;
        SetWailState(0);
        m_fDrainTime = 0.0f;
    }
}

void AWeaponGhostWail::SetOwner(void *a_pEntity)
{
    m_iHeadBone = ((APlayerEntity *)a_pEntity)->m_pAnimD0->GetModelRef()->GetBone(TString8("c_head", TNULL));
    m_pEntity = a_pEntity;
}

void AWeaponGhostWail::Update(TFLOAT a_fDeltaTime)
{
    if (m_bActive == TTRUE) {
        const AWeaponGhostWailKeys *pKeys = s_aAWeaponGhostWailKeys;
        for (TINT i = 0; i < 2; pKeys++, i++) {
            m_afTimers[i] += a_fDeltaTime;
            TFLOAT fInterval = AGameplayData::ms_pSingleton->m_pEffects->m_afWailIntervals[i];
            if (fInterval < m_afTimers[i]) {
                m_afTimers[i] -= fInterval;

                TMatrix44 oMatrix;
                {
                    TRef<AModelInstance> ref = ((APlayerEntity *)m_pEntity)->m_pAnimD0->GetModelRef();
                    ref->GetBoneMatrix(m_iHeadBone, oMatrix);
                }
                oMatrix.RotateX2(-lbl_801984CC);
                const TVector4 &rPosition = oMatrix.GetTranslation();

                TINT iUpgraded = AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(3), 3);
                // Left: the original tests this in a block of its own (mr r28;
                // cmpwi), as if a test that GCC finds certain only in its combine
                // pass stood between. `if ((iUpgraded & 511) < 0)` here gives
                // every instruction but one swapped pair; what it was isn't known.
                AProjectileGhostWail *pWail = (AProjectileGhostWail *)AProjectileManager::ms_pSingleton->Fire(
                    0xE, rPosition,
                    oMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * (iUpgraded == 0 ? s_afSpeed[i] : s_afSpeedUpgraded[i]));
                if (pWail) {
                    pWail->SetUp(s_afUnk168[i], (ANTWorldEntity *)m_pEntity, s_afUnk170[i], oMatrix,
                                       s_afUnk178[i], pKeys->fUnk1, pKeys->fTime1, pKeys->fUnk2,
                                       pKeys->fTime2, s_afUnk180[i], iUpgraded);
                    Rumble(1, 2, 2);
                }
                ACameraController::ms_pSingleton->AddShake(2, 0.06f, fInterval * 0.5f);
            }
        }

        m_fDrainTime += a_fDeltaTime;
        TFLOAT fDrain = m_fDrainTime * AWeaponManager::ms_pSingleton->GetEnergyCost(GetWeaponType(), 1);
        if (fDrain >= 1.0f) {
            ((APlayerEntity *)m_pEntity)->AddEnergy(-(TINT)fDrain);
            m_fDrainTime = 0.0f;
        }
    }
}

void AWeaponGhostWail::SetWailState(TINT a_iUnk)
{
    m_iWailState = a_iUnk;
}
