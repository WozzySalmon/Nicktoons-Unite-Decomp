
// ANTCharEntity: the character entity base class (the player entities, the
// enemies and the other characters derive from it).
#include <new>
#include "game/ANTCharEntity.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk7F19D954.h"
#include "game/TUnk7F068444.h"
#include "game/TUnk801958E8.h"
#include "game/TUnk7F1808E0Base.h"
#include "game/AModelInstance.h"
#include "game/TUnk80195D48.h"
#include "game/APropTramp.h"
#include "game/APropTrampPlatform.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "game/AAnimatableObject.h"
#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AGndMotorComponent.h"
#include "game/AActorComponent.h"
#include "game/AAIPathFinder.h"
#include "game/AAIPath.h"
#include "game/AAIMoveProbe.h"
#include "game/AAINavigator.h"
#include "game/AAISteer.h"
#include "game/APlayerInputComponent.h"

// The shared 0.0f in .sdata2, reached through r13.
extern TFLOAT lbl_80197CDC;

TDEFINE_CLASS_NORUNTIME(ANTCharEntity, ANTWorldEntityAnimated, 0x10000, 1);

TBOOL ANTCharEntity::Unk7F080388() { return m_iUnk284; }
TINT ANTCharEntity::Unk7F084688() { return m_iUnk180 + m_iUnk294 <= 0; }
TINT ANTCharEntity::Unk7F0803B0() { return m_iUnk22C; }
void *ANTCharEntity::Unk7F0803B8() { return m_pUnk224; }
TFLOAT ANTCharEntity::Unk7F0803C0() { return 1.5f; }
TINT ANTCharEntity::Unk7F0803CC() { return m_iUnk164; }
TINT ANTCharEntity::Unk7F0803D4() { return 0; }
TBOOL ANTCharEntity::Unk7F0803DC(TINT a_iState) { m_iUnk174 = a_iState; return 1; }
TINT ANTCharEntity::Unk7F08466C() { return m_fUnk23C != m_fUnk240; }
TINT ANTCharEntity::Unk7F084674() { return m_fUnk240 != 1.0f && !Unk7F08466C(); }
TINT ANTCharEntity::Unk7F08045C() { return 0; }
TBOOL ANTCharEntity::Unk7F080464() { return 0; }
TBOOL ANTCharEntity::Unk7F08046C() { return 0; }
TINT ANTCharEntity::Unk7F080474() { return 0; }
void ANTCharEntity::Unk7F08047C(TFLOAT a_fUnk) { m_fUnk228 = a_fUnk; }
TINT ANTCharEntity::Unk7F080484() { return 0; }
void ANTCharEntity::Unk7F08048C() {}
TFLOAT ANTCharEntity::Unk7F080490(TINT) {}
TFLOAT ANTCharEntity::Unk7F080494() { return -1.0f; }
TBOOL ANTCharEntity::Unk7F0804A0() { return 1; }
TINT ANTCharEntity::Unk7F0804A8() { return m_iUnk2C4; }
void ANTCharEntity::Unk7F0804B0(TINT a_iUnk) { m_iUnk2C4 = a_iUnk; }
TINT ANTCharEntity::Unk7F0804B8() { return 1; }
void ANTCharEntity::Unk7F0804C0() {}
void ANTCharEntity::Unk7F0804C4() { m_fUnk178 = lbl_80197CDC; }
TFLOAT ANTCharEntity::Unk7F0804E0() { return 0.001f; }
TFLOAT ANTCharEntity::Unk7F0804EC() { return 0.001f; }
TFLOAT ANTCharEntity::Unk7F0804F8() { return 0.05f; }
TVector4 ANTCharEntity::Unk7F080504() { return TVector4(1.0f, -1.0f, -1.0f, 1.0f); }
TINT ANTCharEntity::Unk7F0846AC() { return 0; }
void ANTCharEntity::Unk7F080534(AAnimationBreakpoint *, void *) {}
void ANTCharEntity::Unk7F080538(AAnimationBreakpoint *, void *) {}
void ANTCharEntity::Unk7F084798(TINT, TINT, TINT) {}
TBOOL ANTCharEntity::Unk7F084680() { return 1; }
TINT ANTCharEntity::Unk7F080548() { return 0; }
// The word at 0x24 of the object at 0xC of the tuning-data singleton: the
// other units read it as a float (ADannyBehaviour), this one as a word.
void *ANTCharEntity::Unk7F0804D0()
{
    return *reinterpret_cast<void **>(&TUnk8019599C::ms_pSingleton->m_pUnk0C->m_fUnk24);
}

