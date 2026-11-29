// Unit 0x7F13F35C-0x7F1401C0 (will be game/APropDoor.cpp): APropDoor
// (include/game/APropDoor.h).

#include <new>
// These unused inline functions write the strings the original has after
// "bad_alloc" (the same ones AActorBoxGhost's unit has).
#include "toshi/TTextureFactory.h"
#include "game/APropDoor.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F02496C.h"
#include "game/TUnk7F2A7624.h"
#include "game/ACameraCollisionEdge.h"
#include "toshi/TStringManager.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TRef.h"

// The pooled animation names, filled in by TPString8Initialiser.
extern TPString8 lbl_80196E50;
extern TPString8 lbl_80196E74;
extern T2GlobalAllocator lbl_80197624;


TDEFINE_CLASS_NORUNTIME(APropDoor, AWorldPropAnimated, 0x10000, 1);

APropDoor::APropDoor()
{
    m_iUnk170 = 3;
    m_iUnk178 = 1;
    m_fUnk180 = 0.0f;
    m_pUnk194 = TNULL;
    m_ucUnkB8 |= 0x80;
    m_iUnk184 = 0;
    m_iUnk174 = 1;
    m_bUnk188 = TFALSE;
    m_pUnk18C = TNULL;
    m_pUnk190 = TNULL;
}

APropDoor::~APropDoor()
{
    if (m_pAnimD0) {
        if (m_pUnk18C) {
            TRef<ANamedAnimationSet> oSet;
            oSet = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
            oSet->Unk7F023B6C(m_pUnk18C);
        }
        if (m_pUnk18C)
            delete m_pUnk18C;
        if (m_pUnk190) {
            TRef<ANamedAnimationSet> oSet;
            oSet = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
            oSet->Unk7F023B6C(m_pUnk190);
        }
        if (m_pUnk190)
            delete m_pUnk190;
    }
}

void APropDoor::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    AWorldPropAnimated::Unk7F083FF4(a_rcTransform);

    TVector4 oPosition;
    {
        TVector4 oOffset;
        oOffset.Multiply(TVector4::VEC_NEGY, Unk7F084640()->y);
        oPosition = m_vTranslation + oOffset;
    }
    m_pUnk20->m_vUnk10 = oPosition;
}

void APropDoor::Unk7F084118(const TVector4 &a_rcPosition)
{
    AWorldPropAnimated::Unk7F084118(a_rcPosition);

    TVector4 oPosition;
    {
        TVector4 oOffset;
        oOffset.Multiply(TVector4::VEC_NEGY, Unk7F084640()->y);
        oPosition = m_vTranslation + oOffset;
    }
    m_pUnk20->m_vUnk10 = oPosition;
}

void APropDoor::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    {
        TRef<AModelInstance> oRef;
        oRef = m_pAnimD0->GetModelInstance();
        AModelInstance *pModel = oRef.Get();
        TMatrix44 oMatrix = Unk7F083F24();
        pModel->Unk7F05BBDC(oMatrix);
    }

    if (m_iUnk170 == 0) {
        if (m_pAnimD0->Unk7F020ECC(lbl_80196E74) == 1) {
            m_iUnk170 = 1;
            m_pUnk194 = TNULL;
        }
    }
    if (m_iUnk170 == 2 && m_pAnimD0->Unk7F020ECC(lbl_80196E50) == 1) {
        m_iUnk170 = 3;
        m_pUnk194 = TNULL;
    }
    if (m_iUnk184 != 0) {
        m_fUnk180 -= a_fDeltaTime;
        if (!(m_fUnk180 > 0.0f)) {
            m_iUnk184 = 0;
            m_pUnk194->Unk7F0246C8(1.0f);
        }
    }
}

void APropDoor::Unk7F13F93C()
{
    if (m_bUnk188 == 0) {
        if (m_iUnk170 == 1) {
            m_iUnk170 = 2;
            m_pUnk194 = (TUnk7F02496C *)m_pAnimD0->PlayAnimation(lbl_80196E50);
        } else if (m_iUnk170 == 0) {
            m_iUnk170 = 2;
            Unk7F13FA54(lbl_80196E50);
        }
    }
}

void APropDoor::Unk7F13F9B4()
{
    if (m_iUnk170 == 3) {
        m_iUnk170 = 0;
        m_pUnk194 = (TUnk7F02496C *)m_pAnimD0->PlayAnimation(lbl_80196E74);
    } else if (m_iUnk170 == 2) {
        m_iUnk170 = 0;
        Unk7F13FA54(lbl_80196E74);
    }
}

