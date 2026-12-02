// Unit 0x7F128C9C-0x7F129738 (was game/Unk7F128C9C.cpp): APropCrockerValve
// (include/game/APropCrockerValve.h). The prop raises Crocker's shield when a
// player is near it.
#include <new>
// The original's .rodata has TRenderName's two strings and the two HAL
// names after "bad_alloc", so the file includes TTextureFactory.h.
#include "toshi/TTextureFactory.h"
#include "game/APropCrockerValve.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk80195DB8.h"
#include "game/APlayerEntity.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"

extern TPString8 lbl_80196F14;
extern TPString8 lbl_80196F18;
extern const TFLOAT lbl_801984D0;
// A static vector of AWorldPropAnimated's unit (0x8012A6D0).
extern TVector4 lbl_8012A6D0;

// Free functions in units that are still the original's code.
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

TDEFINE_CLASS(APropCrockerValve, ANTWorldEntityAnimated, 0x10000, 16);

// The pooled name passed to AWorldPropAnimated (at 0x8012A294).
static TPString8Static s_strAPropCrockerValveTTGenerator = "TT_Generator";


APropCrockerValve::APropCrockerValve()
    : AWorldPropAnimated(s_strAPropCrockerValveTTGenerator.m_oString)
{
    m_fUnk174 = 0.0f;
    m_fUnk184 = 0.0f;
    m_pUnk170 = TNULL;
    m_iUnk178 = 0;
    m_iUnk17C = 0;
    m_iUnk180 = 0;
    m_pUnk170 = new AShieldCalamitousCrocker(this, TVector4(0.0f, -2.0f, 0.0f, 1.0f));
    m_pUnk170->Unk7F1ECAC4();
    Unk7F08461C(1);
}

APropCrockerValve::~APropCrockerValve()
{
    delete m_pUnk170;
}

void APropCrockerValve::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    TVector4 *pTranslation = &m_vTranslation;
    AWorldPropAnimated::Unk7F083FF4(a_rcTransform);
    TVector4 v = *pTranslation + (TVector4::VEC_NEGY * Unk7F084640()->y);
    m_pUnk20->m_vUnk10 = v;
}

void APropCrockerValve::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    ANTWorldEntityAnimated::Unk7F082B5C(a_fDeltaTime);
    if (m_iUnk178 == 1)
        return;

    m_pUnk170->Unk7F082B5C(a_fDeltaTime);
    if (Unk7F08470C() != 0 && m_iUnk180 == 0) {
        TBOOL bNear = TFALSE;
        for (TINT i = 0; i < 4; i++) {
            APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
            if (pPlayer != TNULL && pPlayer->Unk7F080388() == 1) {
                TUnk8019599CInner *pInner = TUnk8019599C::ms_pSingleton->m_pUnk20;
                TVector4 *pTranslation = &m_vTranslation;
                TFLOAT fX = m_vTranslation.x - pPlayer->m_vTranslation.x;
                TFLOAT fZ = pTranslation->z - pPlayer->m_vTranslation.z;
                if (pInner->m_fUnkA8 >= fX * fX + fZ * fZ) {
                    bNear = TTRUE;
                    break;
                }
            }
        }

        if (bNear == TTRUE) {
            m_fUnk184 += a_fDeltaTime;
            TFLOAT fValue = (1.0f - Unk7F312390(m_fUnk184 * lbl_801984D0)) * 0.5f;
            TVector4 v = lbl_8012A6D0 * fValue;
            TRef<AModelInstance> oModel;
            oModel = m_pAnimD0->GetModelInstance();
            oModel->m_vUnk50 = v;
        } else {
            if (m_fUnk184 == 0.0f)
                return;
            m_fUnk184 += a_fDeltaTime;
            TFLOAT fValue = (1.0f - Unk7F312390(m_fUnk184 * lbl_801984D0)) * 0.5f;
            if (!(fValue > 0.1f)) {
                m_fUnk184 = 0.0f;
                return;
            }
            TVector4 v = lbl_8012A6D0 * fValue;
            TRef<AModelInstance> oModel;
            oModel = m_pAnimD0->GetModelInstance();
            oModel->m_vUnk50 = v;
        }
    } else {
        TRef<AModelInstance> oModel;
            oModel = m_pAnimD0->GetModelInstance();
        oModel->m_vUnk50 = TVector4::VEC_ZERO;
    }
}

void APropCrockerValve::Unk7F083C50()
{
    if (m_pUnk170 != TNULL)
        m_pUnk170->Unk7F083C50();
}

void APropCrockerValve::Unk7F129380(TBOOL a_bUnk)
{
    TINT iUnk178 = m_iUnk178;
    if (iUnk178 == 0) {
        if (a_bUnk != 0) {
            if (m_pUnk170->Unk7F1ED4DC() == 0)
                m_pUnk170->Unk7F1ECAC4();
            m_iUnk17C = iUnk178;
            if (m_iUnk180 == 1 && m_pUnk38 != TNULL) {
                TBOOL bValid = (m_pUnk38->m_iUnk230 != -1);
                if (bValid)
                    m_pUnk38->Unk7F1FD024();
            }
            m_pUnk38 = TNULL;
        } else {
            if (m_pUnk170->Unk7F1ED4DC() != 0)
                m_pUnk170->Unk7F1ECBF8();
            m_iUnk17C = 1;
        }
    }
}

void APropCrockerValve::Unk7F084718()
{
    if (m_pUnk170->Unk7F1ED4DC() == 1 || m_iUnk178 == 1) {
        m_pUnk38 = TNULL;
        return;
    }

    TUnk80195DB8 *pMgr = TUnk80195DB8::ms_pSingleton;
    TVector4 vUnk = Unk7F0847A8();
    {
        TString8 strExplosion("fx_ddaytrooperexplosion");
        TString8 strExplosionAdd("fx_ddaytrooperexplosionadd");
        TVector4 vColour(0.992156982421875f, 0.5568600296974182f, 0.2980389893054962f, 1.0f);
        pMgr->Unk7F1FF90C(
            vUnk, lbl_80196F18, lbl_80196F14, strExplosion, strExplosionAdd,
            0, vColour, 1, 0.75f);
    }

    m_fUnk174 = 0.0f;
    m_iUnk178 = 1;
    m_pAnimD0->Unk7F021188(0);
    m_iUnk17C = 0;
    Unk7F0823C4(0);
}

