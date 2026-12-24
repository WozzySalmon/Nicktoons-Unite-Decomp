// Unit 0x7F1F8870-0x7F1F9CB0: APowerupEffect (include/game/APowerupEffect.h), the
// effect slots of the special-effect manager: the three orbiting models of the
// damage boost, unlimited power and invulnerability power-ups, and the light
// columns of the health and power pick-ups. The unit owns the .ctors and
// .dtors entries of the "anim_up" string at the end.
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "game/APowerupEffect.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/ANTCharEntity.h"
#include "game/AModelManager.h"

extern const TFLOAT lbl_801984C8 __asm__("lbl_801984C8");
extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");

extern TPString8 g_strDropglowMegahealth;
extern TPString8 g_strMegahealthPickupGround;
extern TPString8 g_strMegapowerPickupGround;
extern TPString8 g_strPlayerDoubleDamage;
extern TPString8 g_strPlayerPickupDamageboost;
extern TPString8 g_strPlayerPickupInvulnerability;
extern TPString8 g_strPlayerPickupMegahealth;
extern TPString8 g_strPlayerPickupMegapower;
extern TPString8 g_strPlayerUnlimitedPower;

// The string at the end of the unit is built when the game starts and nothing
// in the unit reads it.
TPString8Static g_strUnk8012D340 __asm__("lbl_8012D340") = "anim_up";

APowerupEffect::APowerupEffect()
    : m_pOwner(TNULL)
    , m_uiType(0)
{
    m_fSpiralAngle = 0.0f;
    for (TINT i = 0; i < 3; i++)
        m_aoModels[i] = (AModelInstance *)TNULL;
    for (TINT i = 0; i < 1; i++)
        m_apSystems[i] = TNULL;
}

APowerupEffect::~APowerupEffect()
{
    Stop();
}

void APowerupEffect::Start(TINT a_iType, void *a_pUnk)
{
    m_pOwner = (ANTCharEntity *)a_pUnk;
    m_uiType = a_iType;
    switch (a_iType) {
    case 0:
        break;
    case 1: {
        TString8 oName("fx_damageboostorbits", 0);
        CreateOrbitModels(&g_strPlayerDoubleDamage, oName);
        break;
    }
    case 2: {
        TString8 oName("fx_unlimitedpowerorbits", 0);
        CreateOrbitModels(&g_strPlayerUnlimitedPower, oName);
        break;
    }
    case 3: {
        TString8 oName("fx_invulnerabilityorbits", 0);
        CreateOrbitModels(TNULL, oName);
        break;
    }
    case 10: {
        TVector4 oColour(0.87059f, 0.97647f, 0.1490196f, 0.0f);
        CreateEffects(&g_strPlayerPickupMegahealth, &g_strDropglowMegahealth, &oColour, &g_strMegahealthPickupGround, "fx_pickupvolumelighthealth");
        break;
    }
    case 9:
    case 11: {
        TVector4 oColour(0.965f, 0.369f, 1.0f, 0.0f);
        CreateEffects(&g_strPlayerPickupMegapower, &g_strDropglowMegahealth, &oColour, &g_strMegapowerPickupGround, "fx_pickupvolumelightpower");
        break;
    }
    case 4: {
        TVector4 oColour(0.0f, 0.0f, 0.0f, 0.0f);
        CreateEffects(&g_strPlayerPickupMegahealth, TNULL, &oColour, TNULL, TNULL);
        break;
    }
    case 5: {
        TVector4 oColour(0.0f, 0.0f, 0.0f, 0.0f);
        CreateEffects(&g_strPlayerPickupMegahealth, TNULL, &oColour, TNULL, TNULL);
        break;
    }
    case 6: {
        TVector4 oColour(0.0f, 0.0f, 0.0f, 0.0f);
        CreateEffects(&g_strPlayerPickupMegapower, TNULL, &oColour, TNULL, TNULL);
        break;
    }
    case 7: {
        TVector4 oColour(0.0f, 0.0f, 0.0f, 0.0f);
        CreateEffects(&g_strPlayerPickupDamageboost, TNULL, &oColour, TNULL, TNULL);
        break;
    }
    case 8: {
        TVector4 oColour(0.0f, 0.0f, 0.0f, 0.0f);
        CreateEffects(&g_strPlayerPickupInvulnerability, TNULL, &oColour, TNULL, TNULL);
        break;
    }
    }
    m_fTime = 0.0f;
    Update(0.0f);
}

// Whether an effect has its particle (the name is a guess).
static inline TBOOL IsRunning(const AGroundParticle &a_rcEffect)
{
    return a_rcEffect.m_pParticle != TNULL;
}

