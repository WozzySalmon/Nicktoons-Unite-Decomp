// Unit 0x7F17031C-0x7F170D7C (was game/AProjectileCrockerSpawnGrunt.cpp):
// AProjectileCrockerSpawnGrunt (include/game/AProjectileCrockerSpawnGrunt.h).

#include <new>
// Nothing here uses these strings directly, but the original's .rodata has
// them after "bad_alloc" and before this unit's effect names.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileCrockerSpawnGrunt.h"
#include "game/ANTWorldEntity.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/ACollisionManager2.h"
#include "game/AEnemyManager.h"
#include "toshi/TQuaternion.h"
#include "toshi/TString8.h"
#include "game/ACrocker.h"

// The manager singleton, and the two globals the collision call uses.
extern const TQuaternion g_oIdentityQuat;
extern const TINT g_uiProjectileHitMask;

TDEFINE_CLASS(AProjectileCrockerSpawnGrunt, AProjectile, 0x10000, 16);

AProjectileCrockerSpawnGrunt::AProjectileCrockerSpawnGrunt()
    : AProjectile(0x1B)
{
}

AProjectileCrockerSpawnGrunt::~AProjectileCrockerSpawnGrunt()
{
}

void AProjectileCrockerSpawnGrunt::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();

    {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 sName("fx_crockerspawngrenade");
        m_pModel1 = pManager->CreateInstance(sName);
    }
    m_pModel1->SetVisible(1);
    m_pModel1->SetBlendModeByClass();
    m_pModel1->SetPosition(a_rcPosition);
    m_pModel1->SetMatrix(TMatrix44::IDENTITY);

    {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 sName("fx_crockerspawngrenadeglow");
        m_pModel2 = pManager->CreateInstance(sName);
    }
    m_pModel2->SetVisible(1);
    m_pModel2->SetBlendModeAlpha();
    m_pModel2->SetPosition(a_rcPosition);
    m_pModel2->SetMatrix(TMatrix44::IDENTITY);
    m_pModel2->m_iFlags |= 0x10;
}

// The enemy type the owner spawns: 2 while its m_iStage is 0, else 1.
static inline TINT GetGruntType(ACrocker *a_pOwner)
{
    if (a_pOwner && a_pOwner->m_iStage == 0)
        return 2;
    return 1;
}

void AProjectileCrockerSpawnGrunt::Update(TFLOAT a_fDeltaTime)
{
    AAIJumpTrajectory *pPlanner = &m_oJump;
    pPlanner->Update(a_fDeltaTime);
    TVector4 vPredict;
    pPlanner->GetPosition(vPredict, 0.0f);

    if (pPlanner->m_fTime > pPlanner->m_fDuration) {
        AEnemyManager::ms_pSingleton->SpawnEnemy(GetGruntType(m_pShooter), vPredict, g_oIdentityQuat, 1, 1, TNULL, 1,
                                                 TNULL, 1);
        Finish();
    } else {
        TVector4 vDirection = vPredict - m_vPosition;
        vDirection.Normalise();
        TFLOAT fDistance = TVector4::Distance(m_vPosition, vPredict);

        ACollisionHitList oHits;
        ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
            m_vPosition, vDirection, fDistance, &oHits, m_pShooter->m_pCollision, TNULL, 0, -0x93, g_uiProjectileHitMask);
        if (pHit) {
            TINT iType = GetGruntType(m_pShooter);
            if (!pHit->m_pOwner->IsA(&ANTWorldEntity::ms_oClass))
                AEnemyManager::ms_pSingleton->SpawnEnemy(iType, vPredict, g_oIdentityQuat, 1, 1, TNULL,
                                                         1, TNULL, 1);
            // The hit point and the surface normal: the original computes
            // both and uses neither.
            TVector4 vHitPoint = m_vPosition + vDirection * fDistance;
            TVector4 vNormal = vDirection;
            vNormal.Negate3();
            Finish();
        } else {
            m_pModel1->SetPosition(m_vPosition);
            m_pModel2->SetPosition(m_vPosition);
            m_vPosition = vPredict;
        }
    }
}

void AProjectileCrockerSpawnGrunt::UpdateBillboards()
{
    if (m_pModel2)
        m_pModel2->UpdateBillboard();
}

void AProjectileCrockerSpawnGrunt::Finish()
{
    if (m_pModel1) {
        AModelInstance *pOld = m_pModel1.Get();
        m_pModel1 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pOld);
    }
    if (m_pModel2) {
        AModelInstance *pOld = m_pModel2.Get();
        m_pModel2 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pOld);
    }
    AProjectile::Finish();
}

void AProjectileCrockerSpawnGrunt::OnLifeTimeEnd()
{
    Finish();
}

void AProjectileCrockerSpawnGrunt::LaunchAt(const TVector4 &a_rUnk)
{
    TVector4 vParams(0.0f, 9.8f, 0.0f, 1.0f);
    m_oJump.Create(vParams, m_vPosition, a_rUnk, m_vPosition.y - 1.0f);
}

// A stand-in for a function the original linker removed: the -1.0f just
// before the vtables in this unit's .rodata is its constant.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}