void *ANTCharEntity::Unk7F079730()
{
    AAIBehaviour *pBehaviour = (AAIBehaviour *)AAIBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(this);
    pBehaviour->m_pUnk0C = this;
    pBehaviour->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void ANTCharEntity::Unk7F0797A4()
{
    AAISchedule *pSchedule = (AAISchedule *)AAISchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(this);
    pSchedule->m_pUnk0C = this;
    pSchedule->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pSchedule);
}

void *ANTCharEntity::Unk7F079814()
{
    AGndMotorComponent *pMotor = (AGndMotorComponent *)AGndMotorComponent::ms_oClass.CreateObject();
    pMotor->Unk10(this);
    pMotor->m_pUnk0C = this;
    pMotor->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pMotor);
    return pMotor;
}

void *ANTCharEntity::Unk7F079888()
{
    AActorComponent *pActor = (AActorComponent *)AActorComponent::ms_oClass.CreateObject();
    pActor->Unk10(this);
    pActor->m_pUnk0C = this;
    pActor->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pActor);
    pActor->SetUnk10(0);
    return pActor;
}

void ANTCharEntity::Unk7F079494()
{
    Unk7F079814();
    Unk7F079888();
}

void ANTCharEntity::Unk7F0794EC()
{
    APlayerInputComponent *pInput = (APlayerInputComponent *)APlayerInputComponent::ms_oClass.CreateObject();
    static_cast<ANTEntityComponent *>(pInput)->Unk10(this);
    pInput->m_pUnk0C = this;
    pInput->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pInput);
    pInput->m_pUnk18 = m_oComponents.m_pMotor;
}

void ANTCharEntity::Unk7F079564()
{
    m_pUnk170 = Unk7F079730();
    AAIPathFinder *pPathFinder = (AAIPathFinder *)AAIPathFinder::ms_oClass.CreateObject();
    pPathFinder->Unk10(this);
    pPathFinder->m_pUnk0C = this;
    pPathFinder->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pPathFinder);
    AAIPath *pPath = (AAIPath *)AAIPath::ms_oClass.CreateObject();
    pPath->Unk10(this);
    pPath->m_pUnk0C = this;
    pPath->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pPath);
    AAIMoveProbe *pProbe = (AAIMoveProbe *)AAIMoveProbe::ms_oClass.CreateObject();
    pProbe->Unk10(this);
    pProbe->m_pUnk0C = this;
    pProbe->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pProbe);
    AAINavigator *pNavigator = (AAINavigator *)AAINavigator::ms_oClass.CreateObject();
    pNavigator->Unk10(this);
    pNavigator->m_pUnk0C = this;
    pNavigator->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pNavigator);
    AAISteer *pSteer = (AAISteer *)AAISteer::ms_oClass.CreateObject();
    pSteer->Unk10(this);
    pSteer->m_pUnk0C = this;
    pSteer->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pSteer);
    Unk7F0797A4();
}

void ANTCharEntity::Unk7F079918(TINT a_iForce)
{
    if (a_iForce != 0 || m_oComponents.m_pMotor->Unk15() != 0)
        Unk7F084810(2, -1.0f);
}

void ANTCharEntity::Unk7F079990()
{
    TINT iState = Unk7F084624();
    if (iState > 6) {
        if (iState <= 0x17) {
            if (iState >= 0x16 || iState == 0x14)
                Unk7F079A08();
        }
    }
}

void ANTCharEntity::Unk7F079A08()
{
    TVector4 oVelocity;
    switch (Unk7F084624()) {
    case 0x14:
    case 0x16:
        m_oComponents.m_pMotor->Unk17(oVelocity);
        if (m_oComponents.m_pMotor->Unk14(0.2f, TNULL) != 0 || m_oComponents.m_pMotor->Unk15() != 0) {
            if (!(oVelocity.y < 0.0f)) {
                m_pAnimD0->Unk7F0210AC();
                Unk7F084810(0x17, -1.0f);
            }
        }
        break;
    case 0x17:
        break;
    }
}

void ANTCharEntity::Unk7F083C50()
{
    ANTWorldEntity::Unk7F083C50();
}

TBOOL ANTCharEntity::Unk7F07B170()
{
    TINT iState = Unk7F084624();
    switch (iState) {
    case 0:
    case 1:
    case 2:
    case 15:
    case 16:
        return 0;
    }
    return 1;
}

TBOOL ANTCharEntity::Unk7F07B314(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return static_cast<ANTCharEntity *>(a_pCaller)->Unk7F07B334(static_cast<AAnimationBreakpoint *>(a_pOwner),
                                                                static_cast<TUnk7F19D954Data *>(a_pData));
}

