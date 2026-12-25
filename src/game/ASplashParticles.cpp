// Unit 0x7F226548-END: Unk7F226548.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ASplashParticlesInline.h"
#include "game/ARandom.h"

ASplashParticles::ASplashParticles() : m_oVelocities(4, 10)
{
    m_vDirection = TVector4::VEC_NEGY;
    m_fSpawnRadius = 20.0f;
    m_fSpeed = 5.0f;
    m_fGravityScale = 1.0f;
}

ASplashParticles::~ASplashParticles() {}

void ASplashParticles::InitParticles()
{
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;

    m_fEndSize = pRandom->GetFloatSigned() * m_fEndSizeSpread + m_fEndSize;
    m_fStartSize = pRandom->GetFloatSigned() * m_fStartSizeSpread + m_fStartSize;
    Spawn(0, m_uiCount);
    m_fTime = 0.0f;
    m_usMaxCount = m_uiCount;
    if (m_iUnkC4 == 0) {
        m_usFirstNew = m_uiCount;
    } else {
        m_uiCount = 0;
        m_usFirstNew = 0;
    }
}

void ASplashParticles::Spawn(TUINT a_uiFrom, TUINT a_uiTo)
{
    TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
    for (TUINT i = a_uiFrom; i < a_uiTo; i++) {
        TVector4 &rPosition = m_oPositions[i];
        TVector4 &rVelocity = m_oVelocities[i];
        TFLOAT *pAge = &m_oAges[i];
        // DEADLOCAL: 48 bytes of the original's frame that no instruction
        // touches; the function matches only with an unused local here. Its
        // type and name are guesses.
        TVector4 vUnused1;
        TVector4 vUnused2;
        TVector4 vUnused3;
        TVector4 vColour;

        rPosition = m_vEmitPosition;
        rPosition.x = m_fSpawnRadius * pRandom->GetFloatSigned() + rPosition.x;
        rPosition.y = m_fSpawnRadius * pRandom->GetFloatSigned() + rPosition.y;
        rPosition.z = m_fSpawnRadius * pRandom->GetFloatSigned() + rPosition.z;
        rVelocity = m_vDirection;
        rVelocity.x = pRandom->GetFloatSigned() * m_fVelocitySpread + rVelocity.x;
        rVelocity.y = pRandom->GetFloatSigned() * m_fVelocitySpread + rVelocity.y;
        rVelocity.z = pRandom->GetFloatSigned() * m_fVelocitySpread + rVelocity.z;
        if (IsFlagSet(0x80) == TTRUE)
            rVelocity.Normalise();
        rVelocity.Multiply(m_fSpeedSpread * pRandom->GetFloatSigned() + m_fSpeed);
        if (IsFlagSet(0x40)) {
            TFLOAT fAge = pRandom->GetFloat();
            *pAge = fAge;
            TVector4 vStep;
            vStep.Multiply(rVelocity, 1.0f - fAge);
            rPosition.x += vStep.x;
            rPosition.y += vStep.y;
            rPosition.z += vStep.z;
        } else if (!IsFlagSet(0x20)) {
            *pAge = pRandom->GetFloatSigned() * m_fAgeSpread + 1.0f;
        } else {
            *pAge = 1.0f - pRandom->GetFloat() * m_fAgeSpread;
        }
        vColour.Lerp4(m_vColourEnd, m_vColourStart, m_oAges[i]);
        m_oColours[i] = ((TINT)(vColour.x * 255.0f) << 24) | ((TINT)(vColour.y * 255.0f) << 16)
                           | ((TINT)(vColour.z * 255.0f) << 8) | (TINT)(vColour.w * 255.0f);
    }
}

