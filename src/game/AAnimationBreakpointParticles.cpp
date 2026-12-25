// Unit 0x7F02633C-0x7F0269A4: AAnimationBreakpointParticles.
#include <new>
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
// The original's .rodata has these two strings after the message of
// TRenderName.h (which AAnimatableObject.h includes), before the vtable.
#include "toshi/TTextureFactory.h"

extern TPString8 g_strMode __asm__("g_strMode");
extern TPString8 g_strSprite __asm__("g_strStart");
extern TPString8 g_strStatic __asm__("g_strStop");
extern TPString8 g_strBone __asm__("g_strBoneName");
extern TPString8 g_strDoubleSided __asm__("g_strEffect");

TDEFINE_CLASS(AAnimationBreakpointParticles, AAnimationBreakpoint, 0x10000, 4);

AAnimationBreakpointParticles::AAnimationBreakpointParticles()
{
    m_pEffect = TNULL;
}

TBOOL AAnimationBreakpointParticles::Create(const PProperties *a_pProperties)
{
    TBOOL bResult = AAnimationBreakpoint::Create(a_pProperties);
    TBOOL bResult2 = m_oTargetOption.Create(a_pProperties);
    bResult = (bResult != TFALSE) & (bResult2 != TFALSE);

    TPString8 strMode;
    a_pProperties->GetRequiredPropertyValue(strMode, g_strMode);
    if (strMode == g_strSprite) {
        m_pEffect = TNULL;
        m_iMode = 0;
    } else if (strMode == g_strStatic) {
        m_iMode = 1;
    }

    a_pProperties->GetRequiredPropertyValue(m_strBone, g_strBone);
    a_pProperties->GetRequiredPropertyValue(m_strDoubleSided, g_strDoubleSided);
    return bResult;
}

void AAnimationBreakpointParticles::Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime)
{
    if (m_iMode == 0) {
        AAnimatableObject *pTarget = m_oTargetOption.GetTarget(a_pObject);
        if (pTarget) {
            TINT iBone = pTarget->GetModelRef()->FindBone(TString8(m_strBone.GetString8().m_pBuffer));
            if (iBone != -1) {
                TMatrix44 oMatrix;
                pTarget->GetModelRef()->GetBoneMatrix(iBone, oMatrix);
                TVector4 vecPosition;
                vecPosition = *(const TVector4 *)&oMatrix.m_f41;
                AParticleSystemGeneric *pEffect = (AParticleSystemGeneric *)AParticleManager::ms_pSingleton->StartEffect(
                    m_strDoubleSided, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                m_pEffect = pEffect;
                if (pEffect)
                    pEffect->AttachToBone(pTarget->GetModelRef(), iBone, TTRUE, TTRUE);
            }
        }
    } else if (m_iMode == 1) {
        if (m_pEffect)
            m_pEffect->Kill();
    }
}
