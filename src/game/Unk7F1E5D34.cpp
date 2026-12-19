// Unit 0x7F1E5D34-0x7F1E69A4: the dizzy stars over a character's head,
// TUnk7F1E5D34 (include/game/TUnk7F1E5D34.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "game/TUnk7F1E5D34.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AAnimationBreakpointParticles.h"

extern const TFLOAT g_fPi __asm__("lbl_801984C8");
extern const TFLOAT g_fHalfPi __asm__("lbl_801984CC");
extern const TFLOAT g_fTwoPi __asm__("lbl_801984D0");

// The pooled "head_stars" and "head_stars_orbit" (game/Unk7F045B60.cpp).
extern TPString8 lbl_80197084;
extern TPString8 lbl_80197088;

// The stars' positions in their rings (three, then two), before scaling:
// four floats each. A class member: the original has it before the
// constructor's strings, where GCC 2.95 puts a global (a file-static
// constant would come after the functions' constants).
const TFLOAT TUnk7F1E5D34::ms_afStarDirections[5 * 4] = {
    0.0f, 0.0f, 1.0f, 1.0f,
    0.866f, 0.0f, -0.5f, 1.0f,
    -0.866f, 0.0f, -0.5f, 1.0f,
    1.0f, 0.0f, 0.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 1.0f,
};

// The emitters all instances share and the number of instances showing.
AParticleEmitter *lbl_80195D70 = TNULL;
AParticleEmitter *lbl_80195D74 = TNULL;
TINT lbl_80195D78 = 0;

// The rings' spin and twist speeds.
static const TFLOAT s_afSpinSpeed[2] = { 2.5f, 3.125f };
static const TFLOAT s_afTwistSpeed[2] = { 5.0f, 6.25f };

// The second ring's extra tilt: evaluated by the unit's static initialiser.
static TFLOAT s_fRingTilt = g_fPi * 0.25f;

static inline TMatrix44 Multiply(const TMatrix44 &a_rcLeft, const TMatrix44 &a_rcRight)
{
    TMatrix44 oResult;
    oResult.Multiply(a_rcLeft, a_rcRight);
    return oResult;
}

TUnk7F1E5D34::TUnk7F1E5D34(ANTWorldEntity *a_pOwner, TFLOAT a_fHeight)
    : m_pOwner(a_pOwner)
    , m_iUnk18(0)
    , m_fHeight(a_fHeight)
{
    for (TINT i = 0; i < 5; i++)
        m_apStars[i] = TNULL;
    for (TINT j = 0; j < 2; j++)
        m_apOrbits[j] = TNULL;

    m_afSwing[0] = 0.25f;
    m_afSwing[1] = -0.25f;
    m_afSpin[1] = 0.0f;
    m_afSpin[0] = 0.0f;
    m_afTwist[1] = 0.0f;
    m_afTwist[0] = 0.0f;
    m_afSwingDir[0] = -1.0f;
    m_afSwingDir[1] = 1.0f;

    {
        TRef<AModelInstance> oModel(static_cast<ANTWorldEntityAnimated *>(m_pOwner)->m_pAnimD0->GetModelRef());
        AModelInstance *pModel = oModel.Get();
        TString8 strName("ch_main_locator", TNULL);
        m_iLocatorBone = pModel->Unk7F05C16C(strName);
    }
    if (m_iLocatorBone == -1) {
        TRef<AModelInstance> oModel(static_cast<ANTWorldEntityAnimated *>(m_pOwner)->m_pAnimD0->GetModelRef());
        AModelInstance *pModel = oModel.Get();
        TString8 strName("c_head", TNULL);
        m_iHeadBone = pModel->Unk7F05C1C0(strName);
    } else {
        m_iHeadBone = -1;
    }
}

TUnk7F1E5D34::~TUnk7F1E5D34()
{
    lbl_80195D78 = 0;
    lbl_80195D74 = TNULL;
    lbl_80195D70 = TNULL;
}

void TUnk7F1E5D34::Unk7F1E5FF8()
{
    m_iUnk18 = 1;
    lbl_80195D78++;
    if (lbl_80195D70 == TNULL) {
        AParticleSystemGeneric *pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
            lbl_80197084, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pSystem) {
            lbl_80195D70 = pSystem->GetEmitter(lbl_80197084);
            pSystem = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                lbl_80197088, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
            if (pSystem) {
                lbl_80195D74 = pSystem->GetEmitter(lbl_80197088);
            } else {
                if (lbl_80195D70) {
                    lbl_80195D70->m_pUnkC->m_pUnk0->Unk7F22CF78();
                    lbl_80195D70 = TNULL;
                }
                lbl_80195D78 = 0;
                m_iUnk18 = 0;
                return;
            }
        } else {
            lbl_80195D78 = 0;
            m_iUnk18 = 0;
            return;
        }
    }

    for (TINT i = 0; i < 5; i++)
        m_apStars[i] = lbl_80195D70->Unk7F233D80();
    for (TINT j = 0; j < 2; j++) {
        m_apOrbits[j] = lbl_80195D74->Unk7F233D80();
        if (m_apOrbits[j]) {
            // The constant is one bit above 0.96f (0x3F75C290).
            m_apOrbits[j]->m_fUnk5C = 0.96000004f;
            m_apOrbits[j]->m_pUnk6C = &m_aRings[j];
        }
    }
}

