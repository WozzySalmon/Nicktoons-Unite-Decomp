
// ANTCharEntity: the character entity base class (the player entities, the
// enemies and the other characters derive from it).
#include <new>
#include "game/ANTCharEntity.h"
#include "game/TUnk8019599C.h"
#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"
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
void ANTCharEntity::Unk7F080538() {}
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