void ASplashParticles::Reset()
{
    APagedParticles::Reset();
    m_oVelocities.Clear();
    m_usFlags = 0;
    m_vUnkF0 = TVector4::VEC_ZERO;
    m_vUnk100 = TVector4::VEC_NEGY;
    m_fEndSizeSpread = 0.0f;
    m_fAgeSpeed = 0.4f;
    m_fStartSizeSpread = 0.0f;
    m_fAgeSpread = 0.0f;
    m_fVelocitySpread = 0.0f;
    m_fSpeedSpread = 0.0f;
    m_fUnkE4 = 0.0f;
    m_fDuration = 0.0f;
    m_fSpawnDuration = 0.0f;
    m_iUnk28 = 0;
    m_iUnkC4 = 0;
    m_usMaxCount = 0;
    m_vColourStart.Set(1.0f, 1.0f, 1.0f, 1.0f);
    m_vColourEnd.Set(1.0f, 1.0f, 1.0f, 1.0f);
    m_fSpeed = 11.43f;
    m_fSpawnRadius = 0.38f;
    m_fGravityScale = 1.88f;
    m_fVisibleRadius = 7.0f;
}

void ASplashParticles::SetColourStart(const TVector4 &a_rColour) { m_vColourStart = a_rColour; }

void ASplashParticles::SetColourEnd(const TVector4 &a_rColour) { m_vColourEnd = a_rColour; }

void ASplashParticles::SetCount(TINT a_iCount)
{
    TUINT16 usOldCount = m_uiCount;
    APagedParticles::SetCount(a_iCount);
    if (!m_oVelocities.SetCount(m_uiCount))
        m_uiCount = m_oVelocities.GetCapacity();
    if (m_uiCount != a_iCount) {
        if (!m_oPositions.SetCount(m_uiCount))
            m_uiCount = m_oPositions.GetCapacity();
        if (!m_oColours.SetCount(m_uiCount))
            m_uiCount = m_oColours.GetCapacity();
        if (!m_oAges.SetCount(m_uiCount))
            m_uiCount = m_oAges.GetCapacity();
    }
    m_usMaxCount = m_uiCount;
    if (m_uiRenderCount > m_uiCount)
        m_uiRenderCount = m_uiCount;
    if (usOldCount < m_uiCount)
        Spawn(usOldCount, m_uiCount);
}

