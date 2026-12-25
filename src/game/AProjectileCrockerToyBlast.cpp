// Unit 0x7F170D7C-0x7F1720E8 (was game/AProjectileCrockerToyBlast.cpp):
// AProjectileCrockerToyBlast (include/game/AProjectileCrockerToyBlast.h).

#include <new>
// Nothing here calls TTextureFactory, but the original's .rodata has its
// strings between "bad_alloc" and this unit's floats.
#include "toshi/TTextureFactory.h"
#include "game/AProjectileCrockerToyBlast.h"
#include "game/ANTCharEntity.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AGndMotorComponent.h"
#include "game/ACollisionManager2.h"
#include "game/AEntityHash.h"
#include "game/ACrocker.h"

// The same label AProjectileCrockerSeekerMissile uses for its trace argument.
extern TINT g_uiProjectileHitMask;

TDEFINE_CLASS(AProjectileCrockerToyBlast, AProjectile, 0x10000, 16);

AProjectileCrockerToyBlast::AProjectileCrockerToyBlast()
    : AProjectile(0x1C), m_iStage(0), m_pShooter(TNULL), m_fRadius(0.01f), m_fGlowTime(0.75f)
{
}

AProjectileCrockerToyBlast::~AProjectileCrockerToyBlast()
{
}

void AProjectileCrockerToyBlast::FireFrom(const TVector4 &a_rcPosition, const TVector4 &a_rcVelocity)
{
    m_vPosition = a_rcPosition;
    m_vVelocity = a_rcVelocity;
    m_iActive = 1;
    ResetLifeTime();

    {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("fx_crockerbluegrenadewave", TNULL);
        m_pImpactModel3 = pManager->CreateInstance(oName);
    }
    m_pImpactModel3->SetVisible(0);
    m_pImpactModel3->SetBlendModeAlpha();
    m_pImpactModel3->SetMatrix(TMatrix44::IDENTITY);
    m_fRadius = 0.01f;
    m_fGlowTime = 0.75f;
    SetModelUnk20(m_pImpactModel3, m_fRadius);
    m_pImpactModel3->SetOpacity(0.0f);

    {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("fx_crockerbluegrenade", TNULL);
        m_pFlightModel1 = pManager->CreateInstance(oName);
    }
    m_pFlightModel1->SetVisible(1);
    m_pFlightModel1->SetBlendModeByClass();
    m_pFlightModel1->SetPosition(a_rcPosition);
    m_pFlightModel1->SetMatrix(TMatrix44::IDENTITY);

    {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("fx_crockerbluegrenadeglow", TNULL);
        m_pFlightModel2 = pManager->CreateInstance(oName);
    }
    m_pFlightModel2->SetVisible(1);
    m_pFlightModel2->SetBlendModeByClass();
    m_pFlightModel2->SetPosition(a_rcPosition);
    m_pFlightModel2->SetMatrix(TMatrix44::IDENTITY);
    m_pFlightModel2->m_iFlags |= 0x10;

    {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("fx_crockerbluegrenadeexplosion", TNULL);
        m_pImpactModel1 = pManager->CreateInstance(oName);
    }
    m_pImpactModel1->SetVisible(0);
    m_pImpactModel1->SetBlendModeAlpha();
    m_pImpactModel1->SetMatrix(TMatrix44::IDENTITY);

    {
        AModelManager *pManager = AModelManager::ms_pSingleton;
        TString8 oName("fx_crockerbluegrenadeexplosionglow", TNULL);
        m_pImpactModel2 = pManager->CreateInstance(oName);
    }
    m_pImpactModel2->SetVisible(0);
    m_pImpactModel2->SetBlendModeAlpha();
    m_pImpactModel2->SetMatrix(TMatrix44::IDENTITY);
    m_pImpactModel2->m_iFlags |= 0x10;

    m_iStage = 1;
    m_apHit[0] = TNULL;
}