TBOOL ANTCharEntity::Unk7F07B334(AAnimationBreakpoint *a_pBreakpoint, TUnk7F19D954Data *a_pList)
{
    for (TINT i = 0, iCount = a_pList->GetCount(); i < iCount; i++) {
        TUnk7F19D954Entry *pEntry = &a_pList->m_aEntries[i];
        switch (pEntry->m_iType) {
        case 0:
            Unk7F080538(a_pBreakpoint, pEntry);
            break;
        case 1:
            Unk7F07BB8C(a_pBreakpoint, pEntry);
            break;
        case 2:
            Unk7F080534(a_pBreakpoint, pEntry->m_pBreakpoint);
            break;
        }
    }
    return 1;
}

void ANTCharEntity::Unk7F07F624()
{
    m_oListener210.Disconnect();
    m_oListener210.Connect(&m_pAnimD0->m_oEmitter44, this, Unk7F07B314, 0);
}

void ANTCharEntity::Unk7F07CB10(TFLOAT a_fScale)
{
    TFLOAT fCurrent = m_fUnk240;
    if (a_fScale != fCurrent) {
        TBOOL bGrow = a_fScale > fCurrent;
        m_fUnk238 = fCurrent;
        m_fUnk260 = 0.0f;
        m_fUnk23C = a_fScale;
        if (bGrow) {
            {
                TVector4 vScaled = m_vUnk250 * m_fUnk23C;
                m_pUnk20->m_vUnk20 = vScaled;
            }
            {
                TVector4 vScaled = m_vUnk250 * m_fUnk23C;
                ANTWorldEntity::Unk7F082B04(vScaled);
            }
            Unk7F0827A0();
        }
    }
}

void ANTCharEntity::Unk7F07A364(TFLOAT a_fDeltaTime)
{
    if (m_fUnk240 != m_fUnk23C) {
        m_fUnk260 += a_fDeltaTime;
        if (!(m_fUnk260 < 1.0f))
            m_fUnk240 = m_fUnk23C;
        else
            m_fUnk240 = m_fUnk240 - (m_fUnk238 - m_fUnk23C) * a_fDeltaTime;
        if (!(m_fUnk23C >= m_fUnk238)) {
            {
                TVector4 vScaled = m_vUnk250 * m_fUnk240;
                m_pUnk20->m_vUnk20 = vScaled;
            }
            {
                TVector4 vScaled = m_vUnk250 * m_fUnk240;
                ANTWorldEntity::Unk7F082B04(vScaled);
            }
            Unk7F0827A0();
        }
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->m_vUnk20.Set(m_fUnk240, m_fUnk240, m_fUnk240, 1.0f);
    }
    if (Unk7F084674() != 0) {
        if (!(m_fUnk230 >= 0.0f)) {
            if (Unk7F07CC04() != 0) {
                Unk7F07CB10(1.0f);
                return;
            }
        }
        m_fUnk230 = m_fUnk230 - a_fDeltaTime;
    }
}

TINT ANTCharEntity::Unk7F07CC04()
{
    TVector4 vStart = m_vTranslation;
    TUnk8004FF50 oFilter;
    vStart.y -= m_vUnk250.y;
    return TUnk801958E8::ms_pSingleton->Unk7F062DA0(vStart, &m_vUnk250, m_pUnk20, &oFilter, 0, -0xB1, 0x27) == TNULL;
}

void ANTCharEntity::Unk7F084794()
{
    if (Unk7F084624() == 6)
        Unk7F079918(1);
}

void ANTCharEntity::Unk7F07DA44(TINT a_iUnk)
{
    m_iUnk294 += a_iUnk;
    m_fUnk178 = 0.75f;
}

TVector4 ANTCharEntity::Unk7F084834(const TVector4 &a_rcVec, AMotorComponent *a_pMotor)
{
    TVector4 vResult;
    if (!(a_rcVec.y <= 0.0f)) {
        ANTWorldEntity *pOwner = static_cast<ANTWorldEntity *>(a_pMotor->m_pUnk0C);
        vResult = pOwner->m_vTranslation - m_vTranslation;
        vResult.NormaliseXZ();
    } else {
        vResult = TVector4::VEC_ZERO;
    }
    return vResult;
}

TBOOL ANTCharEntity::Unk7F07DB44(TINT a_iUnk)
{
    m_fUnk2AC = a_iUnk == 1 ? m_fUnk2A8 : 0.0f;
    if (m_iUnk22C == 1 && a_iUnk == 0) {
        m_iUnk22C = a_iUnk;
        return 1;
    }
    m_iUnk22C = a_iUnk;
    return 0;
}