// Slot 13: the per-frame update. Returns TFALSE once every particle is gone.
TBOOL ASplashParticles::Update(TFLOAT a_fDelta)
{
    TUINT i;
    TRandom &rRandom = ARandom::GetSingleton()->m_oRandom;
    TRandom *pRandom = &rRandom;
    TBOOL bFinished = TTRUE;
    // DEADLOCAL: 16 bytes of the original's frame (0x08) that no instruction
    // touches; the function matches only with an unused local here. Its type
    // and name are guesses.
    TVector4 vUnused;
    TVector4 vStep;

    m_fTime = m_fTime + a_fDelta;
    TFLOAT fStep = a_fDelta * m_fAgeSpeed;
    if (m_fTime > m_fSpawnDuration) {
        m_uiCount = m_usMaxCount;
    } else {
        if (m_usMaxCount == 0) {
            m_uiCount = 0;
        } else {
            TFLOAT fT;
            switch (m_iUnkC4) {
            case 0:
                m_uiCount = m_usMaxCount;
                break;
            case 1:
                m_uiCount = (TINT)(m_fTime / m_fSpawnDuration * (TFLOAT)(m_usMaxCount - 1)) + 1;
                break;
            case 2:
                fT = m_fTime / m_fSpawnDuration;
                fT = fT * fT;
                m_uiCount = (TINT)(fT * (TFLOAT)(m_usMaxCount - 1)) + 1;
                break;
            case 3:
                fT = m_fTime / m_fSpawnDuration;
                fT = 1.0f - fT;
                fT = fT * fT;
                fT = 1.0f - fT;
                m_uiCount = (TINT)(fT * (TFLOAT)(m_usMaxCount - 1)) + 1;
                break;
            case 4:
                fT = m_fTime / m_fSpawnDuration;
                fT = fT * (fT * fT);
                m_uiCount = (TINT)(fT * (TFLOAT)(m_usMaxCount - 1)) + 1;
                break;
            case 5:
                fT = m_fTime / m_fSpawnDuration;
                fT = 1.0f - fT;
                fT = fT * (fT * fT);
                fT = 1.0f - fT;
                m_uiCount = (TINT)(fT * (TFLOAT)(m_usMaxCount - 1)) + 1;
                break;
            }
        }
    }
    SetFlag(1, TTRUE);
    SetFlag(2, TTRUE);

    if (m_usFirstNew < m_uiCount) {
        TBOOL bFlat = IsFlagSet(4);
        TBOOL bNormalise = IsFlagSet(0x80);
        for (i = m_usFirstNew; i < m_uiCount; i++) {
            TVector4 &rPosition = m_oPositions[i];
            TVector4 &rVelocity = m_oVelocities[i];
            rPosition = m_vEmitPosition;
            rPosition.x = m_fSpawnRadius * pRandom->GetFloatSigned() + rPosition.x;
            if (!bFlat)
                rPosition.y = m_fSpawnRadius * pRandom->GetFloatSigned() + rPosition.y;
            rPosition.z = m_fSpawnRadius * pRandom->GetFloatSigned() + rPosition.z;
            rVelocity = m_vDirection;
            rVelocity.x = pRandom->GetFloatSigned() * m_fVelocitySpread + rVelocity.x;
            rVelocity.y = pRandom->GetFloatSigned() * m_fVelocitySpread + rVelocity.y;
            rVelocity.z = pRandom->GetFloatSigned() * m_fVelocitySpread + rVelocity.z;
            if (bNormalise == TTRUE)
                rVelocity.Normalise();
            rVelocity.Multiply(m_fSpeedSpread * pRandom->GetFloatSigned() + m_fSpeed);
        }
        m_usFirstNew = m_uiCount;
    }

    TFLOAT fFade = 1.0f;
    TFLOAT fFadeTime = 1.0f / m_fAgeSpeed * 0.1f;
    if (m_fTime < fFadeTime)
        fFade = m_fTime / fFadeTime;
    TBOOL bRespawn = IsFlagSet(0x20);
    TBOOL bFadeColour = IsFlagSet(8);
    TINT iStart0 = (TINT)(m_vColourStart.x * 255.0f);
    TINT iStart1 = (TINT)(m_vColourStart.y * 255.0f);
    TINT iStart2 = (TINT)(m_vColourStart.z * 255.0f);
    TFLOAT fFade255 = fFade * 255.0f;
    TINT iStart3 = (TINT)(m_vColourStart.w * fFade255);
    TINT iEnd0 = (TINT)(m_vColourEnd.x * 255.0f);
    TINT iEnd1 = (TINT)(m_vColourEnd.y * 255.0f);
    TINT iEnd2 = (TINT)(m_vColourEnd.z * 255.0f);
    TINT iEnd3 = (TINT)(m_vColourEnd.w * fFade255);
    for (i = 0; i < m_uiCount; i++) {
        TVector4 &rPosition = m_oPositions[i];
        TVector4 &rVelocity = m_oVelocities[i];
        TFLOAT *pAge = &m_oAges[i];
        TFLOAT fAge = *pAge - fStep;
        *pAge = fAge;
        if (fAge <= 0.0f) {
            if (!bRespawn) {
                *pAge = 0.0f;
                m_oColours[i] = 0;
                continue;
            }
            rPosition = m_vEmitPosition;
            rPosition.x = m_fSpawnRadius * pRandom->GetFloatSigned() + rPosition.x;
            rPosition.y = m_fSpawnRadius * pRandom->GetFloatSigned() + rPosition.y;
            rPosition.z = m_fSpawnRadius * pRandom->GetFloatSigned() + rPosition.z;
            *pAge = 1.0f - pRandom->GetFloat() * m_fAgeSpread;
            rVelocity = m_vDirection;
            rVelocity.x = pRandom->GetFloatSigned() * m_fVelocitySpread + rVelocity.x;
            rVelocity.y = pRandom->GetFloatSigned() * m_fVelocitySpread + rVelocity.y;
            rVelocity.z = pRandom->GetFloatSigned() * m_fVelocitySpread + rVelocity.z;
            rVelocity.Multiply(m_fSpeedSpread * pRandom->GetFloatSigned() + m_fSpeed);
        }
        bFinished = TFALSE;
        vStep.Multiply(rVelocity, a_fDelta);
        rVelocity.y = m_fGravityScale * a_fDelta * 9.8f + rVelocity.y;
        rPosition.x = rPosition.x + vStep.x;
        rPosition.y = rPosition.y + vStep.y;
        rPosition.z = rPosition.z + vStep.z;
        if (bFadeColour == TTRUE) {
            TINT iAge = (TINT)(*pAge * 255.0f);
            TINT iRed = iEnd0 + (((iStart0 - iEnd0) * iAge) >> 8);
            TINT iGreen = iEnd1 + (((iStart1 - iEnd1) * iAge) >> 8);
            TINT iBlue = iEnd2 + (((iStart2 - iEnd2) * iAge) >> 8);
            TINT iAlpha = iEnd3 + (((iStart3 - iEnd3) * iAge) >> 8);
            m_oColours[i] = (iRed << 24) | (iGreen << 16) | (iBlue << 8) | iAlpha;
        } else {
            m_oColours[i] = ((TINT)(m_vColourStart.x * 255.0f) << 24) | ((TINT)(m_vColourStart.y * 255.0f) << 16)
                              | ((TINT)(m_vColourStart.z * 255.0f) << 8)
                              | (TINT)(m_vColourStart.w * fFade * 255.0f);
        }
    }

    m_fTime = m_fTime + a_fDelta;
    if (bFinished == TTRUE) {
        if (IsFlagSet(0x20) == TTRUE)
            bFinished = TFALSE;
        if (IsFlagSet(0x10) == TTRUE && !IsFlagSet(0x20)) {
            if (m_fTime > m_fDuration) {
                m_fTime = 0.0f;
                for (i = 0; i < m_uiCount; i++) {
                    TVector4 &rPosition = m_oPositions[i];
                    TVector4 &rVelocity = m_oVelocities[i];
                    rPosition = m_vEmitPosition;
                    rPosition.x = m_fSpawnRadius * pRandom->GetFloatSigned() + rPosition.x;
                    rPosition.y = m_fSpawnRadius * pRandom->GetFloatSigned() + rPosition.y;
                    rPosition.z = m_fSpawnRadius * pRandom->GetFloatSigned() + rPosition.z;
                    m_oAges[i] = 1.0f - pRandom->GetFloat() * m_fAgeSpread;
                    rVelocity = m_vDirection * (m_fSpeedSpread * pRandom->GetFloatSigned() + m_fSpeed);
                    if (IsFlagSet(0x80) == TTRUE)
                        rVelocity.Normalise();
                    rVelocity.x = pRandom->GetFloatSigned() * m_fVelocitySpread + rVelocity.x;
                    rVelocity.y = pRandom->GetFloatSigned() * m_fVelocitySpread + rVelocity.y;
                    rVelocity.z = pRandom->GetFloatSigned() * m_fVelocitySpread + rVelocity.z;
                }
            }
            bFinished = TFALSE;
        }
    }
    TBOOL bResult;
    if (m_uiCount == m_usMaxCount)
        bResult = !bFinished;
    else
        bResult = TTRUE;
    return bResult;
}

void ASplashParticles::SetFlag(TUINT16 a_usFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_usFlags |= a_usFlag;
    else
        m_usFlags &= ~a_usFlag;
}
