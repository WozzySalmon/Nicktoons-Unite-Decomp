// Unit 0x7F1A2F4C-0x7F1A3D20 (was game/Unk7F1A2F4C.cpp): AFairy
// (include/game/AFairy.h).

#include <new>
// Nothing here uses these, but the original's .rodata has their strings
// after "bad_alloc" (TRenderName.h's message and the two HAL names).
#include "toshi/TTextureFactory.h"
#include "game/AFairy.h"
#include "game/AAnimatableObject.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AWeaponGhostPhaseableImpl.h"
#include "game/AWeaponWaterSprayImpl.h"
#include "game/AParticle.h"
#include "game/ARandom.h"
#include "game/ANickToonsWorldState.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F069E78.h"
#include "toshi/TPString8Static.h"
#include "toshi/TString8.h"

extern TPString8 lbl_80196F60 __asm__("lbl_80196F60");
extern TPString8 lbl_801971B4 __asm__("lbl_801971B4");
extern TPString8 lbl_80197258 __asm__("lbl_80197258");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

TFLOAT Unk7F312518(TFLOAT a_fValue) __asm__("fn_7F312518");
void Unk7F0210AC(AAnimatableObject *a_pAnim) __asm__("fn_7F0210AC");

TDEFINE_CLASS(AFairy, AWorldPropAnimated, 0x10000, 16);

static TPString8Static s_strAnimDestAFairy = "anim_dest";

// The animation set is counted while the named animation is stopped.
static inline void StopAnimation(ANamedAnimationSet *a_pSet, TUnk7F022F6C *a_pAnimation)
{
    TRef<ANamedAnimationSet> oSet(a_pSet);
    oSet->Unk7F023B6C(a_pAnimation);
}

AFairy::AFairy()
    : m_iUnk170(1), m_pAnim174(TNULL), m_pUnk178(TNULL), m_iUnk17C(-1),
      m_fUnk180(0.0f), m_fUnk184(0.0f), m_pUnk188(TNULL)
{
    Unk7F08461C(1);
}

AFairy::~AFairy()
{
    if (m_pAnim174) {
        StopAnimation(m_pAnimD0->m_oUnk18.m_pNamedAnimationSet, m_pAnim174);
        if (m_pAnim174)
            delete m_pAnim174;
    }

    if (m_pUnk178) {
        AModelInstance *pModel = m_pUnk178;
        m_pUnk178 = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }

    if (m_pUnk188) {
        m_pUnk188->m_pUnkC->m_pUnk0->Unk7F22CF48Ex(0, 1);
        m_pUnk188 = TNULL;
    }

    Unk7F08461C(0);
    TUnk7F13ED24::Unk7F13F230(this);
    Unk7F0823C4(TFALSE);
}

void AFairy::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        TString8 oBone("c_spine");
        m_iUnk17C = oModel->Unk7F05C1C0(oBone);
    }

    if (!m_pUnk178) {
        AModelInstance *pNew;
        {
            TString8 oName("fx_fairyglow");
            pNew = lbl_801958A0->Unk7F05F25C(oName);
        }
        m_pUnk178 = pNew;
        m_pUnk178->Unk7F05C010(0);
        m_pUnk178->Unk7F05BBDC(TMatrix44::IDENTITY);
        m_pUnk178->Unk7F05CBEC();
        m_pUnk178->m_uiUnk14 |= 0x10;
    }

    m_pAnim174 = Unk7F13E2C0(s_strAnimDestAFairy.m_oString, 0, 1.0f);
}

