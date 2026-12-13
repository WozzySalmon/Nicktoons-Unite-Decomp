// Unit 0x7F02633C-0x7F0269A4: AAnimationBreakpointParticles.
#include <new>
#include "game/AAnimatableObject.h"
#include "game/AAnimationBreakpointParticles.h"
// The original's .rodata has these two strings after the message of
// TRenderName.h (which AAnimatableObject.h includes), before the vtable.
#include "toshi/TTextureFactory.h"

extern TPString8 g_strMode __asm__("lbl_80196CF0");
extern TPString8 g_strSprite __asm__("lbl_80196D80");
extern TPString8 g_strStatic __asm__("lbl_80196D8C");
extern TPString8 g_strBone __asm__("lbl_80196BD8");
extern TPString8 g_strDoubleSided __asm__("lbl_80196C2C");

TDEFINE_CLASS(AAnimationBreakpointParticles, AAnimationBreakpoint, 0x10000, 4);

AAnimationBreakpointParticles::AAnimationBreakpointParticles()
{
    m_pEffect = TNULL;
}

TBOOL AAnimationBreakpointParticles::Create(const PProperties *a_pProperties)
{
    TBOOL bResult = AAnimationBreakpoint::Create(a_pProperties);
    TBOOL bResult2 = m_oUnk08.Unk7F0262A0(a_pProperties);
    bResult = (bResult != TFALSE) & (bResult2 != TFALSE);

    TPString8 strMode;
    a_pProperties->GetRequiredPropertyValue(strMode, g_strMode);
    if (strMode == g_strSprite) {
        m_pEffect = TNULL;
        m_iMode = 0;
    } else if (strMode == g_strStatic) {
        m_iMode = 1;
    }

    a_pProperties->GetRequiredPropertyValue(m_strUnk14, g_strBone);
    a_pProperties->GetRequiredPropertyValue(m_strUnk18, g_strDoubleSided);
    return bResult;
}

void AAnimationBreakpointParticles::Execute(AAnimatableObject *a_pObject, TFLOAT a_fTime)
{
    if (m_iMode == 0) {
        AAnimatableObject *pTarget = m_oUnk08.Unk7F026334(a_pObject);
        if (pTarget) {
            TINT iBone;
            {
                TRef<AModelInstance> oModel(*(AModelInstance **)((TUINT8 *)pTarget + 0x3C));
                TString8 strBone(m_strUnk14.GetString8().m_pBuffer);
                iBone = oModel->Unk7F05C16C(strBone);
            }

            if (iBone != -1) {
                TMatrix44 oMatrix;
                TRef<AModelInstance> oModel2(*(AModelInstance **)((TUINT8 *)pTarget + 0x3C));
                oModel2->Unk7F05C25C(iBone, oMatrix);

                TVector4 vecPosition;
                vecPosition = *(const TVector4 *)&oMatrix.m_f41;
                AParticleSystemGeneric *pEffect = (AParticleSystemGeneric *)TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                    m_strUnk18, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
                m_pEffect = pEffect;
                if (pEffect) {
                    TRef<AModelInstance> oModel3(*(AModelInstance **)((TUINT8 *)pTarget + 0x3C));
                    pEffect->AttachToBone(oModel3.Get(), iBone, TTRUE, TTRUE);
                }
            }
        }
    } else if (m_iMode == 1) {
        if (m_pEffect)
            m_pEffect->Unk7F22CF78();
    }
}