void APowerupEffect::Update(TFLOAT a_fDeltaTime)
{
    TINT i;
    switch ((TINT)m_uiType) {
    case 0:
        break;
    case 1 ... 3: {
        {
            TMatrix44 oMatrix = TMatrix44::IDENTITY;
            if (m_aoModels[0]) {
                oMatrix.RotateY(m_fTime);
                oMatrix.RotateZ(lbl_801984C8 * 0.16666667f);
                oMatrix.RotateY(m_fTime * 5.0f);
                m_aoModels[0]->SetMatrix(oMatrix);
            }
            if (m_aoModels[1]) {
                oMatrix = TMatrix44::IDENTITY;
                oMatrix.RotateY(-m_fTime);
                oMatrix.RotateZ(-lbl_801984C8 * 0.16666667f);
                oMatrix.RotateY(m_fTime * 5.0f);
                m_aoModels[1]->SetMatrix(oMatrix);
            }
            if (m_aoModels[2]) {
                oMatrix = TMatrix44::IDENTITY;
                oMatrix.RotateY(m_fTime * 5.0f);
                m_aoModels[2]->SetMatrix(oMatrix);
            }
            TVector4 vPosition;
            m_pOwner->GetTargetBonePosition(vPosition);
            vPosition.y -= 0.1f;
            for (i = 0; i < 3; i++) {
                if (m_aoModels[i])
                    m_aoModels[i]->SetPosition(vPosition);
            }
            if (m_apSystems[0])
                m_apSystems[0]->SetPosition(vPosition);
            m_fTime += a_fDeltaTime;
        }
        break;
    }
    case 4 ... 11: {
        if (m_pEmitter == TNULL) {
            Stop();
            return;
        }
        m_pEmitter->m_pData->m_pSystem->m_vPosition = m_pOwner->m_vTranslation;
        TFLOAT fAlpha = 0.0f;
        TFLOAT fSize = 0.0f;
        m_fTime += a_fDeltaTime;
        if (m_fTime > 1.33f) {
            if (m_aoModels[0])
                m_aoModels[0]->SetOpacity(fAlpha);
            if (!m_pEmitter->GetNumParticles())
                Stop();
        } else {
            if (m_fTime < 1.0f) {
                TFLOAT fTarget = lbl_801984D0 * 3.0f * m_fTime;
                TFLOAT fStep = lbl_801984D0 * 0.05f;
                TINT iCount = (TINT)((fTarget - m_fSpiralAngle) / fStep);
                TFLOAT fScale = 1.0f / (18.0f * lbl_801984C8 * lbl_801984C8);
                for (TINT j = 0; j < iCount; j++) {
                    AParticle *pParticle1 = m_pEmitter->EmitOne();
                    AParticle *pParticle2 = m_pEmitter->EmitOne();
                    TFLOAT fAngle = m_fSpiralAngle;
                    TFLOAT fDrop = fAngle * fAngle * fScale;
                    TFLOAT fSin;
                    TFLOAT fCos;
                    TMath::SinCos(fAngle, fSin, fCos);
                    if (pParticle1) {
                        pParticle1->SetPositionRef(TVector4::VEC_POSX * (fCos * 0.4f) + TVector4::VEC_POSZ * (fSin * 0.4f)
                                             + TVector4::VEC_NEGY * fDrop);
                    }
                    if (pParticle2) {
                        pParticle2->SetPositionRef(TVector4::VEC_POSX * (-fCos * 0.3f) + TVector4::VEC_POSZ * (-fSin * 0.3f)
                                             + TVector4::VEC_NEGY * fDrop);
                    }
                    m_fSpiralAngle += fStep;
                }
            }
            if (m_fTime <= 0.25f) {
                fAlpha = 1.0f;
                fSize = m_fTime * 7.5757575f;
            } else if (m_fTime <= 0.33f) {
                fAlpha = 1.0f - (m_fTime - 0.25f) * 0.9259259f;
                fSize = m_fTime * 7.5757575f;
            } else {
                fAlpha = 1.0f - (m_fTime - 0.25f) * 0.9259259f;
                fSize = 2.5f - (m_fTime - 0.33f);
            }
        }
        if (IsRunning(m_aoEffects[0])) {
            m_aoEffects[0].UpdateAt(m_pOwner->m_vTranslation, a_fDeltaTime);
            m_aoEffects[0].SetAlpha(fAlpha);
        }
        if (IsRunning(m_aoEffects[1])) {
            m_aoEffects[1].UpdateAt(m_pOwner->m_vTranslation, a_fDeltaTime);
            m_aoEffects[1].SetAlpha(fAlpha);
        }
        if (m_aoModels[0]) {
            if (fSize > 0.0f)
                m_aoModels[0]->m_vScale = TVector4(1.0f, fSize, 1.0f, 1.0f);
            else
                fAlpha = 0.0f;
            m_aoModels[0]->SetOpacity(fAlpha);
            if (m_pParticle)
                m_aoModels[0]->SetPosition(m_pParticle->m_vPosition);
            else
                m_aoModels[0]->SetPosition(m_pOwner->m_vTranslation);
        }
        break;
    }
    }
}
void APowerupEffect::Stop()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_aoModels[i]) {
            AModelInstance *pModel = m_aoModels[i].Get();
            m_aoModels[i] = (AModelInstance *)TNULL;
            AModelManager::ms_pUnk801958A0->DestroyInstance(pModel);
        }
    }
    AGroundParticle *pEffect = &m_aoEffects[0];
    for (TINT i = 0; i < 2; i++, pEffect++) {
        TBOOL bEffect = (pEffect->m_pParticle != 0) ? TTRUE : TFALSE;
        if (bEffect == 1)
            pEffect->ReleaseParticle();
    }
    switch ((TINT)m_uiType) {
    case 4 ... 11:
        if (m_pEmitter != TNULL) {
            m_pEmitter->m_pData->m_iEndTrail = 1;
            m_pEmitter = TNULL;
        }
        break;
    default:
        for (TINT i = 0; i < 1; i++) {
            if (m_apSystems[i] != TNULL) {
                m_apSystems[i]->StopEmitting(0, 1);
                m_apSystems[i] = TNULL;
            }
        }
        break;
    }
    m_uiType = 0;
}

