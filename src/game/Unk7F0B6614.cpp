// Unit 0x7F0B6614-0x7F0BB024: AGndMotorComponent
// (include/game/AGndMotorComponent.h), the ground motor of the characters.
// The functions not written yet are still the original's code.
#include <new>
#include "game/AGndMotorComponent.h"
#include "game/ANTCharEntity.h"
#include "game/AAIBehaviour.h"
#include "game/AAIMoveProbe.h"
#include "game/TUnk7F068444.h"
#include "toshi/TMath.h"
#include "game/TUnk8019599C.h"

TDEFINE_CLASS(AGndMotorComponent, AMotorComponent, 0x10000, 16);

AGndMotorComponent::AGndMotorComponent()
    : m_vUnk20(TVector4::VEC_POSX), m_vVelocity(TVector4::VEC_POSX), m_vUnk40(TVector4::VEC_POSX),
      m_vUnk50(TVector4::VEC_POSX), m_fUnk60(0.75f), m_fUnk64(0.0f), m_fUnk70(20.0f), m_fUnk78(1.0f),
      m_pMoveProbe(TNULL), m_iUnk80(0), m_fUnk84(-1.0f), m_pUnk8C(TNULL), m_vUnkA0(TVector4::VEC_ZERO),
      m_fUnkB0(0.0f), m_iUnk100(0), m_fUnk104(1.0f), m_iUnk108(-1), m_iUnk10C(-1), m_fUnk110(0.0f),
      m_vUnk120(TVector4::VEC_ZERO), m_bUnk130(TTRUE), m_bUnk134(TTRUE), m_bUnk138(TTRUE), m_bUnk13C(TTRUE),
      m_bUnk140(TTRUE), m_iUnk144(0), m_fUnk148(0.0f), m_vUnk150(TVector4::VEC_ZERO), m_fUnk160(0.0f),
      m_iUnk164(0), m_iUnk168(0), m_iUnk180(0)
{
    TUnk8019599CInner *pData = TUnk8019599C::ms_pSingleton->m_pUnk30;
    m_fUnk68 = pData->m_fUnk00;
    m_fUnk74 = pData->m_fUnk04;
    m_fUnk6C = pData->m_fUnk08;
}

AGndMotorComponent::~AGndMotorComponent()
{
}

void AGndMotorComponent::Unk6()
{
}

void AGndMotorComponent::Unk7(TBOOL a_bVisible)
{
    if (a_bVisible)
        m_fUnk08 = 0.0f;
    else
        m_fUnk08 = 1.0f / 30.0f;
}

void AGndMotorComponent::Unk7F0B8EA0()
{
    if (GetOwner()->m_oComponents.GetUnk14()->m_iUnk10)
        Unk7F0B856C();
    else
        Unk7F0B7290();
}

void AGndMotorComponent::Unk9(TFLOAT a_fDeltaTime)
{
    m_fUnk64 = TMath::Min(m_fUnk64, m_fUnk60);
    if (GetOwner()->m_pUnk20->m_pList == TNULL)
        Unk7F0B6918();
    Unk7F0BAA7C();
    Unk7F0B6F5C();
    Unk7F0B8FF8(a_fDeltaTime);
    m_fUnk64 = TMath::Min(m_fUnk64, m_fUnk60);

    if (!(m_fUnkB0 < 0.0f)) {
        m_fUnkB0 -= a_fDeltaTime;
        if (!(m_fUnkB0 >= 0.0f)) {
            m_fUnkB0 = 0.0f;
            m_vUnkA0 = TVector4::VEC_ZERO;
        }
    }

    ANTCharEntity *pOwner = GetOwner();
    if (!(pOwner->m_vTranslation.y <= 200.0f) && !pOwner->Unk7F084608()) {
        TVector4 vPos = GetOwner()->m_vTranslation;
        vPos.y = -25.0f;
        m_vVelocity.y = 0.0f;
        GetOwner()->Unk7F084118(vPos);
    }

    if (!(m_fUnk110 <= 0.0f)) {
        m_fUnk110 -= a_fDeltaTime;
        if (!(m_fUnk110 > 0.0f))
            m_vUnk120 = TVector4::VEC_ZERO;
    }

    if (!(m_vVelocity.MagnitudeSqXZ() <= 0.0f) && Unk15())
        m_fUnk148 += a_fDeltaTime;
    else
        m_fUnk148 = 0.0f;

    m_fUnk64 = TMath::Min(m_fUnk64, m_fUnk60);
}

