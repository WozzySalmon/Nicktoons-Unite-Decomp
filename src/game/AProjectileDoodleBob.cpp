// Unit 0x7F17BA28-0x7F17DB40 (was game/AProjectileDoodleBob.cpp): AProjectileDoodleBob
// (include/game/AProjectileDoodleBob.h).
#include <new>
// The original's .rodata has TTextureFactory's strings after "bad_alloc",
// before this unit's floats and vtable.
#include "toshi/TSkeleton.h"
#include "toshi/TTextureFactory.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/ACameraCollisionEdge.h"
#include "game/ANamedAnimationSet.h"
#include "game/AAnimatableObject.h"
#include "game/ATimmyWeapon.h"
#include "game/AProjectileDoodleBob.h"
#include "game/APropSwitchPressure.h"
#include "game/ANTCharEntity.h"
#include "game/ARandom.h"
#include "game/ACollisionManager2.h"
#include "game/AGameplayData.h"
#include "game/AEntityHash.h"
#include "game/ADoodleBobPool.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "toshi/TMemory.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"

extern TPString8 g_strLoop __asm__("g_strLoop");

extern TPString8 g_strBobPaperplane __asm__("g_strBobPaperplane");

extern TPString8 g_strPooledIdle __asm__("g_strPooledIdle");

extern TPString8 g_strOpen __asm__("g_strOpen");

extern T2GlobalAllocator g_oGlobalAllocator;

// Free functions in game/ADoodleLure.cpp, which keeps the original's code.

// The vector template's functions (game/APropStamper.cpp).

// A proximity test on an entity (game/ADirectionHelpers.cpp).

TDEFINE_CLASS(AProjectileDoodleBob, TObject, 0x10000, 16);

AProjectileDoodleBob::AProjectileDoodleBob()
    : AProjectile(0x12), m_pThrower(TNULL), m_vDirection(TVector4::VEC_ZERO), m_vStartPosition(TVector4::VEC_ZERO),
      m_fTurnAngle(0.0f), m_iUnk84(0), m_pLure(TNULL), m_vLandPosition(TVector4::VEC_ZERO),
      m_vSwitchPosition(TVector4::VEC_ZERO), m_fTrailTime(0.0f)
{
    m_oFlightFlags.Clear();

    AAnimatableObjectManagerView *pTable = AAnimatableObjectManagerView::ms_pSingleton;
    void *pFound = pTable->FindType(&g_strBobPaperplane);
    if (!pFound) {
        m_pPlane = (AAnimatableObject *)pTable->CreateObjectFromModel(g_strBobPaperplane.GetString(), 0, 0);
    } else {
        m_pPlane = (AAnimatableObject *)pTable->CreateObjectFromType(pFound, 0, 0);
    }
    m_pPlane->SetVisible(0);
    CreateAnimations();
    m_pPlane->PlayAnimation(g_strPooledIdle);
}

AProjectileDoodleBob::~AProjectileDoodleBob()
{
    if (m_pPlane) {
        AAnimatableObjectManagerView::ms_pSingleton->DestroyObject(m_pPlane);
        m_pPlane = TNULL;
    }
    if (m_pLure) {
        ADoodleBobPool::ms_pSingleton->ReturnDoodle(m_pLure);
        m_pLure = TNULL;
    }
}

void AProjectileDoodleBob::CreateAnimations()
{
    ANamedAnimationSet *pSet;
    {
        TRef<ANamedAnimationSet> oSet = m_pPlane->m_oAnimations.GetNamedAnimationSet();
        pSet = oSet.Get();
    }
    m_pIdleAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    ANamedAnimationSettings oVec;
    oVec.m_iUnk10 = 1;
    m_pIdleAnimation->Create(&g_strPooledIdle, m_pPlane->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pIdleAnimation);

    m_pLoopAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    oVec.m_iUnk10 = 0;
    m_pLoopAnimation->Create(&g_strLoop, m_pPlane->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pLoopAnimation);

    m_pOpenAnimation = new ANamedAnimation(&g_oGlobalAllocator);
    oVec.m_oVec.y = 0.13f;
    oVec.m_iUnk10 = 0;
    m_pOpenAnimation->Create(&g_strOpen, m_pPlane->GetModelRef()->GetSkeleton(), oVec);
    pSet->AddAnimation(m_pOpenAnimation);
}

void AProjectileDoodleBob::OnLifeTimeEnd()
{
    Finish();
}