TBOOL ANTCharEntity::Unk7F07DB8C()
{
    if (m_pUnk2B8 != TNULL)
        return reinterpret_cast<ANTCharEntity *>(m_pUnk2B8)->Unk7F07DB8C();
    return 0;
}

TINT ANTCharEntity::Unk7F07EB70(TINT) { return -1; }

TBOOL ANTCharEntity::Unk7F07EB78(const TVector4 &a_rcStart, const TVector4 &a_rcGoal)
{
    TFLOAT fDx = a_rcGoal.x - a_rcStart.x;
    TFLOAT fDz = a_rcGoal.z - a_rcStart.z;
    TFLOAT fDistSq = fDx * fDx + fDz * fDz;
    if (fDistSq > 6.25f || !(fDistSq >= 0.09f))
        return 0;
    return TMath::Abs(a_rcStart.y - a_rcGoal.y) <= 1.7f;
}

TBOOL ANTCharEntity::Unk7F07EBF0(TObject *a_pOther)
{
    if (a_pOther->GetClass()->IsA(&APropTramp::ms_oClass) != 0 || a_pOther->GetClass()->IsA(&APropTrampPlatform::ms_oClass) != 0)
        return 0;
    return 1;
}

void ANTCharEntity::Unk7F07F5BC(TINT a_iUnk)
{
    if (m_pUnk224 != (void *)a_iUnk) {
        if (Unk7F084614() != 0)
            TUnk80195D48::ms_pSingleton->Unk7F1D9818(this);
    }
    m_pUnk224 = (void *)a_iUnk;
}

TFLOAT ANTCharEntity::Unk7F07FA60()
{
    return Unk7F084640()->y * 3.0f;
}

void ANTCharEntity::Unk7F07DBD4(TINT a_iState, TINT a_iSet, const TVector4 *a_pTarget)
{
    if (a_iState >= 7 && a_iState <= 9) {
        if (Unk7F08046C() == 0)
            a_iState -= 3;
    }
    if (a_iState >= 4 && a_iState <= 6) {
        if (Unk7F080464() == 0)
            a_iState = 1;
    }
    if (a_iSet != 0) {
        m_iUnk280 = a_iState;
        if (a_pTarget != TNULL)
            m_vUnk270 = *a_pTarget - m_vTranslation;
    }
}

void ANTCharEntity::Unk7F07E24C()
{
    if (Unk7F080388() == 1) {
        Unk7F084810(3, -1.0f);
        return;
    }
    FindComponent<AAISchedule>()->Unk7F1C1548(4);
}

void ANTCharEntity::Unk7F07E374()
{
    if (Unk7F080388() == 1) {
        Unk7F084810(0x81, -1.0f);
        return;
    }
    FindComponent<AAISchedule>()->Unk7F1C1548(5);
}

void ANTCharEntity::Unk7F07E49C()
{
    if (Unk7F080388() == 1) {
        Unk7F084810(0xB, -1.0f);
        return;
    }
    FindComponent<AAISchedule>()->Unk7F1C1548(6);
}

void ANTCharEntity::Unk7F07E5C4(TINT a_iState, const TVector4 &a_rcTarget)
{
    m_iUnk280 = a_iState;
    m_vUnk270 = a_rcTarget;
    if (Unk7F080388() == 1) {
        switch (a_iState) {
        case 4:
        case 7:
            Unk7F084810(0xC, -1.0f);
            break;
        case 5:
        case 6:
        case 8:
        case 9:
            Unk7F084810(0xD, -1.0f);
            break;
        }
    } else {
        switch (a_iState) {
        case 4:
        case 7:
            FindComponent<AAISchedule>()->Unk7F1C1548(9);
            break;
        case 5:
        case 8:
            FindComponent<AAISchedule>()->Unk7F1C1548(0xA);
            break;
        case 6:
        case 9:
            FindComponent<AAISchedule>()->Unk7F1C1548(0xB);
            break;
        }
    }
}

TFLOAT ANTCharEntity::Unk7F07E8F8()
{
    TVector4 vCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().GetTranslation();
    TVector4 vDelta = m_vTranslation - vCamera;
    return vDelta.Magnitude();
}

TVector4 ANTCharEntity::Unk7F07E9D4()
{
    const TVector4 &rCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().GetTranslation();
    return m_vTranslation - rCamera;
}

TBOOL ANTCharEntity::Unk7F07EA70()
{
    if (Unk7F084624() == 3 || Unk7F084624() == 0x81 || Unk7F084624() == 0xB || Unk7F084624() == 0xC
        || Unk7F084624() == 0xD)
        return 1;
    return m_oComponents.m_pMotor->Unk31() > 0.0f;
}
