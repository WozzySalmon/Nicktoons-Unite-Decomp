// Unit 0x7F0DFAB0-0x7F0E16B8 (was game/Unk7F0DFAB0.cpp): AGiantClam.
// A trap enemy: it lists the players nearby, grabs the closest one in front
// of it, throws him when he struggles, and changes its animation and
// schedules with the state of the grab.

#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TClass.h"
#include "toshi/T2SList.h"
#include "game/AGiantClam.h"
#include "game/AGiantClamSchedule.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/AAnimatableObject.h"
#include "game/AAISchedule.h"
#include "game/AAIBehaviour.h"
#include "game/AShield.h"
#include "game/ACameraCollisionEdge.h"
#include "game/APlayerEntity.h"
#include "game/AGiantClamBehaviour.h"
#include "game/APlayerInputComponent.h"
#include "game/APropBomb.h"
#include "game/AStaticMotor.h"
#include "game/TUnk80195D14.h"
#include "game/APlayerBehaviour.h"

// Pooled strings built by another unit.
extern TPString8 lbl_80197058 __asm__("lbl_80197058");
extern TPString8 lbl_8019705C __asm__("lbl_8019705C");
extern TPString8 lbl_80197060 __asm__("lbl_80197060");
extern TPString8 lbl_80197064 __asm__("lbl_80197064");
extern TPString8 lbl_80196E4C __asm__("lbl_80196E4C");
extern TPString8 lbl_80196BE0 __asm__("lbl_80196BE0");
extern TINT lbl_80197128 __asm__("lbl_80197128");
extern T2GlobalAllocator lbl_80197624 __asm__("lbl_80197624");

// Other units' functions.

// The unit's constants, in the original's .rodata order.
static const TFLOAT s_fHalf = 0.5f;
static const TFLOAT s_fNeg11_5 = -11.5f;
static const TFLOAT s_fOne2 = 1.0f;
static const TFLOAT s_fNeg15 = -15.0f;
static const TFLOAT s_f0_3 = 0.3f;
static const TFLOAT s_fNegOne = -1.0f;

TClass *AGiantClam::GetClass() const { return &ms_oClass; }
TObject *AGiantClam::CreateTObject() { return new AGiantClam(); }
TObject *AGiantClam::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGiantClam(); }
void AGiantClam::InitialiseClass() {}
void AGiantClam::DeinitialiseClass() {}

AGiantClam::AGiantClam()
    : AEnemy(lbl_80197058), m_vecPlayers(&lbl_80197624, 4, 4),
      m_aUnk418(), m_vUnk420(TVector4::VEC_ZERO), m_pUnk430(TNULL), m_aUnk434()
{
    ANTCharEntity *pChar = &static_cast<ANTCharEntity &>(*this);
    pChar->ANTWorldEntityAnimated::Unk7F08461C(1);
    pChar->Unk7F079494();
    pChar->Unk7F079564();
    pChar->Unk7F082720();
    pChar->Unk7F07A5C4(0);
    pChar->ANTCharEntity::Unk7F082B04(TVector4(1.0f, 0.5f, 1.0f, 1.0f));
    pChar->m_iUnk17C = 1;
    pChar->m_iUnk190 = 1;
}

AGiantClam::~AGiantClam()
{
    m_vecPlayers.Clear();
    m_vecPlayers.Reallocate(0, 4);
}

AStaticMotor *AGiantClam::Unk7F0DFD04()
{
    AGiantClam *pThis = this;
    void *pOwner = &static_cast<ANTCharEntity &>(*this);
    AStaticMotor *pMotor = (AStaticMotor *)AStaticMotor::ms_oClass.CreateObject();
    pMotor->Unk10(pOwner);
    pMotor->m_pUnk0C = pOwner;
    pMotor->InsertAfter(&pThis->m_oComponentList.m_oRoot);
    static_cast<ANTWorldEntity &>(*this).m_oComponents.Unk7F074AB4(pMotor);
    return pMotor;
}