void TUnk7F1E5D34::Unk7F1E6144()
{
    m_iUnk18 = 0;
    for (TINT i = 0; i < 5; i++) {
        if (m_apStars[i]) {
            m_apStars[i]->Reset();
            m_apStars[i] = TNULL;
        }
    }
    for (TINT j = 0; j < 2; j++) {
        if (m_apOrbits[j]) {
            m_apOrbits[j]->Reset();
            m_apOrbits[j] = TNULL;
        }
    }
    if (--lbl_80195D78 == 0) {
        if (lbl_80195D70) {
            lbl_80195D70->m_pUnkC->m_pUnk0->Unk7F22CF78();
            lbl_80195D70 = TNULL;
        }
        if (lbl_80195D74) {
            lbl_80195D74->m_pUnkC->m_pUnk0->Unk7F22CF78();
            lbl_80195D74 = TNULL;
        }
    }
}

void TUnk7F1E5D34::Unk7F1E621C(TFLOAT a_fDeltaTime)
{
    if (m_iUnk18 == 0)
        return;

    TMatrix44 oHead;
    if (m_iLocatorBone == -1) {
        {
            TRef<AModelInstance> oModel(static_cast<ANTWorldEntityAnimated *>(m_pOwner)->m_pAnimD0->GetModelRef());
            oModel->Unk7F05C25C(m_iHeadBone, oHead);
        }
        oHead.Unk7F293358(g_fHalfPi);
    } else {
        TRef<AModelInstance> oModel(static_cast<ANTWorldEntityAnimated *>(m_pOwner)->m_pAnimD0->GetModelRef());
        oModel->Unk7F05C25C(m_iLocatorBone, oHead);
    }

    for (TINT i = 0; i < 2; i++) {
        m_afSwing[i] = a_fDeltaTime * ((1.0f - TMath::Abs(m_afSwing[i]) * 4.0f) * 0.8f + 0.2f) * m_afSwingDir[i] +
                       m_afSwing[i];
        TFLOAT fSwing = m_afSwing[i];
        if (!(fSwing < 0.25f)) {
            m_afSwing[i] = 0.25f - (fSwing - 0.25f);
            m_afSwingDir[i] = -m_afSwingDir[i];
        } else if (!(fSwing > -0.25f)) {
            m_afSwing[i] = -0.25f - (fSwing + 0.25f);
            m_afSwingDir[i] = -m_afSwingDir[i];
        }

        TMatrix44 oTilt = TMatrix44::IDENTITY;
        if (i == 1)
            oTilt.Unk7F293218(m_afSwing[i] + s_fRingTilt);
        else
            oTilt.Unk7F293218(m_afSwing[i]);
        TMatrix44 oSpin = oTilt;

        m_afSpin[i] = s_afSpinSpeed[i] * a_fDeltaTime + m_afSpin[i];
        if (!(g_fTwoPi > m_afSpin[i]))
            m_afSpin[i] -= g_fTwoPi;
        oTilt.Unk7F2932B8(m_afSpin[i]);

        m_afTwist[i] = s_afTwistSpeed[i] * a_fDeltaTime + m_afTwist[i];
        if (!(g_fTwoPi > m_afTwist[i]))
            m_afTwist[i] -= g_fTwoPi;
        oSpin.Unk7F2932B8(m_afTwist[i]);

        TMatrix44 &rRing = m_aRings[i];
        TMatrix44 oRing = Multiply(oHead, oSpin);
        rRing = oRing;
        m_aRings[i].Unk7F293218(g_fHalfPi);
        if (m_apOrbits[i])
            m_apOrbits[i]->m_vUnk10 = m_aRings[i].GetTranslation();

        oRing = Multiply(oHead, oTilt);
        for (TINT j = 0; j < 3; j++) {
            TINT iStar = i * 3 + j;
            if (iStar == 5)
                break;
            TVector4 vPosition(ms_afStarDirections[iStar * 4], ms_afStarDirections[iStar * 4 + 1],
                               ms_afStarDirections[iStar * 4 + 2], ms_afStarDirections[iStar * 4 + 3]);
            vPosition.Multiply(0.4f);
            if (m_iLocatorBone == -1)
                vPosition.y = m_fHeight;
            TMatrix44::TransformVector(vPosition, oRing, vPosition);
            vPosition.w = 1.0f;
            if (m_apStars[iStar])
                m_apStars[iStar]->SetUnk10(vPosition);
        }
    }
}
