#include <new>
#include "game/TUnk7F226548.h"
#include "game/ARandom.h"

TUnk7F226548::TUnk7F226548() : m_oVelocities(4, 10)
{
    m_vDirection = TVector4::VEC_NEGY;
    m_fUnk90 = 20.0f;
    m_fUnk94 = 5.0f;
    m_fUnk98 = 1.0f;
}

void TUnk7F226548::SetColourStart(const TVector4 &a_rColour) { m_vColourStart = a_rColour; }

void TUnk7F226548::SetColourEnd(const TVector4 &a_rColour) { m_vColourEnd = a_rColour; }

void TUnk7F226548::SetFlag(TUINT16 a_usFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_usFlags |= a_usFlag;
    else
        m_usFlags &= ~a_usFlag;
}

TBOOL TUnk7F226548::IsVisible() { return Unk7F222040(m_fUnk110, &m_vPosition); }

void TUnk7F226548::SetUnk98(TFLOAT a_fUnk) { m_fUnk98 = a_fUnk; }

void TUnk7F226548::SetFlag8(TBOOL a_bSet) { SetFlag(8, a_bSet); }

void TUnk7F226548::SetFlag10(TBOOL a_bSet) { SetFlag(0x10, a_bSet); }

void TUnk7F226548::SetFlag20(TBOOL a_bSet) { SetFlag(0x20, a_bSet); }

void TUnk7F226548::SetUnkC0(TFLOAT a_fUnk) { m_fUnkC0 = a_fUnk; }

TBOOL TUnk7F226548::IsType(const TString8 &a_rName) { return a_rName.Compare("splash_particles") == 0; }

TUnk7F221854 *TUnk7F226548::Create() { return new TUnk7F226548(); }

TINT TUnk7F226548::GetType() { return 10; }

TUnk7F226548::~TUnk7F226548() {}

void TUnk7F226548::Unk12()
{
    TUnk7F2220F8::Unk12();
    m_oVelocities.Clear();
    m_usFlags = 0;
    m_vUnkF0 = TVector4::VEC_ZERO;
    m_vUnk100 = TVector4::VEC_NEGY;
    m_fUnkC8 = 0.0f;
    m_vColourEnd.y = 1.0f;
    m_fUnkD4 = 0.0f;
    m_fUnkDC = 0.0f;
    m_iUnk28 = 0;
    m_usUnkCC = 0;
    m_fUnk98 = 1.88f;
    m_vColourStart.y = 1.0f;
    m_fUnkC0 = 0.0f;
    m_fUnkD8 = 0.0f;
    m_fUnk90 = 0.38f;
    m_vColourStart.x = 1.0f;
    m_fUnkE4 = 0.0f;
    m_vColourEnd.x = 1.0f;
    m_fUnkD0 = 0.0f;
    m_vColourEnd.z = 1.0f;
    m_fUnk110 = 7.0f;
    m_fUnkE0 = 0.0f;
    m_vColourStart.z = 1.0f;
    m_fUnk60 = 0.4f;
    m_fUnk94 = 11.43f;
    m_iUnkC4 = 0;
    m_vColourEnd.w = 1.0f;
    m_vColourStart.w = 1.0f;
}

void TUnk7F226548::Unk11()
{
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;

    m_fUnk68 = pRandom->GetFloatSigned() * m_fUnkD0 + m_fUnk68;
    m_fUnk64 = pRandom->GetFloatSigned() * m_fUnkD4 + m_fUnk64;
    Spawn(0, m_usCount);
    m_fUnkE8 = 0.0f;
    m_usUnkCC = m_usCount;
    if (m_iUnkC4 == 0) {
        m_usUnkCE = m_usCount;
    } else {
        m_usCount = 0;
        m_usUnkCE = 0;
    }
}

void TUnk7F226548::SetCapacity(TINT a_iCount)
{
    TUINT16 usOldCount = m_usCount;
    TUnk7F2220F8::SetCapacity(a_iCount);
    if (!m_oVelocities.SetCount(m_usCount))
        m_usCount = m_oVelocities.GetCapacity();
    if (m_usCount != a_iCount) {
        if (!m_oPositions.SetCount(m_usCount))
            m_usCount = m_oPositions.GetCapacity();
        if (!m_oColours.SetCount(m_usCount))
            m_usCount = m_oColours.GetCapacity();
        if (!m_oAges.SetCount(m_usCount))
            m_usCount = m_oAges.GetCapacity();
    }
    m_usUnkCC = m_usCount;
    if (m_usUnk2 > m_usCount)
        m_usUnk2 = m_usCount;
    if (usOldCount < m_usCount)
        Spawn(usOldCount, m_usCount);
}

void TUnk7F226548::Spawn(TUINT a_uiFrom, TUINT a_uiTo)
{
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    TUnkVec4Pages *pPositions = &m_oPositions;
    TUnkFloatPages *pAges = &m_oAges;
    TUnkColourPages *pColours = &m_oColours;
    for (TUINT i = a_uiFrom; i < a_uiTo; i++) {
        TVector4 &rPosition = pPositions->At(i);
        TVector4 &rVelocity = m_oVelocities.At(i);
        TFLOAT *pAge = &pAges->At(i);

        rPosition = m_vPosition;
        rPosition.x = m_fUnk90 * pRandom->GetFloatSigned() + rPosition.x;
        rPosition.y = m_fUnk90 * pRandom->GetFloatSigned() + rPosition.y;
        rPosition.z = m_fUnk90 * pRandom->GetFloatSigned() + rPosition.z;
        rVelocity = m_vDirection;
        rVelocity.x = pRandom->GetFloatSigned() * m_fUnkDC + rVelocity.x;
        rVelocity.y = pRandom->GetFloatSigned() * m_fUnkDC + rVelocity.y;
        rVelocity.z = pRandom->GetFloatSigned() * m_fUnkDC + rVelocity.z;
        if (IsFlagSet(0x80) == TTRUE)
            rVelocity.Normalise();
        rVelocity.Multiply(m_fUnkE0 * pRandom->GetFloatSigned() + m_fUnk94);
        if (IsFlagSet(0x40)) {
            TFLOAT fAge = pRandom->GetFloat();
            *pAge = fAge;
            TVector4 vStep;
            vStep.Multiply(rVelocity, 1.0f - fAge);
            rPosition.x += vStep.x;
            rPosition.y += vStep.y;
            rPosition.z += vStep.z;
        } else if (!IsFlagSet(0x20)) {
            *pAge = pRandom->GetFloatSigned() * m_fUnkD8 + 1.0f;
        } else {
            *pAge = 1.0f - pRandom->GetFloat() * m_fUnkD8;
        }
        TVector4 vColour;
        vColour.Lerp4(m_vColourEnd, m_vColourStart, pAges->At(i));
        pColours->At(i) = ((TINT)(vColour.x * 255.0f) << 24) | ((TINT)(vColour.y * 255.0f) << 16)
                           | ((TINT)(vColour.z * 255.0f) << 8) | (TINT)(vColour.w * 255.0f);
    }
}