void AGiantClam::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    if (static_cast<ANTWorldEntityAnimated &>(*this).m_oListenerD4.m_iPriority == TNULL || m_pUnk430 == TNULL)
        return;

    if (m_pUnk430 != TNULL) {
        m_pUnk430->m_oComponents.m_pMotor->Unk10(m_pUnk430);
        if (m_pUnk430->Unk7F080388() != 0) {
            ANTWorldEntity *pOther = static_cast<ANTWorldEntity *>(m_pUnk430->m_pUnk2B8);
            if (m_pUnk430->Unk7F0846BC() != 0) {
                if (m_pUnk430->m_iUnk2B4 != 0)
                    pOther->FindComponent<APlayerInputComponent>()->m_iUnk64 = 1;
            } else if (m_pUnk430->Unk7F0846AC() != 0.0f) {
                if (static_cast<APlayerEntity *>(m_pUnk430)->m_iUnk340 != 0) {
                    APropBomb *pBomb = static_cast<APlayerEntity *>(m_pUnk430)->m_pUnk320;
                    static_cast<APlayerEntity *>(m_pUnk430)->Unk7F0A5498(0);
                    pBomb->Unk7F084650(&static_cast<TObject &>(static_cast<AEnemy &>(*this)), 0x52,
                                       &static_cast<ANTWorldEntity &>(*this).m_vUnk70);
                    if (pBomb->GetClass()->IsA(&APropBomb::ms_oClass) != 0)
                        pBomb->Unk7F1274CC();
                }
                pOther->FindComponent<APlayerInputComponent>()->m_iUnk64 = 1;
                TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFDFC(m_pUnk430, 0);
            }
        } else {
            for (T2SList<ANTEntityComponent>::Iterator it =
                     static_cast<ANTWorldEntity *>(m_pUnk430->m_pUnk2B8)->m_oComponentList.m_oRoot.Next();
                 it != T2SList<ANTEntityComponent>::Iterator(
                     &static_cast<ANTWorldEntity *>(m_pUnk430->m_pUnk2B8)->m_oComponentList.m_oRoot);
                 it++) {
                if (it->GetClass()->IsA(&AAISchedule::ms_oClass) == 1) {
                    ((AAISchedule *)(ANTEntityComponent *)it)->SetUnk10(0);
                    break;
                }
            }
        }
    }

    for (TINT i = 0; i < m_vecPlayers.Size(); i++) {
        ANTWorldEntity *pEntity = m_vecPlayers[i];
        if (pEntity->m_oComponents.m_pMotor->Unk7F0BB158() == 0)
            continue;
        TVector4 vDir;
        pEntity->m_oComponents.m_pMotor->Unk17(vDir);
        TFLOAT fDist = s_fNeg11_5 - vDir.x;
        APlayerInputComponent *pInput = pEntity->FindComponent<APlayerInputComponent>();
        TFLOAT fMag = pInput->m_vUnk1C.Magnitude();
        TVector4 v;
        if (fMag > s_fOne2) {
            v.Set(vDir.y, fDist, vDir.z, s_fOne2);
        } else {
            v.Set(-vDir.y, fDist, -vDir.z, s_fOne2);
        }
        pEntity->m_oComponents.m_pMotor->Unk7F0BB154(v, s_fOne2, s_fNeg15);
        TVector4 v2(s_fHalf, 0.1f, s_fHalf, 2.5f);
        pEntity->m_oComponents.m_pMotor->Unk7F0BB164(v2, s_fHalf);
        pEntity->Unk7F084790(0, 20);
    }
    m_vecPlayers.Clear();
    AEnemy::Unk7F082B5C(a_fDeltaTime);
}

void *AGiantClam::Unk7F079730()
{
    AGiantClam *pThis = this;
    void *pOwner = &static_cast<ANTCharEntity &>(*this);
    ANTEntityComponent *p = (ANTEntityComponent *)AGiantClamBehaviour::ms_oClass.CreateObject();
    p->Unk10(pOwner);
    p->m_pUnk0C = pOwner;
    p->InsertAfter(&pThis->m_oComponentList.m_oRoot);
    static_cast<ANTWorldEntity &>(*this).m_oComponents.Unk7F074AB4(p);
    return p;
}

void AGiantClam::Unk7F0797A4()
{
    AGiantClam *pThis = this;
    void *pOwner = &static_cast<ANTCharEntity &>(*this);
    ANTEntityComponent *p = (ANTEntityComponent *)AGiantClamSchedule::ms_oClass.CreateObject();
    p->Unk10(pOwner);
    p->m_pUnk0C = pOwner;
    p->InsertAfter(&pThis->m_oComponentList.m_oRoot);
    static_cast<ANTWorldEntity &>(*this).m_oComponents.Unk7F074AB4(p);
}

void AGiantClam::Unk7F07BE88(TINT a_iUnk, TVector4 &a_rOut)
{
    a_rOut.x = 0.0f;
    a_rOut.y = 0.0f;
    a_rOut.z = -1.0f;
    a_rOut.w = -0.0f;
}