void APowerupEffect::CreateOrbitModels(const TPString8 *a_pName, const TString8 &a_rModel)
{
    if (a_pName != TNULL)
        m_apSystems[0] = AParticleManager::ms_pSingleton->StartEffect(*a_pName, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
    else
        m_apSystems[0] = TNULL;
    if (!a_rModel.IsEmpty()) {
        for (TINT i = 0; i < 3; i++) {
            m_aoModels[i] = AModelManager::ms_pUnk801958A0->CreateInstance(a_rModel);
            m_aoModels[i]->SetVisible(1);
            m_aoModels[i]->SetBlendModeAlpha();
        }
    } else {
        for (TINT i = 0; i < 3; i++)
            m_aoModels[i] = TNULL;
    }
}

void APowerupEffect::CreateEffects(const TPString8 *a_pName1, const TPString8 *a_pName2, const TVector4 *a_pColour,
                               const TPString8 *a_pName3, const TCHAR *a_szModel)
{
    AParticle *pParticle;
    AGroundParticle *pEffect;
    AParticleEmitter *pEmitter = TNULL;
    if (a_pName1 != TNULL) {
        AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(*a_pName1, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pSystem)
            m_pEmitter = pSystem->GetEmitter(*a_pName1);
    }
    if (a_pName2 != TNULL) {
        AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(*a_pName2, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pSystem)
            pEmitter = pSystem->GetEmitter(*a_pName2);
        if (pEmitter) {
            pEffect = &m_aoEffects[0];
            pParticle = pEmitter->EmitOne();
            pEmitter->m_pData->m_iEndTrail = 1;
            pEffect->Init(5.0f, 0.0f, *a_pColour);
            if (pParticle)
                pEffect->SetParticle(pParticle);
            m_pParticle = pParticle;
        }
    }
    pEmitter = TNULL;
    if (a_pName3 != TNULL) {
        AParticleSystemGeneric *pSystem = AParticleManager::ms_pSingleton->StartEffect(*a_pName3, TVector4::VEC_ZERO, TVector4::VEC_NEGY, TTRUE);
        if (pSystem)
            pEmitter = pSystem->GetEmitter(*a_pName3);
        if (pEmitter) {
            pEffect = &m_aoEffects[1];
            pParticle = pEmitter->EmitOne();
            pEmitter->m_pData->m_iEndTrail = 1;
            TVector4 oWhite(1.0f, 1.0f, 1.0f, 0.0f);
            pEffect->Init(5.0f, 0.0f, oWhite);
            if (pParticle)
                pEffect->SetParticle(pParticle);
        }
    }
    if (a_szModel != TNULL) {
        m_aoModels[0] = AModelManager::ms_pUnk801958A0->CreateInstance(TString8(a_szModel, 0));
        m_aoModels[0]->SetVisible(1);
        m_aoModels[0]->SetBlendModeAlpha();
    }
    m_fSpiralAngle = 0.0f;
}
