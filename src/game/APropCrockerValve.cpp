// Unit 0x7F128C9C-0x7F129738 (was game/Unk7F128C9C.cpp): APropCrockerValve
// (include/game/APropCrockerValve.h). The prop raises Crocker's shield when a
// player is near it.
#include <new>
// The original's .rodata has the "[ERROR]" text 4-aligned after "bad_alloc"
// (TSkeleton.h first), then the two HAL names (TTextureFactory.h).
#include "toshi/TSkeleton.h"
#include "toshi/TTextureFactory.h"
#include "game/APropCrockerValve.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AAnimatableObject.h"
#include "game/AGameplayData.h"
#include "game/APlayerManager.h"
#include "game/AExplosionManager.h"
#include "game/APlayerEntity.h"
#include "toshi/TPString8Static.h"
#include "toshi/TRef.h"

extern TPString8 g_strDdtrooperExplodeDark;
extern TPString8 g_strDdtrooperExplodeLight;
extern const TFLOAT g_fTwoPi;
// A static vector of AWorldPropAnimated's unit (0x8012A6D0).
extern TVector4 g_vPropPulseColour;

// Free functions in units that are still the original's code.
TFLOAT Unk7F312390(TFLOAT a_fValue) __asm__("fn_7F312390");

TDEFINE_CLASS(APropCrockerValve, ANTWorldEntityAnimated, 0x10000, 16);

// The pooled name passed to AWorldPropAnimated (at 0x8012A294).
static TPString8Static s_strAPropCrockerValveTTGenerator = "TT_Generator";


APropCrockerValve::APropCrockerValve()
    : AWorldPropAnimated(s_strAPropCrockerValveTTGenerator.m_oString)
{
    m_fUnk174 = 0.0f;
    m_fChargeAngle = 0.0f;
    m_pValveShield = TNULL;
    m_iOpened = 0;
    m_iCanFreeze = 0;
    m_iFrozen = 0;
    m_pValveShield = new AShieldCalamitousCrocker(this, TVector4(0.0f, -2.0f, 0.0f, 1.0f));
    m_pValveShield->Raise();
    SetVisible(1);
}

APropCrockerValve::~APropCrockerValve()
{
    delete m_pValveShield;
}

void APropCrockerValve::SetMatrix(const TMatrix44 &a_rcTransform)
{
    TVector4 *pTranslation = &m_vTranslation;
    AWorldPropAnimated::SetMatrix(a_rcTransform);
    TVector4 v = *pTranslation + (TVector4::VEC_NEGY * GetHalfSize()->y);
    m_pCollision->m_vCentre = v;
}

void APropCrockerValve::Tick(TFLOAT a_fDeltaTime)
{
    ANTWorldEntityAnimated::Tick(a_fDeltaTime);
    if (m_iOpened == 1)
        return;

    m_pValveShield->Tick(a_fDeltaTime);
    if (CanBeFrozen() != 0 && m_iFrozen == 0) {
        TBOOL bNear = TFALSE;
        for (TINT i = 0; i < 4; i++) {
            APlayerEntity *pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
            if (pPlayer != TNULL && pPlayer->IsPlayerControlled() == 1) {
                AGeneralTuning *pInner = AGameplayData::ms_pSingleton->m_pGeneral;
                TVector4 *pTranslation = &m_vTranslation;
                TFLOAT fX = m_vTranslation.x - pPlayer->m_vTranslation.x;
                TFLOAT fZ = pTranslation->z - pPlayer->m_vTranslation.z;
                if (pInner->m_fPlayerNearDistanceSq >= fX * fX + fZ * fZ) {
                    bNear = TTRUE;
                    break;
                }
            }
        }

        if (bNear == TTRUE) {
            m_fChargeAngle += a_fDeltaTime;
            TFLOAT fValue = (1.0f - Unk7F312390(m_fChargeAngle * g_fTwoPi)) * 0.5f;
            TVector4 v = g_vPropPulseColour * fValue;
            m_pAnimD0->GetModelRef()->m_vHitColour = v;
            return;
        }
        if (m_fChargeAngle != 0.0f) {
            m_fChargeAngle += a_fDeltaTime;
            TFLOAT fValue = (1.0f - Unk7F312390(m_fChargeAngle * g_fTwoPi)) * 0.5f;
            if (fValue <= 0.1f) {
                m_fChargeAngle = 0.0f;
                return;
            }
            TVector4 v = g_vPropPulseColour * fValue;
            m_pAnimD0->GetModelRef()->m_vHitColour = v;
            return;
        }
    }
    m_pAnimD0->GetModelRef()->m_vHitColour = TVector4::VEC_ZERO;
}

void APropCrockerValve::PreRenderUpdate()
{
    if (m_pValveShield != TNULL)
        m_pValveShield->PreRenderUpdate();
}

void APropCrockerValve::SetShielded(TBOOL a_bUnk)
{
    TINT iUnk178 = m_iOpened;
    if (iUnk178 == 0) {
        if (a_bUnk != 0) {
            if (m_pValveShield->IsUp() == 0)
                m_pValveShield->Raise();
            m_iCanFreeze = iUnk178;
            if (m_iFrozen == 1 && m_pIceCube != TNULL) {
                TBOOL bValid = (m_pIceCube->m_iPhase != -1);
                if (bValid)
                    m_pIceCube->Explode();
            }
            m_pIceCube = TNULL;
        } else {
            if (m_pValveShield->IsUp() != 0)
                m_pValveShield->Lower();
            m_iCanFreeze = 1;
        }
    }
}

void APropCrockerValve::OnIceCubeBroken()
{
    if (m_pValveShield->IsUp() == 1 || m_iOpened == 1) {
        m_pIceCube = TNULL;
        return;
    }

    AExplosionManager *pMgr = AExplosionManager::ms_pSingleton;
    TVector4 vUnk = GetCentre();
    {
        TString8 strExplosion("fx_ddaytrooperexplosion");
        TString8 strExplosionAdd("fx_ddaytrooperexplosionadd");
        TVector4 vColour(0.992156982421875f, 0.5568600296974182f, 0.2980389893054962f, 1.0f);
        pMgr->StartExplosion(
            vUnk, g_strDdtrooperExplodeLight, g_strDdtrooperExplodeDark, strExplosion, strExplosionAdd,
            0, vColour, 1, 0.75f);
    }

    m_fUnk174 = 0.0f;
    m_iOpened = 1;
    m_pAnimD0->SetVisible(0);
    m_iCanFreeze = 0;
    SetInHash(0);
}

// Stands for a member the original linker stripped: its -1.0f constant
// follows OnIceCubeBroken's in this unit's .rodata.
TSTRIPPED TFLOAT APropCrockerValve::UnkStripped() { return -1.0f; }