void AGiantClam::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (lbl_80197128 == (TINT)a_pUnk2) {
        ANTEntityComponent *pComp = (ANTEntityComponent *)&a_rObject;
        pComp->Unk10(pComp->m_pUnk0C);
        pComp->GetClass()->IsA(&ANTCharEntity::ms_oClass);
        for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.m_oRoot.Next();
             it != T2SList<ANTEntityComponent>::Iterator(&m_oComponentList.m_oRoot); it++) {
            if (it->GetClass()->IsA(&AGiantClamSchedule::ms_oClass) == 1) {
                ((AAISchedule *)(ANTEntityComponent *)it)->SetUnk10(0x3E);
                break;
            }
        }
        if (pComp->m_fUnk08 > static_cast<ANTWorldEntity &>(*this).m_vUnk70.x)
            m_vecPlayers.PushBack(*(ANTWorldEntity *const *)a_pUnk3);
    }
}

void AGiantClam::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut) {}

void AGiantClam::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    ANTCharEntity *pChar = &static_cast<ANTCharEntity &>(*this);
    Unk7F0E088C(TNULL);
    m_vUnk420 = TVector4::VEC_ZERO;
    if (pChar->Unk7F084614() == 0x3D) {
        AAIBehaviour *pBehaviour = static_cast<AAIBehaviour *>(
            static_cast<ANTWorldEntity &>(*this).m_oComponents.m_pBehaviour);
        Unk7F0E088C(static_cast<ANTCharEntity *>(pBehaviour->Unk7F1B9338()));
        AGiantClamSchedule *pSchedule = static_cast<ANTWorldEntity &>(*this).FindComponent<AGiantClamSchedule>();
        if (pSchedule != TNULL)
            ((AAISchedule *)pSchedule)->SetUnk10(0x3C);
    }
}

void AGiantClam::Unk7F0E088C(ANTCharEntity *a_pTarget)
{
    if (a_pTarget != TNULL) {
        if (m_pUnk430 == TNULL) {
            m_pUnk430 = a_pTarget;
            a_pTarget->m_oComponents.m_pMotor->Unk10(a_pTarget);
            if (a_pTarget->Unk7F080388() != 0) {
                if (a_pTarget->Unk7F0846BC() != 0) {
                    if (a_pTarget->m_iUnk2B4 != 0) {
                        APropBomb *p = static_cast<APlayerEntity *>(a_pTarget)->m_pUnk320;
                        static_cast<APlayerEntity *>(a_pTarget)->Unk7F0A5498(0);
                        p->Unk7F084650(&static_cast<TObject &>(static_cast<AEnemy &>(*this)), 0x52,
                                       &static_cast<ANTWorldEntity &>(*this).m_vUnk70);
                        if (p->GetClass()->IsA(&APropBomb::ms_oClass) != 0)
                            p->Unk7F1274CC();
                    }
                }
                a_pTarget->FindComponent<APlayerInputComponent>()->m_iUnk64 = 1;
                TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFDFC(a_pTarget, 0);
            } else {
                for (T2SList<ANTEntityComponent>::Iterator it =
                     static_cast<ANTWorldEntity &>(*a_pTarget).m_oComponentList.m_oRoot.Next();
                     it != T2SList<ANTEntityComponent>::Iterator(
                         &static_cast<ANTWorldEntity &>(*a_pTarget).m_oComponentList.m_oRoot);
                     it++) {
                    if (it->GetClass()->IsA(&AAISchedule::ms_oClass) == 1) {
                        ((AAISchedule *)(ANTEntityComponent *)it)->SetUnk10(0);
                        break;
                    }
                }
            }
            if (a_pTarget->GetClass()->IsA(&APlayerEntity::ms_oClass) != 0
                && static_cast<APlayerEntity *>(a_pTarget)->Unk7F0A6F0C() != 0) {
                AShield *pWeapon = static_cast<APlayerEntity *>(a_pTarget)->Unk7F0A5660();
                pWeapon->Unk7F1ECBF8();
                static_cast<APlayerEntity *>(a_pTarget)->Unk7F0A5668(0);
                a_pTarget->Unk7F084810(2, s_fNegOne);
            }
            if (a_pTarget->Unk7F0803B8() != TNULL)
                static_cast<APlayerEntity *>(a_pTarget)->Unk7F07F678(0);
            a_pTarget->Unk7F08461C(0);
            m_vUnk420 = a_pTarget->m_vTranslation;
            a_pTarget->Unk7F084118(m_vUnk420);
        }
    } else if (m_pUnk430 != TNULL) {
        TVector4 v = static_cast<ANTWorldEntity &>(*this).m_vUnk70 - m_vUnk420;
        TVector4 v2(v.x, v.y, v.z, v.w);
        v2.NormaliseXZ();
        m_pUnk430->Unk7F084118(m_vUnk420);
        m_pUnk430->m_oComponents.m_pMotor->Unk25(v2);
        ((ANTWorldEntityAnimated *)m_pUnk430)->Unk7F085164(v2);
        m_pUnk430->Unk7F08461C(1);
        m_pUnk430->m_oComponents.m_pMotor->Unk37(0);
        m_pUnk430->m_oComponents.m_pMotor->Unk10(m_pUnk430);
        ANTWorldEntity *pOther = static_cast<ANTWorldEntity *>(m_pUnk430->m_pUnk2B8);
        if (m_pUnk430->Unk7F0846BC() != 0) {
            pOther->FindComponent<APlayerInputComponent>()->m_iUnk64 = 0;
        } else {
            AAISchedule *pSchedule = static_cast<ANTWorldEntity &>(*m_pUnk430).FindComponent<AAISchedule>();
            if (pSchedule != TNULL)
                pSchedule->SetUnk10(1);
        }
        m_pUnk430->Unk7F084650(&static_cast<TObject &>(static_cast<AEnemy &>(*this)), 0x42,
                               &static_cast<ANTWorldEntity &>(*this).m_vUnk70);
        TUnk80195D14::ms_pSingleton->m_Unk2B0.Unk7F1DFDFC(m_pUnk430, 1);
        if (m_pUnk430->Unk7F0803B8() != TNULL)
            static_cast<APlayerEntity *>(m_pUnk430)->Unk7F07F678(1);
        m_pUnk430 = a_pTarget;
    }
}