void AProjectileCrockerToyBlast::Update(TFLOAT a_fDeltaTime)
{
    switch (m_iStage) {
    case 0:
        break;
    case 1: {
        m_oJump.Update(a_fDeltaTime);
        TVector4 oTarget;
        m_oJump.GetPosition(oTarget, 0.0f);
        TVector4 oDirection = oTarget - m_vPosition;
        oDirection.Normalise();
        TFLOAT fDistance = TVector4::Distance(oTarget, m_vPosition);

        // The fifth argument is the object the ray ignores. Other projectiles
        // pass the shooter's m_pCollision (0x20); the original reads 0x30 here
        // and in AProjectileCrockerSpawnGrunt, which holds no pointer (0 after a
        // sequence, so the ray ignores nothing; the constructor doesn't set it).
        ACollisionHitList oHits;
        ACollisionObject *pRayHit = ACollisionManager2::ms_pSingleton->CollideRay(
            m_vPosition, oDirection, fDistance, &oHits, m_pShooter->m_pCollision, TNULL, 0,
            -0x93, g_uiProjectileHitMask);
        if (m_oJump.IsFinished() || pRayHit != TNULL) {
            m_pFlightModel1->SetVisible(0);
            m_pFlightModel2->SetVisible(0);

            // Looks up from the impact for the ground (the distance comes
            // back shortened to the hit).
            TFLOAT fGroundDistance = 3.0f;
            ACollisionObject *pGroundHit = ACollisionManager2::ms_pSingleton->CollideRay(
                m_vPosition, TVector4::VEC_POSY, fGroundDistance, &oHits,
                m_pShooter->m_pCollision, TNULL, 1, -0xB1, 0x27);
            TVector4 oPosition = TVector4::VEC_ZERO;
            if (pGroundHit != TNULL)
                oPosition = m_vPosition + TVector4::VEC_POSY * fGroundDistance;
            else
                oPosition = m_vPosition + oDirection * fDistance;
            oPosition.y += -0.02f;

            m_pImpactModel1->SetPosition(oPosition);
            m_pImpactModel2->SetPosition(oPosition);
            SetModelUnk20(m_pImpactModel1, m_fRadius * 0.55f);
            SetModelUnk20(m_pImpactModel2, m_fRadius * 0.55f);
            m_pImpactModel1->SetVisible(1);
            m_pImpactModel2->SetVisible(1);
            m_pImpactModel3->SetPosition(oPosition);
            m_pImpactModel3->SetVisible(1);
            m_iStage = 2;
            return;
        }
        m_pFlightModel1->SetPosition(m_vPosition);
        m_pFlightModel2->SetPosition(m_vPosition);
        m_vPosition = oTarget;
        return;
    }
    case 2:
        UpdateBlast(a_fDeltaTime);
        HitCharactersInBlast();
        SetModelUnk20(m_pImpactModel1, m_fRadius * 0.55f);
        SetModelUnk20(m_pImpactModel2, m_fRadius * 0.55f);
        m_pImpactModel1->SetOpacity(m_pImpactModel3->GetOpacity());
        m_pImpactModel2->SetOpacity(m_pImpactModel3->GetOpacity());
        if (m_fGlowTime == 0.0f)
            Finish();
        return;
    }
}

void AProjectileCrockerToyBlast::UpdateBillboards()
{
    if (m_pFlightModel2)
        m_pFlightModel2->UpdateBillboard();
    if (m_pImpactModel2)
        m_pImpactModel2->UpdateBillboard();
}

void AProjectileCrockerToyBlast::Finish()
{
    if (m_pImpactModel3) {
        AModelInstance *pModel = m_pImpactModel3.Get();
        m_pImpactModel3 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pFlightModel1) {
        AModelInstance *pModel = m_pFlightModel1.Get();
        m_pFlightModel1 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pFlightModel2) {
        AModelInstance *pModel = m_pFlightModel2.Get();
        m_pFlightModel2 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pImpactModel1) {
        AModelInstance *pModel = m_pImpactModel1.Get();
        m_pImpactModel1 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    if (m_pImpactModel2) {
        AModelInstance *pModel = m_pImpactModel2.Get();
        m_pImpactModel2 = TNULL;
        AModelManager::ms_pSingleton->DestroyInstance(pModel);
    }
    m_iStage = 0;
    AProjectile::Finish();
}

void AProjectileCrockerToyBlast::OnLifeTimeEnd()
{
    Finish();
}

void AProjectileCrockerToyBlast::LaunchAt(const TVector4 &a_rTarget)
{
    TVector4 oDirection(0.0f, 9.8f, 0.0f, 1.0f);
    m_oJump.Create(oDirection, m_vPosition, a_rTarget,
                                            m_vPosition.y - 2.0f);
}

void AProjectileCrockerToyBlast::UpdateBlast(TFLOAT a_fDeltaTime)
{
    m_fRadius += a_fDeltaTime * 8.0f;
    SetModelUnk20(m_pImpactModel3, m_fRadius);
    m_fGlowTime -= a_fDeltaTime;
    if (m_fGlowTime < 0.0f)
        m_fGlowTime = 0.0f;
    TFLOAT fScale = m_fGlowTime * (4.0f / 3.0f);
    if (fScale > 0.5f)
        m_pImpactModel3->SetOpacity(1.0f);
    else
        m_pImpactModel3->SetOpacity(fScale + fScale);
}

void AProjectileCrockerToyBlast::HitCharactersInBlast()
{
    TUINT32 uiCount;
    TUINT32 i = 0;
    TUINT32 iNext;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vPosition, m_fRadius * 0.5f, &uiCount,
                                                                          TNULL, 0, 0x1F4, 0);
    for (; i < uiCount; i = iNext) {
        iNext = i + 1;
        if (pResults[i].m_pEntity->IsA(&ANTCharEntity::ms_oClass)) {
            ANTWorldEntity *pEntity = pResults[i].m_pEntity;
            AMotorComponent *pMotor = pEntity->m_oComponents.m_pMotor;
            if (pMotor->IsA(&AGndMotorComponent::ms_oClass)) {
                if (pMotor->IsOnGround()) {
                    TBOOL bFound = TFALSE;
                    TINT iSlot = 0;
                    if (m_apHit[iSlot] != TNULL) {
                        ANTWorldEntity **ppHit = m_apHit;
                        TINT j = 12;
                        do {
                            if (*ppHit++ == pEntity)
                                bFound = TTRUE;
                            iSlot++;
                            if (m_apHit[iSlot] == TNULL)
                                break;
                        } while (--j != 0);
                    }
                    if (!bFound) {
                        m_apHit[iSlot] = pEntity;
                        m_apHit[iSlot + 1] = TNULL;
                        pEntity->HandleMessage((TObject *)this, 0x5D, &m_vPosition);
                    }
                }
            }
        }
    }
}

// Stand-in for a stripped function: its -1.0f sits before the vtable.
static TSTRIPPED void AProjectileCrockerToyBlast_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = -1.0f; }