void AProjectileDoodleBob::Update(TFLOAT a_fDeltaTime)
{
    if (m_iActive == 0)
        return;

    AWeaponTuning *pInner = AGameplayData::ms_pSingleton->m_pWeapons;
    if (m_oFlightFlags.IsSet(0) == TTRUE) {
        ResetLifeTime();
        if (m_pLure == TNULL) {
            m_fBounceTime -= a_fDeltaTime;
            if (m_fBounceTime <= 0.0f) {
                if (!m_oFlightFlags.IsSet(2)) {
                    SpawnDoodle();
                    m_oFlightFlags.Set(2, TTRUE);
                }
            }
        }
        if (m_pPlane->IsPlayingAnimation(g_strOpen) == 0 &&
            m_pPlane->IsAnimationDone(g_strOpen) == 1) {
            HideModel();
        }
        if (m_pLure) {
            if (m_oFlightFlags.IsSet(4) == TTRUE) {
                m_pLure->m_iFadePhase = 1;
                m_oFlightFlags.Set(4, TFALSE);
            }
            if (m_pLure->m_iPreviousFadePhase == 1) {
                Finish();
                return;
            }
            m_pLure->UpdateModel();
            m_pLure->Update(a_fDeltaTime);
        }
    } else {
        if (m_oFlightFlags.IsSet(6) == TTRUE) {
            ApplyGravity(a_fDeltaTime);
        } else {
            AddGravity(m_vVelocity, pInner->m_fDoodleGravity, a_fDeltaTime);
            TVector4 vDirection = m_vDirection;
            vDirection.RotateY(m_fTurnAngle);
            AddForwardVelocity(m_vVelocity, vDirection, pInner->m_fDoodleImpulse, a_fDeltaTime);
            AddRandomVelocity(m_vVelocity, pInner->m_fDoodleSpread, a_fDeltaTime);
            m_fTrailTime += a_fDeltaTime;
            if (m_fTrailTime > 0.2f) {
                m_fTrailTime = 0.0f;
                if (FindSwitchBelow(m_vSwitchPosition, pInner->m_fDoodleSwitchRadius))
                    m_oFlightFlags.Set(3, TTRUE);
                else
                    m_oFlightFlags.Set(3, TFALSE);
            }
            if (m_oFlightFlags.IsSet(3) == TTRUE && m_vVelocity.y > -AGameplayData::ms_pSingleton->m_pGeneral->m_fDoodleSwitchFall)
                AimVelocityAt(m_vVelocity, m_vSwitchPosition);
        }

        TVector4 vPrev = m_vPosition;
        TVector4 vDirection = m_vVelocity;
        vDirection.Normalise();
        AProjectile::Update(a_fDeltaTime);

        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(m_pPlane->GetModelRef());
            oModel->GetMatrix(oMatrix);
        }
        oMatrix.SetTranslation(m_vPosition);
        if (vDirection.y > 0.0f) {
            TVector4 vFlat(vDirection.x, 0.0f, vDirection.z, 1.0f);
            vFlat.Normalise();
            oMatrix.LookAtDirection(vFlat, TVector4::VEC_NEGY);
        } else {
            oMatrix.LookAtDirection(vDirection, TVector4::VEC_NEGY);
        }
        {
            TRef<AModelInstance> oModel(m_pPlane->GetModelRef());
            oModel->SetMatrix(oMatrix);
        }

        TFLOAT fDistance = TVector4::Distance(vPrev, m_vPosition);
        ACollisionObject *pHit = TNULL;
        ACollisionHitList oHits;
        pHit = ACollisionManager2::ms_pSingleton->CollideRay(vPrev, vDirection, fDistance, &oHits, TNULL, TNULL, 0, 0xC1,
                                                        0x27);
        if (pHit) {
            m_vLandPosition = vPrev + vDirection * fDistance;
            if (pHit->m_iOwnerKind == 0 || pHit->m_pOwner->IsA(&APropSwitchPressure::ms_oClass)) {
                if (m_oFlightFlags.IsSet(6) == TTRUE) {
                    m_oFlightFlags.Set(6, TFALSE);
                    StartUnfold();
                }
                m_vVelocity.Negate3();
                AProjectile::Update(a_fDeltaTime);
                m_vVelocity.Negate3();
                oMatrix.SetTranslation(vPrev);
                TVector4 vRotated = m_vVelocity;
                vRotated.RotateY(g_fPi);
                vRotated.y = 0.0f;
                m_vVelocity.x = 0.0f;
                m_vVelocity.z = 0.0f;
                AddForwardVelocity(m_vVelocity, vRotated, pInner->m_fDoodleBounceImpulse, a_fDeltaTime);
                m_oFlightFlags.Set(6, TTRUE);
                return;
            }
            if (!pHit->m_pOwner->IsA(&ANTCharEntity::ms_oClass))
                Finish();
        }
    }
}

