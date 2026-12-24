// Unit 0x7F17031C-0x7F170D7C (was game/Unk7F17031C.cpp):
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

// The manager singleton, and the two globals the collision call uses.
extern const TQuaternion lbl_8012EEC0 __asm__("lbl_8012EEC0");
extern const TINT lbl_80198068 __asm__("lbl_80198068");

TDEFINE_CLASS(AProjectileCrockerSpawnGrunt, AProjectile, 0x10000, 16);

AProjectileCrockerSpawnGrunt::AProjectileCrockerSpawnGrunt()
    : AProjectile(0x1B)
{
}

AProjectileCrockerSpawnGrunt::~AProjectileCrockerSpawnGrunt()
{
}

void AProjectileCrockerSpawnGrunt::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vUnk10 = a_rUnk10;
    m_vUnk20 = a_rUnk20;
    m_iUnk30 = 1;
    ResetLifeTime();

    {
        AModelManager *pManager = lbl_801958A0;
        TString8 sName("fx_crockerspawngrenade");
        m_pUnk90 = pManager->CreateInstance(sName);
    }
    m_pUnk90->SetVisible(1);
    m_pUnk90->SetBlendModeByClass();
    m_pUnk90->SetPosition(a_rUnk10);
    m_pUnk90->SetMatrix(TMatrix44::IDENTITY);

    {
        AModelManager *pManager = lbl_801958A0;
        TString8 sName("fx_crockerspawngrenadeglow");
        m_pUnk94 = pManager->CreateInstance(sName);
    }
    m_pUnk94->SetVisible(1);
    m_pUnk94->SetBlendModeAlpha();
    m_pUnk94->SetPosition(a_rUnk10);
    m_pUnk94->SetMatrix(TMatrix44::IDENTITY);
    m_pUnk94->m_uiUnk14 |= 0x10;
}

// The enemy type the owner spawns: 2 while its m_iUnk410 is 0, else 1.
static inline TINT GetGruntType(TUnk7F170758 *a_pOwner)
{
    if (a_pOwner && a_pOwner->m_iUnk410 == 0)
        return 2;
    return 1;
}

void AProjectileCrockerSpawnGrunt::Update(TFLOAT a_fDeltaTime)
{
    AAIJumpTrajectory *pPlanner = &m_oUnk50;
    pPlanner->Update(a_fDeltaTime);
    TVector4 vPredict;
    pPlanner->GetPosition(vPredict, 0.0f);

    if (pPlanner->m_fUnk30 > pPlanner->m_fUnk34) {
        AEnemyManager::ms_pSingleton->SpawnEnemy(GetGruntType(m_pUnk40), vPredict, lbl_8012EEC0, 1, 1, TNULL, 1,
                                                 TNULL, 1);
        Finish();
    } else {
        TVector4 vDirection = vPredict - m_vUnk10;
        vDirection.Normalise();
        TFLOAT fDistance = TVector4::Distance(m_vUnk10, vPredict);

        ACollisionHitList oHits;
        ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(
            m_vUnk10, vDirection, fDistance, &oHits, m_pUnk40->m_pUnk30, TNULL, 0, -0x93, lbl_80198068);
        if (pHit) {
            TINT iType = GetGruntType(m_pUnk40);
            if (!pHit->m_pUnk34->IsA(&ANTWorldEntity::ms_oClass))
                AEnemyManager::ms_pSingleton->SpawnEnemy(iType, vPredict, lbl_8012EEC0, 1, 1, TNULL,
                                                         1, TNULL, 1);
            // The hit point and the surface normal: the original computes
            // both and uses neither.
            TVector4 vHitPoint = m_vUnk10 + vDirection * fDistance;
            TVector4 vNormal = vDirection;
            vNormal.Negate3();
            Finish();
        } else {
            m_pUnk90->SetPosition(m_vUnk10);
            m_pUnk94->SetPosition(m_vUnk10);
            m_vUnk10 = vPredict;
        }
    }
}

void AProjectileCrockerSpawnGrunt::UpdateBillboards()
{
    if (m_pUnk94)
        m_pUnk94->UpdateBillboard();
}

void AProjectileCrockerSpawnGrunt::Finish()
{
    if (m_pUnk90) {
        AModelInstance *pOld = m_pUnk90.Get();
        m_pUnk90 = TNULL;
        lbl_801958A0->DestroyInstance(pOld);
    }
    if (m_pUnk94) {
        AModelInstance *pOld = m_pUnk94.Get();
        m_pUnk94 = TNULL;
        lbl_801958A0->DestroyInstance(pOld);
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
    m_oUnk50.Create(vParams, m_vUnk10, a_rUnk, m_vUnk10.y - 1.0f);
}

// A stand-in for a function the original linker removed: the -1.0f just
// before the vtables in this unit's .rodata is its constant.
static TFLOAT UnkStripped() TSTRIPPED;
static TFLOAT UnkStripped()
{
    return -1.0f;
}
