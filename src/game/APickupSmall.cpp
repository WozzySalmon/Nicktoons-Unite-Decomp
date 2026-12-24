// Unit 0x7F14777C-0x7F147AEC: APickupSmall (include/game/APickupSmall.h).
// The model helper before it is game/ABoneGlow.cpp.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMath.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"
#include "game/APickupSphere.h"
#include "game/APickupSmall.h"

extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");
static const TFLOAT s_aAPickupSmallInterpTable[] = { 0.25f, 0.2f };

TDEFINE_CLASS_NORUNTIME(APickupSmall, APickupSphere, 0x10000, 1);

APickupSmall::APickupSmall(TINT a_iUnk, const TString8 &a_rName, const TString8 &a_rName2,
                           const TString8 &a_rName3, const TVector4 &a_rVector,
                           TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3)
    : APickupSphere(a_iUnk, a_rName, a_rName2, a_rName3, a_rVector, a_f1, a_f2, a_f3, 0.67f,
                    0.125f * lbl_801984D0, -0.125f * lbl_801984D0,
                    0.1f * lbl_801984D0, -0.12f * lbl_801984D0)
{
    m_fPulseTime = 0.0f;
    TVector4 oVec(0.0f, 0.0f, 0.0f, 1.0f);
    m_oStaticMesh.m_pModelInstance->SetBoundingSphere(oVec);
}

void APickupSmall::Tick(TFLOAT a_fUnk)
{
    if (m_iUnk158 != 0)
        return;
    if (!(m_ucEntityBits & 0x10) && m_iPickupState != 2 && m_iPickupState != 4)
        return;

    APickupSphere::Tick(a_fUnk);

    m_fPulseTime += a_fUnk;
    if (m_fPulseTime >= 2.0f) {
        do {
            m_fPulseTime -= 2.0f;
        } while (m_fPulseTime >= 2.0f);
    }

    m_aModels[0]->SetOpacity(GetPulseScale(0, m_fPulseTime));

    TFLOAT fValue = m_fPulseTime + 0.5f;
    if (fValue >= 2.0f) {
        do {
            fValue -= 2.0f;
        } while (fValue >= 2.0f);
    }
    m_aModels[1]->SetOpacity(GetPulseScale(1, fValue));
}

TFLOAT APickupSmall::GetPulseScale(TINT a_iIndex, TFLOAT a_fValue)
{
    TFLOAT fOne = 1.0f;
    if (fOne >= a_fValue)
        return (fOne - s_aAPickupSmallInterpTable[a_iIndex]) * (fOne - a_fValue) + s_aAPickupSmallInterpTable[a_iIndex];
    return (fOne - s_aAPickupSmallInterpTable[a_iIndex]) * (a_fValue - fOne) + s_aAPickupSmallInterpTable[a_iIndex];
}
