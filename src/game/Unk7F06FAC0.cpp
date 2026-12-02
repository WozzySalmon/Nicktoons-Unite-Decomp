// Unit 0x7F06FAC0-0x7F07496C: the camera controller (TUnk80195960), an
// ANTWorldEntityAnimated that drives the game camera and its shakes.

#include <new>
#include "game/TUnk80195960.h"
#include "game/ACamera.h"

extern "C" TFLOAT fn_7F3125F4(TFLOAT a_fValue);

// Float globals of other units.
extern TFLOAT lbl_80195988;
extern TFLOAT lbl_80195990;

void TUnk7F06FAC0::Unk7F06FAC0(const TVector4 &a_rcVec, TFLOAT a_fStart, TFLOAT a_fDuration, TINT a_iMode, TFLOAT a_fUnk14, TFLOAT a_fUnk18)
{
    m_fValue = 0.0f;
    m_vUnk00 = a_rcVec;
    m_fStart = a_fStart;
    m_fUnk14 = a_fUnk14;
    m_fUnk1C = a_fUnk18 * a_fUnk18;
    m_fDuration = a_fDuration;
    m_iMode = a_iMode;
    m_fUnk18 = a_fUnk18;
    m_fTime = 0.0f;
}

TBOOL TUnk7F06FAC0::Unk7F06FB10(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    if (!(m_fTime <= m_fDuration))
        return 0;
    if (m_iMode != 0) {
        TFLOAT fRatio = 1.0f - m_fTime / m_fDuration;
        if (m_iMode == 2)
            fRatio = fRatio * fRatio;
        m_fValue = m_fStart * fRatio;
    } else {
        m_fValue = m_fStart;
    }
    return 1;
}

void TUnk80195960::Unk7F070F60(ACamera *a_pCamera)
{
    if (m_pUnk164 != TNULL) {
        m_pUnk164 = (TUnk7F01F518 *)a_pCamera;
        return;
    }
    TVector4 vPosition(-5.0f, 0.0f, 0.0f, 1.0f);
    m_pUnk164 = (TUnk7F01F518 *)a_pCamera;
    TVector4 vTarget(5.0f, 0.0f, 0.0f, 1.0f);
    a_pCamera->Unk7F01F518(vPosition, vTarget);
}

void TUnk80195960::Unk7F0710C4(TINT a_iUnk)
{
    m_iUnk16C = a_iUnk;
    if (a_iUnk != 0)
        Unk7F070FF4(2);
}

void TUnk80195960::Unk7F071614(const TVector2 &a_rAxes)
{
    if (m_iUnk160 == 0)
        m_vUnk1B0 = a_rAxes;
}

void TUnk80195960::Unk7F071634(TFLOAT a_fValue)
{
    if (m_pUnk164 != TNULL)
        ((ACamera *)m_pUnk164)->Unk7F01F600(-a_fValue);
}

void TUnk80195960::Unk7F071664(TFLOAT a_fValue)
{
    if (m_pUnk164 != TNULL)
        ((ACamera *)m_pUnk164)->Unk7F01F628(-a_fValue, 0.01f);
}

void TUnk80195960::Unk7F071F60(TINT a_iMode, TFLOAT a_fStart, TFLOAT a_fDuration)
{
    if (m_iUnk3C0 < 10) {
        m_aUnk1E0[m_iUnk3C0].Unk7F06FAC0(TVector4::VEC_ZERO, a_fStart, a_fDuration, a_iMode, 1.8446743e19f, 1.8446743e19f);
        m_iUnk3C0++;
    }
}

const TVector4 *TUnk80195960::Unk7F0729A4() { return &m_vUnk1A0; }
const TVector4 *TUnk80195960::Unk7F073004() { return &m_vUnk1A0; }

TFLOAT TUnk80195960::Unk7F07293C()
{
    TFLOAT fAngle = ((ACamera *)m_pUnk164)->m_f98 * 0.5f;
    TFLOAT fDistance = TVector4::Distance(m_vUnk190, m_vUnk1A0);
    return fn_7F3125F4(fAngle) * fDistance * lbl_80195988;
}

TFLOAT TUnk80195960::Unk7F07300C()
{
    TFLOAT fAngle = ((ACamera *)m_pUnk164)->m_f98 * 0.5f;
    TFLOAT fDistance = TVector4::Distance(m_vUnk190, m_vUnk1A0);
    return fn_7F3125F4(fAngle) * fDistance * lbl_80195990;
}

TFLOAT TUnk80195960::Unk7F073074()
{
    TFLOAT fAngle = ((ACamera *)m_pUnk164)->m_f98 * 0.5f;
    TFLOAT fDistance = TVector4::Distance(m_vUnk190, m_vUnk1A0);
    return fn_7F3125F4(fAngle) * fDistance;
}

void TUnk80195960::Unk7F0730D4(const TVector4 &a_rcVec)
{
    TINT iIndex = m_iUnk470;
    if (iIndex < 8) {
        TVector4 *pArray = m_aUnk3F0;
        m_iUnk470 = iIndex + 1;
        TVector4 *pDest = pArray + iIndex;
        *pDest = a_rcVec;
    }
}