void AGiantClam::Unk7F07C2F0(TINT a_iUnk)
{
    AEnemy *pEnemy = this;
    AAnimatableObject *pAnim = (AAnimatableObject *)static_cast<ANTWorldEntityAnimated &>(*this).m_oListenerD4.m_pCaller;
    switch (a_iUnk) {
    case 0x3D:
        pEnemy->Unk7F0BCCC0(a_iUnk);
        if (pAnim->Unk7F020E64(lbl_80197060) == 0)
            pAnim->PlayAnimation(lbl_80197060);
        break;
    case 0x3E:
        if (pAnim->Unk7F020E64(lbl_80197064) == 0)
            pAnim->PlayAnimation(lbl_80197064);
        break;
    case 0x3F:
        if (pAnim->Unk7F020E64(lbl_80196E4C) == 0)
            pAnim->PlayAnimation(lbl_80196E4C);
        break;
    default:
        ANTCharEntity::Unk7F07C2F0();
        break;
    }
}

void AGiantClam::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pChar = &static_cast<ANTCharEntity &>(*this);
    if (pChar->Unk7F084614() == 0x3C) {
        Unk7F0BCCC0(0);
        if (((AAnimatableObject *)static_cast<ANTWorldEntityAnimated &>(*this).m_oListenerD4.m_pCaller)->Unk7F020E64(lbl_8019705C) == 0)
            ((AAnimatableObject *)static_cast<ANTWorldEntityAnimated &>(*this).m_oListenerD4.m_pCaller)->PlayAnimation(lbl_8019705C);
    } else {
        pChar->ANTCharEntity::Unk7F07C86C(a_fDeltaTime);
    }
}

void AGiantClam::Unk7F0BCCC0(TINT a_iUnk)
{
    Unk7F0E088C(TNULL);
    m_vUnk420 = TVector4::VEC_ZERO;
    AEnemy::Unk7F0BCCC0(a_iUnk);
    AGiantClamSchedule *pSchedule = static_cast<ANTWorldEntity &>(*this).FindComponent<AGiantClamSchedule>();
    if (pSchedule != TNULL)
        pSchedule->Unk7F1C1548(1);
}

void AGiantClam::Unk7F084790(void *a_pUnk, TINT a_iUnk)
{
    if (a_iUnk != 0) {
        Unk7F0E088C(TNULL);
        m_vUnk420 = TVector4::VEC_ZERO;
    }
}

TClass AGiantClam::ms_oClass("AGiantClam", &AEnemy::ms_oClass, AGiantClam::CreateTObject,
                             AGiantClam::CreateTObjectInPlace, AGiantClam::InitialiseClass,
                             AGiantClam::DeinitialiseClass, 0x10000, sizeof(AGiantClam), 16);

inline TINT AGiantClam::Unk145() { return 0xB; }
inline TINT AGiantClam::Unk7F08470C() { return 0; }

// The vector's virtual destructor; the compiler's delete branch is the
// original's fn_7F0E15F0.
