// Unit 0x7F229A0C-0x7F229F98: AInterpRibbonParticles.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AInterpRibbonParticles.h"
#include "game/AModelInstance.h"
#include "toshi/TMath.h"
#include "game/AInterpRibbonParticlesInline.h"


// --- "interp_ribbon_particles" ------------------------------------------------

AInterpRibbonParticles::AInterpRibbonParticles()
{
    m_vDirection = TVector4::VEC_NEGY;
    m_fInterval = 0.0f;
    m_fTime = 0.0f;
    m_iLastPoint = -1;
    m_uiCount = 0;
    AInterpRibbonParticles::Reset();
}

AInterpRibbonParticles::~AInterpRibbonParticles() {}

void AInterpRibbonParticles::InitParticles()
{
    m_fInterval = 0.0f;
    m_iLastPoint = -1;
    m_fTime = 0.0f;
    ARibbonParticles::InitParticles();
}

void AInterpRibbonParticles::Reset()
{
    m_fInterval = 0.0f;
    m_iLastPoint = -1;
    m_fTime = 0.0f;
    ARibbonParticles::Reset();
}

void AInterpRibbonParticles::Finish()
{
    ARibbonParticles::Finish();
    m_fInterval = 0.0f;
}

void AInterpRibbonParticles::SetInterval(TFLOAT a_fInterval) { m_fInterval = a_fInterval; }

void AInterpRibbonParticles::SetInterpFlag(TINT a_usFlag, TBOOL a_bSet)
{
    if (a_bSet)
        m_usInterpFlags |= a_usFlag;
    else
        m_usInterpFlags &= ~a_usFlag;
}

// Every m_fInterval seconds adds points from the last one to the emitter,
// blending position, direction and age between them.
TBOOL AInterpRibbonParticles::Update(TFLOAT a_fDeltaTime)
{
    if (m_fInterval != 0.0f) {
        m_fTime += a_fDeltaTime;
        TUINT uiSteps = m_fTime / m_fInterval;
        if (uiSteps != 0) {
            if (m_iLastPoint < 0 || uiSteps == 1) {
                m_iLastPoint = AddPoint(m_vEmitPosition, m_vDirection);
            } else {
                TVector4 &rLastPos = m_oPositions[m_iLastPoint];
                TVector4 &rLastDir = m_oDirections[m_iLastPoint];
                TFLOAT fLastAge = m_oAges[m_iLastPoint];
                TVector4 vStart;
                TVector4 vEnd;
                TVector4 vOffset;
                if (m_usInterpFlags & 1) {
                    vEnd = m_vEmitPosition;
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
                        vPos.Lerp4(rLastPos, m_vEmitPosition, fT);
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
    return ARibbonParticles::Update(a_fDeltaTime);
}
