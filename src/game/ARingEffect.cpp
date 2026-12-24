// Unit 0x7F1DA5E4-0x7F1DAB10: ARingEffect, a ring (include/game/AShadowManager.h).
// Split from the old game/AShadowManager.cpp, which held this file and its
// neighbours: each had its own "bad_alloc" in .rodata.
#include <new>
// The original's .rodata has this header's "[ERROR] %s is to long..." and
// its two HAL class names right after "bad_alloc".
#include "toshi/TTextureFactory.h"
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

extern T2GlobalAllocator lbl_80197624;
extern TPString8 g_strFlashPickupCommon __asm__("g_strFlashPickupCommon");
extern TPString8 g_strFlashPickupHealth __asm__("g_strFlashPickupHealth");
extern TPString8 g_strFlashPickupMisc __asm__("g_strFlashPickupMisc");
extern TPString8 g_strFlashPickupPower __asm__("g_strFlashPickupPower");
extern TPString8 g_strFlashPickupToken __asm__("g_strFlashPickupToken");
extern AGameplayData *lbl_8019599C __asm__("lbl_8019599C");
extern const TFLOAT lbl_8009AC5C;
extern TPString8 g_strLaserExplosion __asm__("g_strLaserExplosion");
extern TPString8 g_strPlanktonLaserBubbles __asm__("g_strPlanktonLaserBubbles");
extern TPString8 g_strPlanktonLaserExplosion __asm__("g_strPlanktonLaserExplosion");
extern TPString8 g_strPlanktonLaserFlash __asm__("g_strPlanktonLaserFlash");
extern TPString8 g_strPlanktonLaserGround __asm__("g_strPlanktonLaserGround");
extern TPString8 g_strSelection __asm__("g_strSelection");
extern AModelManager *lbl_801958A0 __asm__("lbl_801958A0");
void SetMaterialFlag8(AModelInstance *a_pModel) __asm__("SetMaterialFlag8__14AModelInstance");
extern const TFLOAT lbl_801984D0;
extern const TFLOAT lbl_801984C8;
TFLOAT Unk7F311380(TFLOAT a_fValue) __asm__("fn_7F311380");
extern const TFLOAT lbl_801984CC;

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

// Sets a particle's rotation: with flag 0x1 only the angle about z, with
// flag 0x4 none of it. The angles are arguments, so the caller loads the
// 0.0f before the flag tests.
static inline void SetRotation(AParticle *a_pParticle, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ)
{
    TUINT32 uiFlags = a_pParticle->m_uiFlags;
    if (uiFlags & 0x1) {
        a_pParticle->m_vAngles.z = a_fZ;
    } else if (!(uiFlags & 0x4)) {
        a_pParticle->m_vAngles.x = a_fX;
        a_pParticle->m_vAngles.y = a_fY;
        a_pParticle->m_vAngles.z = a_fZ;
    }
}

ARingEffect::ARingEffect()
    : m_fTimer(0.0f)
    , m_oUnk1C(0.0f)
    , m_oUnk60(0.0f)
{
    for (TINT i = 2; i >= 0; i--)
        m_apParticles[i] = TNULL;
    m_fAngle = 0.0f;
    m_oUnk1C.AddKey(8.0f, 1.0f);
    m_oUnk1C.AddKey(-40.0f, 0.0f);
    m_oUnk60.AddKey(10.0f, 1.0f);
    m_oUnk60.AddKey(-20.0f, 0.0f);
}

void ARingEffect::Start(TINT a_iKey, AParticle *a_pUnk1, AParticle *a_pUnk2, AParticle *a_pUnk3, TFLOAT a_fUnk)
{
    m_apParticles[1] = a_pUnk2;
    m_apParticles[2] = a_pUnk3;
    m_fTimer = 0.175f;
    m_fScale = 2.3f;
    m_iKey = a_iKey;
    m_apParticles[0] = a_pUnk1;
    m_fStartScale = a_fUnk;
    a_pUnk1->m_fSize = a_fUnk * 2.3f;
    m_apParticles[1]->m_fSize = m_fScale * a_fUnk;
    m_apParticles[2]->m_fSize = a_fUnk * 1.6f;
    TVector4 vColour;
    GetTargetBonePosition(a_iKey, &vColour);
    static TUINT32 s_uiColour = MakeColour(0xFF, 0xFF, 0xFF, 0x00);
    for (TINT i = 0; i < 3; i++) {
        m_apParticles[i]->m_vPosition = vColour;
        m_apParticles[i]->m_uiColour = s_uiColour;
    }
    m_oUnk1C.Reset();
    m_oUnk60.Reset();
}

void ARingEffect::Restart()
{
    m_fTimer = 0.175f;
    m_fScale = 2.3f;
    m_oUnk1C.Reset();
    m_oUnk60.Reset();
}

TINT ARingEffect::Update(TFLOAT a_fDeltaTime)
{
    if (m_fTimer <= 0.0f)
        return 0;
    m_fTimer -= a_fDeltaTime;
    if (m_fTimer <= 0.0f) {
        for (TINT i = 0; i < 3; i++) {
            m_apParticles[i]->Reset();
            m_apParticles[i] = TNULL;
        }
        return 0;
    }
    m_fScale = a_fDeltaTime * -4.2f + m_fScale;
    m_apParticles[0]->m_fSize = m_fScale * m_fStartScale;
    AKeyframedValue *pFirst = &m_oUnk1C;
    AKeyframedValue *pSecond = &m_oUnk60;
    m_apParticles[1]->m_fSize = m_fScale * m_fStartScale;
    pFirst->Update(a_fDeltaTime);
    TFLOAT fValue = pFirst->m_fValue;
    TMath::Clip(fValue, 0.0f, 1.0f);
    TFLOAT fScale = 255.0f;
    TINT iMask = 0xFFFFFF00;
    TINT iColour = (TINT)(fValue * fScale) | iMask;
    m_apParticles[0]->m_uiColour = iColour;
    m_apParticles[1]->m_uiColour = iColour;
    pSecond->Update(a_fDeltaTime);
    fValue = pSecond->m_fValue;
    TMath::Clip(fValue, 0.0f, 1.0f);
    m_apParticles[2]->m_uiColour = (TINT)(fValue * fScale) | iMask;
    TFLOAT fAngle = a_fDeltaTime * 0.5f + m_fAngle;
    m_fAngle = fAngle;
    // A local copy of the period: the loop then compares with the register
    // loaded for the first test (no extra fmr).
    TFLOAT fPeriod = lbl_801984D0;
    if (fPeriod <= fAngle) {
        do {
            fAngle -= fPeriod;
        } while (fPeriod <= fAngle);
        m_fAngle = fAngle;
    }
    SetRotation(m_apParticles[0], 0.0f, 0.0f, m_fAngle);
    SetRotation(m_apParticles[1], 0.0f, 0.0f, m_fAngle);
    SetRotation(m_apParticles[2], 0.0f, 0.0f, -m_fAngle);
    return 1;
}

void ARingEffect::FollowEntity()
{
    if (m_fTimer > 0.0f) {
        TVector4 vColour;
        GetTargetBonePosition(m_iKey, &vColour);
        for (TINT i = 0; i < 3; i++)
            m_apParticles[i]->m_vPosition = vColour;
    }
}

// Stand-in: the -1.0f and 0.0f at the end of the original's .rodata belong
// to a function the original linker removed.
TSTRIPPED TFLOAT TUnk7F1DA5E4UnkStripped(TBOOL a_bUnk)
{
    return a_bUnk ? -1.0f : 0.0f;
}