void AFairy::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    TFLOAT fOne = 1.0f;
    TFLOAT fHalf;

    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    m_fUnk180 += a_fDeltaTime;
    if (m_pUnk178) {
        TFLOAT fSin = Unk7F312518((m_fUnk180 + a_fDeltaTime) * (lbl_801984D0 * fOne));
        fHalf = 0.5f;
        TFLOAT fValue = (fSin + fHalf) * fOne;
        m_pUnk178->Unk7F05C5A0((fHalf - fValue) * fOne + 0.8f);
        m_pUnk178->m_vUnk20.Set(fValue * 0.2f + fHalf, fValue * 0.2f + fHalf, fValue * 0.2f + fHalf, fHalf);
    }

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        TMatrix44 oMatrix;
        oModel->Unk7F05C25C(m_iUnk17C, oMatrix);
    }

    if (m_iUnk170 == 0 && Unk7F1A3B84(a_fDeltaTime)) {
        if (m_pUnk178)
            m_pUnk178->Unk7F05C010(0);
        Unk7F08461C(0);
        TUnk7F13ED24::Unk7F13F230(this);
        Unk7F0823C4(TFALSE);

        TVector4 oPosition;
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_80196F60, oPosition, TVector4::VEC_NEGY, 1);
        TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(lbl_801971B4, oPosition, TVector4::VEC_NEGY, 1);
        ASoundManager::ms_pSingleton->Unk7F03CE84(0xA8, oPosition.AsVector3(), 1.0f);

        if (m_pUnk188) {
            m_pUnk188->m_pUnkC->m_pUnk0->Unk7F22CF48Ex(0, 1);
            m_pUnk188 = TNULL;
        }
    }

    if (m_pUnk188) {
        m_fUnk184 += a_fDeltaTime;
        if (!(m_fUnk184 <= 0.05f)) {
            m_fUnk184 = 1.5f;
            TRandom *pRandom = &ARandom::GetSingleton()->m_oRandom;
            AParticle *pParticle = m_pUnk188->Unk7F233D80();
            if (pParticle) {
                TVector4 oDirection(2.0f * pRandom->GetFloat() + 1.0f,
                                     2.0f * pRandom->GetFloat() + 1.0f,
                                     2.0f * pRandom->GetFloat() + 1.0f, fHalf);
                oDirection.Normalise();
                TVector4 oScaled = oDirection * 1.0f;
                TVector4 oPosition;
                pParticle->m_vUnk10 = oPosition + oScaled;
            }
        }
    }
}

void AFairy::Unk7F083C50()
{
    AWorldPropAnimated::Unk7F083C50();

    if (m_pUnk178) {
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
            oModel->Unk7F05C25C(m_iUnk17C, oMatrix);
        }
        TVector4 oVector;
        m_pUnk178->Unk7F05BEC0(oVector);
        m_pUnk178->Unk7F05C010(1);
        m_pUnk178->Unk7F05D8B4();
    }
}

void AFairy::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    if (m_iUnk170 == 1 && a_iUnk == 0x8E) {
        m_iUnk170 = 0;
        Unk7F0210AC(m_pAnimD0);
        m_pAnimD0->PlayAnimation(s_strAnimDestAFairy.m_oString);
    }
}

void AFairy::Unk7F082814(TBOOL a_bOn)
{
    ANTWorldEntity::Unk7F082814(a_bOn);

    if (a_bOn == 1) {
        if (!m_pUnk188) {
            void *pEffect = TUnk7F21D4E8::ms_pSingleton->Unk7F21D4E8(
                lbl_80197258, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
            if (pEffect) {
                m_pUnk188 = ((TUnk7F22CE88Obj *)pEffect)->Unk7F22CE88Ex(lbl_80197258);
            }
        }
    } else {
        if (m_pUnk188) {
            m_pUnk188->m_pUnkC->m_pUnk0->Unk7F22CF48Ex(0, 1);
            m_pUnk188 = TNULL;
        }
    }
}

TBOOL AFairy::Unk7F08469C()
{
    return m_iUnk170;
}

TBOOL AFairy::Unk7F1A3B84(TFLOAT a_fDeltaTime)
{
    if (m_pAnimD0->Unk7F020E64(s_strAnimDestAFairy.m_oString)) {
        TFLOAT fStart = m_pAnimD0->Unk7F020F20(s_strAnimDestAFairy.m_oString);
        TFLOAT fEnd = m_pAnimD0->Unk7F020F98(s_strAnimDestAFairy.m_oString);
        return (fStart + a_fDeltaTime) >= fEnd;
    }
    return TFALSE;
}
