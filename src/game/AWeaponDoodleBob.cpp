// Unit 0x7F18ED84-0x7F18F4EC (was game/Unk7F18ED84.cpp): AWeaponDoodleBob
// (include/game/AWeaponDoodleBob.h), DoodleBob's paper-plane weapon.

#include <new>
#include "toshi/TRef.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk7F12AB84.h"
#include "game/AWeaponDoodleBob.h"
#include "game/ARandom.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntityAnimated.h"


AWeaponDoodleBob::AWeaponDoodleBob()
    : m_fUnk10(0.0f), m_iUnk18(-1), m_pUnk1C(TNULL), m_iUnk14(0)
{
    TUnk7F05EF50 *pManager = lbl_801958A0;
    {
        TString8 oName("bob_paperplane", TNULL);
        m_pUnk04 = pManager->Unk7F05F25C(oName);
    }
    m_pUnk04->Unk7F05C010(0);
    m_pUnk04->Unk7F05D0AC();
    new TUnk7F12AB84();
}

AWeaponDoodleBob::~AWeaponDoodleBob()
{
    AModelInstance *pModel = m_pUnk04;
    m_pUnk04 = TNULL;
    lbl_801958A0->Unk7F05F410(pModel);
    if (TUnk7F12AB84::ms_pSingleton)
        delete TUnk7F12AB84::ms_pSingleton;
}

void AWeaponDoodleBob::Unk7F18BA14(void *a_pEntity)
{
    m_pEntity = a_pEntity;
    TRef<AModelInstance> oString(((ANTWorldEntityAnimated *)a_pEntity)->m_pAnimD0->GetModelInstance());
    TString8 oName("ch_r_locator", TNULL);
    m_iUnk18 = oString->Unk7F05C1C0(oName);
}

void AWeaponDoodleBob::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk14 == 1) {
        m_fUnk10 += a_fDeltaTime;
        if (m_fUnk10 < 1.0f)
            return;
        m_iUnk14 = 2;
    }
}

void AWeaponDoodleBob::Unk7F18BA10(const TVector4 &a_rDirection, TBOOL a_bUnk)
{
    if (m_pEntity) {
        TRef<AModelInstance> oString(((ANTWorldEntityAnimated *)m_pEntity)->m_pAnimD0->GetModelInstance());
        TMatrix44 vPosition;
        oString->Unk7F05C25C(m_iUnk18, vPosition);
        TVector4 vVelocity;
        vVelocity.Set(a_rDirection.x, a_rDirection.y, a_rDirection.z, 1.0f);
        TVector4 vStart(vPosition.m_f11, vPosition.m_f12, vPosition.m_f13, vPosition.m_f14);
        vVelocity.y = -TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk1C;
        vVelocity.Normalise();
        TFLOAT fHigh = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk24;
        TFLOAT fLow = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk20;
        TFLOAT fRandom = ARandom::GetSingleton()->m_oRandom.GetFloat();
        vVelocity.Multiply((fHigh - fLow) * fRandom + fLow);
        if (m_pUnk1C)
            m_pUnk1C->Unk7F17D9FC();
        // The pool hands out the plane as its placeholder element type.
        m_pUnk1C = (AProjectileDoodleBob *)TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0x12, vStart, vVelocity);
        if (m_pUnk1C) {
            if (a_bUnk == 1)
                m_pUnk1C->SetFlagBit(0, 0x20);
            m_pUnk1C->Unk11(m_pEntity);
        }
        Unk7F18B524(a_bUnk, 1);
    }
}

void AWeaponDoodleBob::Unk7F18BA1C()
{
    m_iUnk14 = 0;
}

void AWeaponDoodleBob::Unk7F18F3D0()
{
    m_iUnk14 = 1;
    m_fUnk10 = 0.0f;
}

TClass *AWeaponDoodleBob::GetClass() const { return &ms_oClass; }
TObject *AWeaponDoodleBob::CreateTObject() { return new AWeaponDoodleBob(); }
TObject *AWeaponDoodleBob::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AWeaponDoodleBob(); }
void AWeaponDoodleBob::InitialiseClass() {}
void AWeaponDoodleBob::DeinitialiseClass() {}
TClass AWeaponDoodleBob::ms_oClass("AWeaponDoodleBob", &TObject::ms_oClass, AWeaponDoodleBob::CreateTObject,
                                   AWeaponDoodleBob::CreateTObjectInPlace, AWeaponDoodleBob::InitialiseClass,
                                   AWeaponDoodleBob::DeinitialiseClass, 0x10000, sizeof(AWeaponDoodleBob), 4);