void AProjectileDoodleBob::HideModel()
{
    TRef<AModelInstance> oModel(m_pPlane->GetModelRef());
    oModel->SetVisible(0);
}

void AProjectileDoodleBob::FireFrom(const TVector4 &a_rUnk10, const TVector4 &a_rUnk20)
{
    m_vStartPosition = a_rUnk10;
    m_vDirection = a_rUnk20;
    m_oFlightFlags.Set(1, TFALSE);
    {
        TRef<AModelInstance> oModel(m_pPlane->GetModelRef());
        oModel->SetVisible(1);
    }
    m_pPlane->PlayAnimation(g_strPooledIdle);
    m_iUnk84 = 1;
    m_vPosition = a_rUnk10;
    m_vVelocity = a_rUnk20;
    m_iActive = 1;
    ResetLifeTime();
    m_oFlightFlags.Set(3, FindSwitchBelow(m_vSwitchPosition, AGameplayData::ms_pSingleton->m_pWeapons->m_fDoodleSwitchRadius));
    m_oFlightFlags.Set(4, TFALSE);
    m_oFlightFlags.Set(5, TFALSE);
    m_oFlightFlags.Set(6, TFALSE);
}

void AProjectileDoodleBob::Finish()
{
    m_oFlightFlags.Set(0, TFALSE);
    m_oFlightFlags.Set(2, TFALSE);
    {
        TRef<AModelInstance> oModel(m_pPlane->GetModelRef());
        oModel->SetVisible(0);
    }
    if (m_pLure)
        ADoodleBobPool::ms_pSingleton->ReturnDoodle(m_pLure);
    m_pLure = TNULL;
    AProjectile::Finish();
}

void AProjectileDoodleBob::AddForwardVelocity(TVector4 &a_rVelocity, const TVector4 &a_rcDirection, TFLOAT a_fUnk1, TFLOAT a_fDeltaTime)
{
    TVector4 v(a_rcDirection.x, 0.0f, a_rcDirection.z, 1.0f);
    v.Normalise();
    v.Multiply(a_fUnk1 * a_fDeltaTime);
    a_rVelocity.Add(v);
}

void AProjectileDoodleBob::AddRandomVelocity(TVector4 &a_rVelocity, TFLOAT a_fUnk1, TFLOAT a_fDeltaTime)
{
    TFLOAT fAngle = a_fUnk1;
    fAngle += ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-0.1f, 0.1f);
    TMath::Clip(fAngle, 0.0f, fAngle);
    TFLOAT fX = ARandom::GetSingleton()->m_oRandom.GetFloatMax(fAngle) * a_fDeltaTime;
    TFLOAT fY = ARandom::GetSingleton()->m_oRandom.GetFloatMax(fAngle) * a_fDeltaTime;
    TFLOAT fZ = ARandom::GetSingleton()->m_oRandom.GetFloatMax(fAngle) * a_fDeltaTime;
    TVector4 v(fX, fY, fZ, 1.0f);
    a_rVelocity += v;
}

void AProjectileDoodleBob::AddGravity(TVector4 &a_rVelocity, TFLOAT a_fAcceleration, TFLOAT a_fDeltaTime)
{
    a_rVelocity.y += a_fAcceleration * a_fDeltaTime;
}

void AProjectileDoodleBob::SpawnDoodle()
{
    m_pLure = ADoodleBobPool::ms_pSingleton->TakeDoodle();
    m_pLure->m_pOwner = this;
    m_pLure->SetDoodlePosition(m_vLandPosition);
    m_pLure->Start();
    m_pLure->SetBig(m_oFlightFlags.IsSet(5));
}

void AProjectileDoodleBob::AimVelocityAt(TVector4 &a_rVelocity, const TVector4 &a_rcTarget)
{
    TFLOAT fMagnitude = a_rVelocity.Magnitude();
    const TVector4 &rcPos = m_vPosition;
    TVector4 vDirection = a_rcTarget - rcPos;
    vDirection.Normalise();
    a_rVelocity = vDirection * fMagnitude;
}

