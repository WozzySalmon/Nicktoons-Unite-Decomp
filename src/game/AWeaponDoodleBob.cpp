// Unit 0x7F18ED84-0x7F18F4EC (was game/AWeaponDoodleBob.cpp): AWeaponDoodleBob
// (include/game/AWeaponDoodleBob.h), DoodleBob's paper-plane weapon.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TRef.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AProjectileManager.h"
#include "game/AGameplayData.h"
#include "game/ADoodleBobPool.h"
#include "game/AWeaponDoodleBob.h"
#include "game/ARandom.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntityAnimated.h"


TClass *AWeaponDoodleBob::GetClass() const { return &ms_oClass; }
TObject *AWeaponDoodleBob::CreateTObject() { return new AWeaponDoodleBob(); }
TObject *AWeaponDoodleBob::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AWeaponDoodleBob(); }
void AWeaponDoodleBob::InitialiseClass() {}
void AWeaponDoodleBob::DeinitialiseClass() {}
TClass AWeaponDoodleBob::ms_oClass("AWeaponDoodleBob", &TObject::ms_oClass, AWeaponDoodleBob::CreateTObject,
                                   AWeaponDoodleBob::CreateTObjectInPlace, AWeaponDoodleBob::InitialiseClass,
                                   AWeaponDoodleBob::DeinitialiseClass, 0x10000, sizeof(AWeaponDoodleBob), 4);

AWeaponDoodleBob::AWeaponDoodleBob()
    : m_fChargeTime(0.0f), m_iHandBone(-1), m_pPlane(TNULL), m_iThrowState(0)
{
    AModelManager *pManager = AModelManager::ms_pSingleton;
    {
        TString8 oName("bob_paperplane", TNULL);
        m_pWeaponModel = pManager->CreateInstance(oName);
    }
    m_pWeaponModel->SetVisible(0);
    m_pWeaponModel->DisableMultiTexture();
    new ADoodleBobPool();
}

AWeaponDoodleBob::~AWeaponDoodleBob()
{
    AModelInstance *pModel = m_pWeaponModel;
    m_pWeaponModel = TNULL;
    AModelManager::ms_pSingleton->DestroyInstance(pModel);
    if (ADoodleBobPool::ms_pSingleton)
        delete ADoodleBobPool::ms_pSingleton;
}

void AWeaponDoodleBob::SetOwner(void *a_pEntity)
{
    m_pEntity = a_pEntity;
    m_iHandBone = ((ANTWorldEntityAnimated *)a_pEntity)->m_pAnimatable->GetModelRef()->GetBone(TString8("ch_r_locator", TNULL));
}

void AWeaponDoodleBob::Update(TFLOAT a_fDeltaTime)
{
    if (m_iThrowState == 1) {
        m_fChargeTime += a_fDeltaTime;
        if (m_fChargeTime < 1.0f)
            return;
        m_iThrowState = 2;
    }
}

void AWeaponDoodleBob::Fire(const TVector4 &a_rDirection, TBOOL a_bCharged)
{
    if (m_pEntity) {
        TMatrix44 vPosition;
        ((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimatable->GetModelRef()->GetBoneMatrix(m_iHandBone, vPosition);
        TVector4 vStart = vPosition.GetTranslation();
        TVector4 vVelocity = TVector4::VEC_ZERO;
        vVelocity.Set(a_rDirection.AsVector3());
        vVelocity.y = -AGameplayData::ms_pSingleton->m_pWeapons->m_fDoodleThrowDrop;
        vVelocity.Normalise();
        TFLOAT fLow = AGameplayData::ms_pSingleton->m_pWeapons->m_fDoodleThrowMin;
        TFLOAT fHigh = AGameplayData::ms_pSingleton->m_pWeapons->m_fDoodleThrowMax;
        vVelocity.Multiply(ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(fLow, fHigh));
        if (m_pPlane)
            m_pPlane->RequestEnd();
        // The pool hands out the plane as its element type.
        m_pPlane = (AProjectileDoodleBob *)AProjectileManager::ms_pSingleton->Fire(0x12, vStart, vVelocity);
        if (m_pPlane) {
            if (a_bCharged == 1)
                m_pPlane->m_oFlightFlags.Set(5, TTRUE);
            m_pPlane->SetThrower(m_pEntity);
        }
        GetShotCost(a_bCharged, 1);
    }
}

void AWeaponDoodleBob::StartCharge()
{
    m_iThrowState = 1;
    m_fChargeTime = 0.0f;
}

void AWeaponDoodleBob::StopCharge()
{
    m_iThrowState = 0;
}
