// Unit 0x7F1E5D34-0x7F1E69A4: the dizzy stars over a character's head,
// ADizzyStars (include/game/ADizzyStars.h).

#include <new>
// The original's .rodata has TRenderName.h's message and TTextureFactory.h's
// two HAL names after "bad_alloc".
#include "toshi/TTextureFactory.h"
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TRef.h"
#include "toshi/TString8.h"
#include "game/ADizzyStars.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/AAnimationBreakpointParticles.h"

extern const TFLOAT g_fPi __asm__("g_fPi");
extern const TFLOAT g_fHalfPi __asm__("g_fHalfPi");
extern const TFLOAT g_fTwoPi __asm__("g_fTwoPi");

// The pooled "head_stars" and "head_stars_orbit" (game/APooledStrings.cpp).
extern TPString8 g_strHeadStars;
extern TPString8 g_strHeadStarsOrbit;

// The stars' positions in their rings (three, then two), before scaling:
// four floats each. A class member: the original has it before the
// constructor's strings, where GCC 2.95 puts a global (a file-static
// constant would come after the functions' constants).
const TFLOAT ADizzyStars::ms_afStarDirections[5 * 4] = {
    0.0f, 0.0f, 1.0f, 1.0f,
    0.866f, 0.0f, -0.5f, 1.0f,
    -0.866f, 0.0f, -0.5f, 1.0f,
    1.0f, 0.0f, 0.0f, 1.0f,
    -1.0f, 0.0f, 0.0f, 1.0f,
};

// The emitters all instances share and the number of instances showing.
AParticleEmitter *g_pHeadStarsEmitter = TNULL;
AParticleEmitter *g_pHeadStarsOrbitEmitter = TNULL;
TINT g_iNumDizzyStars = 0;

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

ADizzyStars::ADizzyStars(ANTWorldEntity *a_pOwner, TFLOAT a_fHeight)
    : m_pOwner(a_pOwner)
    , m_iShown(0)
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
        TRef<AModelInstance> oModel(static_cast<ANTWorldEntityAnimated *>(m_pOwner)->m_pAnimatable->GetModelRef());
        AModelInstance *pModel = oModel.Get();
        TString8 strName("ch_main_locator", TNULL);
        m_iLocatorBone = pModel->FindBone(strName);
    }
    if (m_iLocatorBone == -1) {
        TRef<AModelInstance> oModel(static_cast<ANTWorldEntityAnimated *>(m_pOwner)->m_pAnimatable->GetModelRef());
        AModelInstance *pModel = oModel.Get();
        TString8 strName("c_head", TNULL);
        m_iHeadBone = pModel->GetBone(strName);
    } else {
        m_iHeadBone = -1;
    }
}

ADizzyStars::~ADizzyStars()
{
    g_iNumDizzyStars = 0;
    g_pHeadStarsOrbitEmitter = TNULL;
    g_pHeadStarsEmitter = TNULL;
}