// Finds the pressure switch the doodle should land on: the entities around
// the projectile are copied into an array, the switches among them below
// it go into a list, and the one most in line with the flight wins.
// a_fUnk is not read (the radius is read from the tuning again).
TBOOL AProjectileDoodleBob::FindSwitchBelow(TVector4 &a_rOut, TFLOAT a_fUnk)
{
    TUINT32 iCount;
    AEntityHashResult *pResults = AEntityHash::ms_pSingleton->FindInRadius(&m_vPosition, AGameplayData::ms_pSingleton->m_pWeapons->m_fDoodleSwitchRadius,
            &iCount, TNULL, 0, 0x1E, 0);
    TArray<ANTWorldEntity *> oEntities(iCount, iCount);
    oEntities.SetNumElements(iCount);
    for (TUINT32 i = 0; i < iCount; i++)
        oEntities[i] = pResults[i].m_pEntity;
    if (iCount == 0)
        return TFALSE;

    T2DynamicVector<ANTWorldEntity *> oVector(&g_oGlobalAllocator, iCount, iCount);
    for (TUINT32 i = 0; i < iCount; i++) {
        if (oEntities[i]->IsVisible() == 1 &&
            oEntities[i]->GetClass()->IsA(&APropSwitchPressure::ms_oClass) &&
            oEntities[i]->CanBeSeenFrom(&oEntities[i]->m_vTranslation)) {
            const TVector4 &rcPos = m_vPosition;
            if (rcPos.y - oEntities[i]->m_vTranslation.y < -0.3f)
                oVector.PushBack(oEntities[i]);
        }
    }

    ANTWorldEntity *pBest = PickMostInLine(&oVector);
    oVector.Clear();
    if (pBest && pBest->IsA(&APropSwitchPressure::ms_oClass) == TTRUE) {
        a_rOut = pBest->GetTranslation() + TVector4(0.0f, -pBest->GetHalfSize()->y, 0.0f, 1.0f);
        return TTRUE;
    }
    a_rOut = TVector4::VEC_ZERO;
    return TFALSE;
}

// A projectile's direction through an out parameter, like TMatrix44's
// GetBasisVector4 (the name is a guess).
static inline void GetProjectileDirection(const AProjectile &a_rcProjectile, TVector4 &a_rOut)
{
    a_rOut = a_rcProjectile.m_vVelocity;
}

ANTWorldEntity *AProjectileDoodleBob::PickMostInLine(T2DynamicVector<ANTWorldEntity *> *a_pVector)
{
    TFLOAT fBestAngle = 3.402823466e38f;
    ANTWorldEntity *pBest = TNULL;
    TVector4 vTo = TVector4::VEC_ZERO;
    TVector4 vDirection;
    GetProjectileDirection(*this, vDirection);
    vDirection.NormaliseXZ();
    for (T2DynamicVector<ANTWorldEntity *>::Iterator it = a_pVector->Begin(); it != a_pVector->End(); ++it) {
        const TVector4 &rcPos = m_vPosition;
        TVector4 vDiff = it.Value()->m_vTranslation - rcPos;
        vTo = vDiff;
        vTo.NormaliseXZ();
        TFLOAT fAngle = vDirection.GetAngleBetweenVector(vTo);
        if (fAngle < fBestAngle)
            pBest = it.Value();
        fBestAngle = fAngle;
    }
    if (fBestAngle <= AGameplayData::ms_pSingleton->m_pWeapons->m_fDoodleSwitchAngle)
        return pBest;
    return TNULL;
}

void AProjectileDoodleBob::StartUnfold()
{
    m_oFlightFlags.Set(0, TTRUE);
    AWeaponTuning *pInner = AGameplayData::ms_pSingleton->m_pWeapons;
    m_fBounceTime = pInner->m_fDoodleBounceTime;
    m_pPlane->PlayAnimation(g_strOpen);

    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_pPlane->GetModelRef());
        oModel->GetMatrix(oMatrix);
    }
    oMatrix.Identity();
    oMatrix.SetTranslation(m_vLandPosition);

    AFreeCamera *pCamera = ACameraManager::ms_pSingleton->GetCurrentCamera();
    const TVector4 &rcPos = m_vPosition;
    TVector4 vDirection = pCamera->GetMatrix().GetTranslation() - rcPos;
    vDirection.Normalise();
    vDirection.RotateY(g_fHalfPi);
    oMatrix.LookAtDirection(vDirection, TVector4::VEC_NEGY);
    {
        TRef<AModelInstance> oModel(m_pPlane->GetModelRef());
        oModel->SetMatrix(oMatrix);
    }
    m_vVelocity = TVector4::VEC_ZERO;
    ResetLifeTime();
}

void AProjectileDoodleBob::RequestEnd()
{
    m_oFlightFlags.Set(4, TTRUE);
}

void AProjectileDoodleBob::ApplyGravity(TFLOAT a_fDeltaTime)
{
    AWeaponTuning *pInner = AGameplayData::ms_pSingleton->m_pWeapons;
    AddGravity(m_vVelocity, pInner->m_fDoodleGravity, a_fDeltaTime);
}

// An unread -1.0f at the end of the original constants.
static TSTRIPPED TFLOAT AProjectileDoodleBob_StrippedConstant() { return -1.0f; }