void APropDoor::Unk7F13FA20()
{
    Unk7F13F9B4();
    Unk7F13FB1C();
}

void APropDoor::Unk7F13FA54(const TPString8 &a_rName)
{
    AAnimatableObject *pObject = m_pAnimD0;
    TUnk7F02496C *pAnimation = pObject->m_oUnk18.Unk7F024BC8();
    TFLOAT fSpeed;
    if (pAnimation == TNULL) {
        fSpeed = 0.0f;
    } else {
        TFLOAT fDuration = pAnimation->Unk7F024674();
        TFLOAT fTime = pAnimation->Unk7F02470C();
        fSpeed = fDuration - fTime;
        TFLOAT fDuration2 = pAnimation->Unk7F024674();
        TFLOAT fAnimLength = pObject->Unk7F020F98(a_rName);
        fSpeed = (fSpeed / fDuration2) * fAnimLength;
    }

    pObject->Unk7F0210AC();
    m_pUnk194 = (TUnk7F02496C *)m_pAnimD0->PlayAnimation(a_rName);
    m_pUnk194->Unk7F024680(fSpeed);
    m_pUnk194->Unk7F024750(1.0f);
}

void APropDoor::Unk7F13FB1C()
{
    TUnk7F02496C *pAnimation = m_pAnimD0->m_oUnk18.Unk7F024BC8();
    TFLOAT fTime;
    if (pAnimation == TNULL)
        fTime = 0.0f;
    else
        fTime = pAnimation->Unk7F024674();
    m_pUnk194->Unk7F024680(fTime);
    m_pUnk194->Unk7F024750(1.0f);
}

void APropDoor::Unk7F082B04(const TVector4 &a_rcColour)
{
    if (m_pUnk20)
        m_pUnk20->m_vUnk20 = a_rcColour;
    AWorldPropAnimated::Unk7F082B04(a_rcColour);
    m_fUnk80 = a_rcColour.Magnitude();
}

void APropDoor::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);

    TINT iGarageDoor;
    TVector4 oDimensions;
    {
        TRef<AModelInstance> oRef;
        oRef = m_pAnimD0->GetModelInstance();
        iGarageDoor = TStringManager::String8CompareNoCase(*oRef->Unk7F05BBD0(), "dp_l2_garagedoor");
    }

    if (iGarageDoor == 0) {
        oDimensions = TVector4(3.0f, 2.0f, 3.0f, 0.5f);
    } else {
        a_pProperties->Unk7F069EB8(oDimensions, "AABBDimensions");
    }
    Unk7F082B04(oDimensions);
    a_pProperties->Unk7F069CC4(m_bUnk188, "StayOpen");
    Unk7F13FE44();

    TUnk7F2A7624 *pTransform;
    {
        TRef<AModelInstance> oRef(m_pAnimD0->GetModelInstance());
        pTransform = oRef->m_pUnk04->m_pUnk04->m_pUnk00;
    }
    pTransform->m_Matrix.m_f24 += pTransform->m_Matrix.m_f24;
    pTransform->m_fUnk0C += pTransform->m_fUnk0C;
}

void APropDoor::Unk7F13FE44()
{
    ANamedAnimationSet *pSet = m_pAnimD0->m_oUnk18.m_pNamedAnimationSet;
    {
        TRef<ANamedAnimationSet> oRef;
        oRef = pSet;
    }

    m_pUnk18C = new TUnk7F022F6C(&lbl_80197624);
    m_pUnk190 = new TUnk7F022F6C(&lbl_80197624);

    TUnk7F023748 oVec;
    oVec.Initialise();

    TBOOL bAdded;
    {
        TRef<AModelInstance> oRef;
        oRef = m_pAnimD0->GetModelInstance();
        bAdded = m_pUnk18C->Unk7F02322C(&lbl_80196E74, oRef->Unk7F05BBAC(), oVec);
    }
    if (bAdded == 1)
        pSet->Unk7F023B34(m_pUnk18C);
    {
        TRef<AModelInstance> oRef;
        oRef = m_pAnimD0->GetModelInstance();
        bAdded = m_pUnk190->Unk7F02322C(&lbl_80196E50, oRef->Unk7F05BBAC(), oVec);
    }
    if (bAdded == 1)
        pSet->Unk7F023B34(m_pUnk190);
}
