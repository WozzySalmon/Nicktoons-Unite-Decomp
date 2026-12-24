// Unit 0x7F1D9EBC-0x7F1DA5E4: APhaseGlow, a glow (include/game/AShadowManager.h).
// Split from the old game/AShadowManager.cpp, which held this file and its
// neighbours: each had its own "bad_alloc" in .rodata.
#include <new>
// The original's .rodata has this header's "" and "[ERROR] %s is to long..."
// right after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TPString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AGameplayData.h"
#include "game/AModelManager.h"
#include "toshi/TMatrix44.h"
#include "toshi/TMath.h"
#include "game/ARandom.h"
#include "game/APlayerManager.h"
#include "game/ABossData.h"
#include "game/AShadowManager.h"
#include "game/AWalkerGrabBeam.h"
#include "game/ANTCharEntity.h"
#include "game/AWalker.h"
#include "game/AWalkerSchedule.h"
#include "game/AEnemy.h"
#include "game/APlayerEntity.h"
#include "game/AShield.h"
#include "game/ACollisionManager2.h"
#include "game/ACollisionHitView.h"

extern T2GlobalAllocator g_oGlobalAllocator;
extern TPString8 g_strFlashPickupCommon __asm__("g_strFlashPickupCommon");
extern TPString8 g_strFlashPickupHealth __asm__("g_strFlashPickupHealth");
extern TPString8 g_strFlashPickupMisc __asm__("g_strFlashPickupMisc");
extern TPString8 g_strFlashPickupPower __asm__("g_strFlashPickupPower");
extern TPString8 g_strFlashPickupToken __asm__("g_strFlashPickupToken");
extern AGameplayData *g_pGameplayData __asm__("g_pGameplayData");
extern const TFLOAT lbl_8009AC5C;
extern TPString8 g_strLaserExplosion __asm__("g_strLaserExplosion");
extern TPString8 g_strPlanktonLaserBubbles __asm__("g_strPlanktonLaserBubbles");
extern TPString8 g_strPlanktonLaserExplosion __asm__("g_strPlanktonLaserExplosion");
extern TPString8 g_strPlanktonLaserFlash __asm__("g_strPlanktonLaserFlash");
extern TPString8 g_strPlanktonLaserGround __asm__("g_strPlanktonLaserGround");
extern TPString8 g_strSelection __asm__("g_strSelection");
extern AModelManager *g_pModelManager __asm__("g_pModelManager");
void SetMaterialFlag8(AModelInstance *a_pModel) __asm__("SetMaterialFlag8__14AModelInstance");
extern const TFLOAT g_fTwoPi;
extern const TFLOAT g_fPi;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");
extern const TFLOAT g_fHalfPi;

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

APhaseGlow::APhaseGlow()
    : m_iKey(0)
    , m_fTimer(0.0f)
    , m_oKeys1(0.5f)
    , m_oKeys2(0.0f)
    , m_oKeys3(1.0f)
    , m_oKeys4(0.0f)
{
    {
        AModelManager *pManager = g_pModelManager;
        TString8 oName("fx_phaseglow", 0);
        m_apModels[0] = pManager->CreateInstance(oName);
    }
    {
        AModelManager *pManager = g_pModelManager;
        TString8 oName("fx_phaseglowadd", 0);
        m_apModels[1] = pManager->CreateInstance(oName);
    }
    for (TINT i = 0; i < 2; i++) {
        m_apModels[i]->SetMatrix(TMatrix44::IDENTITY);
        m_apModels[i]->m_iFlags |= 0x10;
        m_apModels[i]->SetBlendModeAlpha();
        m_apModels[i]->SetFXMaterialFlag(1);
        m_apModels[i]->SetVisible(0);
        SetMaterialFlag8(m_apModels[i]);
    }
    m_oKeys1.AddKey(30.3f, 2.5f);
    m_oKeys1.AddKey(-7.58f, 0.5f);
    m_oKeys1.AddKey(-2.94f, 0.0f);
    m_oKeys2.AddKey(1.52f, 0.1f);
    m_oKeys2.AddKey(7.2f, 2.0f);
    m_oKeys2.AddKey(5.88f, 3.0f);
    m_oKeys3.AddKey(2.72f, 1.5f);
    m_oKeys3.AddKey(-4.0f, 0.5f);
    m_oKeys4.AddKey(5.38f, 0.99f);
    m_oKeys4.AddKey(0.125f, 1.0f);
    m_oKeys4.AddKey(-5.88f, 0.0f);
}

