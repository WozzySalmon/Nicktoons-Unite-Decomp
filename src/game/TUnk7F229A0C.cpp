// Unit 0x7F229A0C-0x7F229F98: TUnk7F229A0C.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/TUnk7F229A0C.h"
#include "game/AModelInstance.h"
#include "toshi/TMath.h"

// --- "interp_ribbon_particles" ------------------------------------------------

TUnk7F229A0C::TUnk7F229A0C()
{
    m_vDirection = TVector4::VEC_NEGY;
    m_fInterval = 0.0f;
    m_fTime = 0.0f;
    m_iLastPoint = -1;
    m_uiCount = 0;
    TUnk7F229A0C::Reset();
}

TUnk7F229A0C::~TUnk7F229A0C() {}

void TUnk7F229A0C::InitParticles()
{
    m_fInterval = 0.0f;
    m_iLastPoint = -1;
    m_fTime = 0.0f;
    TUnk7F229F98::InitParticles();
}

void TUnk7F229A0C::Reset()
{
    m_fInterval = 0.0f;
    m_iLastPoint = -1;
    m_fTime = 0.0f;
    TUnk7F229F98::Reset();
}

void TUnk7F229A0C::Finish()
{
    TUnk7F229F98::Finish();
    m_fInterval = 0.0f;
}

void TUnk7F229A0C::SetInterval(TFLOAT a_fInterval) { m_fInterval = a_fInterval; }

void TUnk7F229A0C::SetInterpFlag(TINT a_usFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_usInterpFlags |= a_usFlag;
    else
        m_usInterpFlags &= ~a_usFlag;
}

// Every m_fInterval seconds adds points from the last one to the emitter,
// blending position, direction and age between them.
TBOOL TUnk7F229A0C::Update(TFLOAT a_fDeltaTime)
{
    if (m_fInterval != 0.0f) {
        m_fTime += a_fDeltaTime;
        TUINT uiSteps = m_fTime / m_fInterval;
        if (uiSteps != 0) {
            if (m_iLastPoint < 0 || uiSteps == 1) {
                m_iLastPoint = AddPoint(m_vUnk10, m_vDirection);
            } else {
                TVector4 &rLastPos = m_oPositions[m_iLastPoint];
                TVector4 &rLastDir = m_oDirections[m_iLastPoint];
                TFLOAT fLastAge = m_oAges[m_iLastPoint];
                TVector4 vStart;
                TVector4 vEnd;
                TVector4 vOffset;
                if (m_usInterpFlags & 1) {
                    vEnd = m_vUnk10;
                    vOffset.Multiply(m_vDirection, 2.0f * m_fWidth);
                    vEnd.Add(vOffset);
                    vStart.Multiply(rLastDir, 2.0f);
                    vStart.Add(rLastPos);
                }
                TFLOAT fStep = 1.0f / uiSteps;
                TFLOAT fT = fStep;
                for (TUINT i = 0; i < uiSteps; i++) {
                    TVector4 vPos;
                    TVector4 vDir;
                    vDir.Lerp4(rLastDir, m_vDirection, fT);
                    vDir.Normalise();
                    if (m_usInterpFlags & 1) {
                        vPos.Lerp4(vStart, vEnd, fT);
                        vOffset.Multiply(vDir, 2.0f * m_fWidth);
                        vPos.Substract(vOffset);
                    } else {
                        vPos.Lerp4(rLastPos, m_vUnk10, fT);
                    }
                    m_iLastPoint = AddPoint(vPos, vDir);
                    if (m_iLastPoint > 0)
                        m_oAges[m_iLastPoint] = TMath::Lerp(fLastAge, 1.0f, fT);
                    fT += fStep;
                }
            }
            m_fTime -= uiSteps * m_fInterval;
        }
    }
    return TUnk7F229F98::Update(a_fDeltaTime);
}