void AGndMotorComponent::Unk7F0BB14C(const TVector2 &a_rVec, TFLOAT a_fDeltaTime)
{
    m_vUnk40.x = a_rVec.x;
    m_vUnk40.z = a_rVec.y;
}

void AGndMotorComponent::Unk26()
{
    if (GetOwner()->Unk7F080388() || m_iUnk164 == 0 || (m_iUnk164 == 1 && (m_iUnk164 = 0, TTRUE))) {
        m_fUnk64 = 0.0f;
        m_vVelocity.x = 0.0f;
        m_vVelocity.z = 0.0f;
    } else {
        m_vVelocity = TVector4::VEC_ZERO;
        m_fUnk64 = 0.0f;
    }
}

TINT AGndMotorComponent::Unk27(const AIMoveGoal_t &a_rcGoal, TFLOAT a_fDeltaTime, TINT a_eMoveType)
{
    m_fUnk160 = a_fDeltaTime;
    m_iUnk164 = a_eMoveType;
    switch (a_eMoveType) {
    case 0:
        m_oJump.Stop();
        return Unk7F0B957C();
    case 1:
        return Unk7F0B9AEC();
    case 2:
        return Unk7F0BA764();
    }
    return 0;
}

void AGndMotorComponent::Unk8()
{
    m_bUnk134 = TTRUE;
    m_pMoveProbe = GetOwner()->FindComponent<AAIMoveProbe>();
    m_oJump.m_iUnk3C = 0;
    m_vVelocity = TVector4::VEC_ZERO;
    m_vUnk40 = TVector4::VEC_ZERO;
    m_fUnkB0 = 0.0f;
    m_fUnk110 = 0.0f;
    m_vUnk120 = TVector4::VEC_ZERO;
    m_bUnk138 = TTRUE;
    m_bUnk13C = TTRUE;
    m_fUnk148 = 0.0f;
    m_iUnk108 = 0;
    m_iUnk10C = 0;
    m_fUnk64 = 0.0f;
    m_bUnk130 = TTRUE;
    m_iUnk180 = 0;
    m_iUnk164 = 0;
    m_iUnk100 = 0;
    m_fUnk104 = 1.0f;
    Unk7F0B6F5C();
}

void AGndMotorComponent::Unk7F0BB150(TINT a_iUnk)
{
    if (!a_iUnk && !Unk7F0BB158())
        return;
    if (m_iUnk144 != 0 || Unk36())
        return;
    if (m_iUnk80 > 0)
        m_iUnk80 = 0;
    m_vVelocity.y = TMath::Min(m_vVelocity.y, 0.0f);
    Unk13(GetOwner()->m_fUnk15C + GetOwner()->m_fUnk15C * GetOwner()->m_fUnk160);
    if (GetOwner()->Unk7F084624() == 2)
        Unk26();
    TVector4 vJump(0.0f, -8.0f, 0.0f, 1.0f);
    if (!(Unk7F0BB168().MagnitudeSq() <= 0.0f))
        vJump = Unk7F0BB168();
    Unk7F0BB154(vJump, 0.0f, -15.0f);
    GetOwner()->Unk7F084810(0x14, -1.0f);
}

void AGndMotorComponent::Unk7F0BB154(const TVector4 &a_rVec, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    if (!(a_fUnk1 <= 0.0f)) {
        m_vUnk120 = a_rVec;
        if (!(m_vVelocity.y + m_vUnk120.y >= a_fUnk2))
            m_vUnk120.y = a_fUnk2 - m_vVelocity.y;
        m_fUnk110 = a_fUnk1;
    } else {
        m_vVelocity.Add(a_rVec);
        if (!(m_vVelocity.y >= a_fUnk2))
            m_vVelocity.y = a_fUnk2;
    }
}

void AGndMotorComponent::Unk7F0BB164(const TVector4 &a_rVec, TFLOAT a_fUnk)
{
    m_vUnkA0 = a_rVec;
    m_fUnkB0 = a_fUnk;
}

void AGndMotorComponent::Unk7F0BAA7C()
{
}

// cos 50 degrees: the steepest ground the probes accept (the collision
// callbacks read this copy).
TFLOAT g_fUnk801973AC __asm__("lbl_801973AC") = g_fUnk801981D0;