APhaseGlow::~APhaseGlow()
{
    for (TINT i = 0; i < 2; i++) {
        g_pModelManager->DestroyInstance(m_apModels[i]);
        m_apModels[i] = TNULL;
    }
}

void APhaseGlow::Start(TINT a_iKey)
{
    AKeyframedValue *pFirst = &m_oKeys1;
    m_iKey = a_iKey;
    m_fTimer = 0.5f;
    pFirst->Reset();
    AKeyframedValue *pSecond = &m_oKeys2;
    pSecond->Reset();
    m_oKeys3.Reset();
    m_oKeys4.Reset();
    TVector4 vColour;
    GetTargetBonePosition(a_iKey, &vColour);
    m_apModels[0]->SetPosition(vColour);
    m_apModels[0]->SetOpacity(1.0f);
    TFLOAT fFirst = pFirst->m_fValue;
    TMath::Clip(fFirst, 0.001f, 3.0f);
    TFLOAT fSecond = pSecond->m_fValue;
    TMath::Clip(fSecond, 0.001f, 3.0f);
    TVector4 vScale(fFirst, 1.0f, fSecond, 1.0f);
    m_apModels[0]->SetScale(vScale);
    m_apModels[0]->SetVisible(1);
    m_apModels[1]->SetVisible(0);
}

void APhaseGlow::Restart()
{
    m_fTimer = 0.5f;
    m_oKeys1.Reset();
    m_oKeys2.Reset();
    m_oKeys3.Reset();
    m_oKeys4.Reset();
    m_apModels[1]->SetVisible(0);
}

// Runs the glow down by a_fDeltaTime: the first model follows the first two
// curves and fades out over the last 0.225 seconds; the second shows 0.066
// seconds in (the timer starts at 0.5) and follows the last two curves.
// Returns TFALSE once the glow has run out.
TBOOL APhaseGlow::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT fOld = m_fTimer;
    if (fOld <= 0.0f) {
        return TFALSE;
    }
    m_fTimer = fOld - a_fDeltaTime;
    if (m_fTimer <= 0.0f) {
        m_apModels[0]->SetVisible(0);
        m_apModels[1]->SetVisible(0);
        return TFALSE;
    }
    AKeyframedValue *pFirst = &m_oKeys1;
    pFirst->Update(a_fDeltaTime);
    TFLOAT fFirst = pFirst->m_fValue;
    TMath::Clip(fFirst, 0.001f, 3.0f);
    AKeyframedValue *pSecond = &m_oKeys2;
    pSecond->Update(a_fDeltaTime);
    TFLOAT fSecond = pSecond->m_fValue;
    TMath::Clip(fSecond, 0.001f, 3.0f);
    TVector4 vScale;
    vScale.Set(fFirst, 1.0f, fSecond, 1.0f);
    m_apModels[0]->m_vScale = vScale;
    TFLOAT fAlpha = 1.0f;
    if (m_fTimer < 0.225f) {
        fAlpha = m_fTimer * (1.0f / 0.225f);
    }
    m_apModels[0]->SetOpacity(fAlpha);
    if (m_fTimer <= 0.5f - 0.066f) {
        if (fOld > 0.5f - 0.066f) {
            m_apModels[1]->SetVisible(1);
        }
        AKeyframedValue *pThird = &m_oKeys3;
        AKeyframedValue *pFourth = &m_oKeys4;
        pThird->Update(a_fDeltaTime);
        TFLOAT fThird = pThird->m_fValue;
        TMath::Clip(fThird, 0.5f, 1.5f);
        vScale.Set(fThird, 0.9f, fThird, 1.0f);
        m_apModels[1]->m_vScale = vScale;
        pFourth->Update(a_fDeltaTime);
        TFLOAT fFourth = pFourth->m_fValue;
        TMath::Clip(fFourth, 0.0f, 1.0f);
        m_apModels[1]->SetOpacity(fFourth);
    }
    return TTRUE;
}

void APhaseGlow::UpdateBillboards()
{
    if (m_fTimer > 0.0f) {
        TVector4 vColour;
        GetTargetBonePosition(m_iKey, &vColour);
        for (TINT i = 0; i < 2; i++) {
            m_apModels[i]->SetPosition(vColour);
            m_apModels[i]->UpdateBillboard();
        }
    }
}
