// Unit 0x7F19421C-0x7F1948BC (was game/AWeaponGhostWail.cpp): AWeaponGhostWail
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

extern const TFLOAT g_fHalfPi;

// The four keyframe values of each wail's projectile.
struct AWeaponGhostWailKeys {
    TFLOAT fUnk1;
    TFLOAT fTime1;
    TFLOAT fUnk2;
    TFLOAT fTime2;
};

// Both wails' keyframes. The update reads them through an operator[] as
// T2Array has (its address comes from the array's start); T2Array itself can't
// be filled in place.
class AWeaponGhostWailKeyTable {
public:
    const AWeaponGhostWailKeys &operator[](TINT a_iIndex) const { return m_aKeys[a_iIndex]; }

    AWeaponGhostWailKeys m_aKeys[2];
};

// The level picks the speed through an inline test; the name is a guess.
static inline TBOOL IsFirstLevel(TINT a_iLevel) { return a_iLevel == 0; }

static const TFLOAT s_afSpeed[2] = { 3.0f, 4.0f };
static const TFLOAT s_afSpeedUpgraded[2] = { 6.0f, 7.5f };
static const TFLOAT s_afUnk168[2] = { 2.9f, 4.5f };
static const TFLOAT s_afUnk170[2] = { 5.5f, 5.5f };
static const TFLOAT s_afUnk178[2] = { 10.0f, 10.0f };
static const TFLOAT s_afUnk180[2] = { 1.0f, 0.75f };

TDEFINE_CLASS(AWeaponGhostWail, TObject, 0x10000, 4);

// Written in place in .rodata (a static table would go to the end), after
// GetClass so that the static initialiser keeps its GetClass name.
extern const AWeaponGhostWailKeyTable s_aAWeaponGhostWailKeys;
const AWeaponGhostWailKeyTable s_aAWeaponGhostWailKeys = { {
    { 3.0f, 1.125f, -0.87f, 0.0f },
    { 2.1f, 0.89f, -1.127f, 0.0f },
} };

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
    m_iHeadBone = ((APlayerEntity *)a_pEntity)->m_pAnimatable->GetModelRef()->GetBone(TString8("c_head", TNULL));
    m_pEntity = a_pEntity;
}

void AWeaponGhostWail::Update(TFLOAT a_fDeltaTime)
{
    if (m_bActive == TTRUE) {
        for (TINT i = 0; i < 2; i++) {
            m_afTimers[i] += a_fDeltaTime;
            TFLOAT fInterval = AGameplayData::ms_pSingleton->m_pEffects->m_afWailIntervals[i];
            if (fInterval < m_afTimers[i]) {
                m_afTimers[i] -= fInterval;

                TMatrix44 oMatrix;
                {
                    TRef<AModelInstance> ref = ((APlayerEntity *)m_pEntity)->m_pAnimatable->GetModelRef();
                    ref->GetBoneMatrix(m_iHeadBone, oMatrix);
                }
                oMatrix.RotateX2(-g_fHalfPi);
                const TVector4 &rPosition = oMatrix.GetTranslation();

                TINT iLevel = AWeaponManager::ms_pSingleton->GetLevel(AWeaponManager::GetWeaponOwner(3), 3);
                AProjectileGhostWail *pWail = (AProjectileGhostWail *)AProjectileManager::ms_pSingleton->Fire(
                    0xE, rPosition,
                    oMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * (IsFirstLevel(iLevel) ? s_afSpeed[i] : s_afSpeedUpgraded[i]));
                if (pWail) {
                    pWail->SetUp(s_afUnk168[i], (ANTWorldEntity *)m_pEntity, s_afUnk170[i], oMatrix,
                                       s_afUnk178[i], s_aAWeaponGhostWailKeys[i].fUnk1, s_aAWeaponGhostWailKeys[i].fTime1,
                                       s_aAWeaponGhostWailKeys[i].fUnk2, s_aAWeaponGhostWailKeys[i].fTime2,
                                       s_afUnk180[i], iLevel);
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

void AWeaponGhostWail::SetWailState(TINT a_iWailState)
{
    m_iWailState = a_iWailState;
}