void ADizzyStars::Start()
{
    m_iShown = 1;
    g_iNumDizzyStars++;
    if (g_pHeadStarsEmitter == TNULL) {
        AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(
            g_strHeadStars, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pSystem) {
            g_pHeadStarsEmitter = pSystem->GetEmitter(g_strHeadStars);
            pSystem = AParticleManager::ms_pSingleton->StartEffect(
                g_strHeadStarsOrbit, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
            if (pSystem) {
                g_pHeadStarsOrbitEmitter = pSystem->GetEmitter(g_strHeadStarsOrbit);
            } else {
                if (g_pHeadStarsEmitter) {
                    g_pHeadStarsEmitter->m_pData->m_pSystem->Kill();
                    g_pHeadStarsEmitter = TNULL;
                }
                g_iNumDizzyStars = 0;
                m_iShown = 0;
                return;
            }
        } else {
            g_iNumDizzyStars = 0;
            m_iShown = 0;
            return;
        }
    }

    for (TINT i = 0; i < 5; i++)
        m_apStars[i] = g_pHeadStarsEmitter->EmitOne();
    for (TINT j = 0; j < 2; j++) {
        m_apOrbits[j] = g_pHeadStarsOrbitEmitter->EmitOne();
        if (m_apOrbits[j]) {
            // The constant is one bit above 0.96f (0x3F75C290).
            m_apOrbits[j]->m_fSize = 0.96000004f;
            m_apOrbits[j]->m_pMatrix = &m_aRings[j];
        }
    }
}

void ADizzyStars::Stop()
{
    m_iShown = 0;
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
    if (--g_iNumDizzyStars == 0) {
        if (g_pHeadStarsEmitter) {
            g_pHeadStarsEmitter->m_pData->m_pSystem->Kill();
            g_pHeadStarsEmitter = TNULL;
        }
        if (g_pHeadStarsOrbitEmitter) {
            g_pHeadStarsOrbitEmitter->m_pData->m_pSystem->Kill();
            g_pHeadStarsOrbitEmitter = TNULL;
        }
    }
}

void ADizzyStars::Update(TFLOAT a_fDeltaTime)
{
    if (m_iShown == 0)
        return;

    TMatrix44 oHead;
    if (m_iLocatorBone == -1) {
        {
            TRef<AModelInstance> oModel(static_cast<ANTWorldEntityAnimated *>(m_pOwner)->m_pAnimatable->GetModelRef());
            oModel->GetBoneMatrix(m_iHeadBone, oHead);
        }
        oHead.RotateZ2(g_fHalfPi);
    } else {
        TRef<AModelInstance> oModel(static_cast<ANTWorldEntityAnimated *>(m_pOwner)->m_pAnimatable->GetModelRef());
        oModel->GetBoneMatrix(m_iLocatorBone, oHead);
    }

    for (TINT i = 0; i < 2; i++) {
        m_afSwing[i] = a_fDeltaTime * ((1.0f - TMath::Abs(m_afSwing[i]) * 4.0f) * 0.8f + 0.2f) * m_afSwingDir[i] +
                       m_afSwing[i];
        TFLOAT fSwing = m_afSwing[i];
        if (fSwing >= 0.25f) {
            m_afSwing[i] = 0.25f - (fSwing - 0.25f);
            m_afSwingDir[i] = -m_afSwingDir[i];
        } else if (fSwing <= -0.25f) {
            m_afSwing[i] = -0.25f - (fSwing + 0.25f);
            m_afSwingDir[i] = -m_afSwingDir[i];
        }

        TMatrix44 oTilt = TMatrix44::IDENTITY;
        if (i == 1)
            oTilt.RotateX2(m_afSwing[i] + s_fRingTilt);
        else
            oTilt.RotateX2(m_afSwing[i]);
        TMatrix44 oSpin = oTilt;

        m_afSpin[i] = s_afSpinSpeed[i] * a_fDeltaTime + m_afSpin[i];
        if (g_fTwoPi <= m_afSpin[i])
            m_afSpin[i] -= g_fTwoPi;
        oTilt.RotateY2(m_afSpin[i]);

        m_afTwist[i] = s_afTwistSpeed[i] * a_fDeltaTime + m_afTwist[i];
        if (g_fTwoPi <= m_afTwist[i])
            m_afTwist[i] -= g_fTwoPi;
        oSpin.RotateY2(m_afTwist[i]);

        m_aRings[i] = Multiply(oHead, oSpin);
        m_aRings[i].RotateX2(g_fHalfPi);
        if (m_apOrbits[i])
            m_apOrbits[i]->m_vPosition = m_aRings[i].GetTranslation();

        TMatrix44 oRing;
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
            oRing.TransformVector(vPosition);
            AParticle *pStar = m_apStars[iStar];
            vPosition.w = 1.0f;
            if (pStar)
                pStar->SetPositionRef(vPosition);
        }
    }
}
