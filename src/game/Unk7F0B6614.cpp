// Unit 0x7F0B6614-0x7F0BB024: AGndMotorComponent
// (include/game/AGndMotorComponent.h), the ground motor of the characters.
// The functions not written yet are still the original's code.
#include <new>
#include "game/AGndMotorComponent.h"
#include "game/ANTWorldEntity.h"
#include "game/TUnk8019599C.h"

TDEFINE_CLASS(AGndMotorComponent, AMotorComponent, 0x10000, 16);

AGndMotorComponent::AGndMotorComponent()
    : m_vUnk20(TVector4::VEC_POSX), m_vVelocity(TVector4::VEC_POSX), m_vUnk40(TVector4::VEC_POSX),
      m_vUnk50(TVector4::VEC_POSX), m_fUnk60(0.75f), m_fUnk64(0.0f), m_fUnk70(20.0f), m_fUnk78(1.0f),
      m_iUnk7C(0), m_iUnk80(0), m_fUnk84(-1.0f), m_pUnk8C(TNULL), m_vUnkA0(TVector4::VEC_ZERO),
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

// cos 50 degrees: the steepest ground the probes accept (the collision
// callbacks read this copy).
TFLOAT g_fUnk801973AC __asm__("lbl_801973AC") = g_fUnk801981D0;
