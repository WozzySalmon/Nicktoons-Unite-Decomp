#include <new>
#include "toshi/TColor.h"
#include "game/AScreenRingEffect.h"

inline const TCHAR *AScreenRingEffect::UnkStrippedHAL1() { return "TTextureFactoryHAL"; }
inline const TCHAR *AScreenRingEffect::UnkStrippedHAL2() { return "TTextureResourceHAL"; }
#include "game/AApplication.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AParticle.h"
#include "game/AParticleEmitter.h"
#include "game/AParticleSystemGeneric.h"
#include "game/ACamera.h"
#include "toshi/TPString8.h"
#include "toshi/TPlane.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"

// The ring's effect name (a pooled string set elsewhere).
extern TPString8 g_strFlareFlash __asm__("g_strFlareFlash");

// Two colour words set by this unit's static initialiser; nothing reads them.
class APackedColourConstant {
public:
    APackedColourConstant(TUINT32 a_uiValue) { m_uiValue = a_uiValue; }
    TUINT32 m_uiValue;
};
APackedColourConstant s_oUnk80197500(0xFFFFFF00);
APackedColourConstant s_oUnk80197504(0xFFFFFFFF);

AScreenRingEffect::AScreenRingEffect()
{
    m_pSystem = TNULL;
    m_pParticle = TNULL;
    m_fTime = -1.0f;
}

AScreenRingEffect::~AScreenRingEffect() {}

void AScreenRingEffect::Start(const TVector4 &a_rPosition)
{
    m_pSystem = AParticleManager::ms_pSingleton->StartEffect(g_strFlareFlash, TVector4::VEC_ZERO, TVector4::VEC_NEGY, 1);
    if (m_pSystem) {
        m_pParticle = m_pSystem->GetEmitter(g_strFlareFlash)->EmitOne();
        if (m_pParticle) {
            m_pParticle->m_vPosition = a_rPosition;
            m_pParticle->m_uiColour = 0xFFFFFFFF;
            m_pParticle->m_fSize = 0.125f;
            m_fTime = 0.0f;
        } else {
            m_pSystem->Kill();
            m_pSystem = TNULL;
            m_fTime = -1.0f;
        }
    } else {
        m_fTime = -1.0f;
    }
}

void AScreenRingEffect::Stop()
{
    m_fTime = -1.0f;
    if (m_pParticle) {
        m_pParticle->Reset();
        m_pParticle = TNULL;
    }
    if (m_pSystem) {
        m_pSystem->Kill();
        m_pSystem = TNULL;
    }
}

void AScreenRingEffect::Update(TFLOAT a_fDeltaTime)
{
    if (m_fTime < 0.0f)
        return;
    m_fTime += a_fDeltaTime;
    if (m_fTime >= 1.33f) {
        Stop();
        return;
    }
    TFLOAT fAlpha;
    if (m_fTime < 1.0f)
        fAlpha = 1.0f;
    else
        fAlpha = 1.0f - (m_fTime - 1.0f) * 3.0303025f;
    m_pParticle->m_uiColour = Unk7F211480Colour(1.0f, 1.0f, 1.0f, fAlpha);
    TFLOAT fScale;
    if (m_fTime < 0.25f)
        fScale = m_fTime * 3.5f + 0.125f;
    else
        fScale = (1.0f - (m_fTime - 0.25f) * 0.9259259f) * 0.75f + 0.25f;
    m_pParticle->m_fSize = fScale * GetScreenWidth();
}

TFLOAT AScreenRingEffect::GetSize()
{
    return m_pParticle->m_fSize * 0.75f;
}

TFLOAT AScreenRingEffect::GetScreenWidth()
{
    ARenderer *pRender = ARenderer::ms_pSingleton;
    TFLOAT fWidth = 0.0f;
    TVector2 vScreenSize;
    pRender->GetScreenSize((TFLOAT *)&vScreenSize);
    AFreeCamera *pCamera = ACameraManager::GetSingleton()->GetCurrentCamera();
    TVector2 vScreen;
    pRender->IsOnScreen(&m_pParticle->m_vPosition, (TVector4 *)&vScreen);
    TFLOAT fHalf = vScreenSize.x * 0.25f;
    TVector2 vLeft(vScreen.x - fHalf, vScreen.y);
    TVector2 vRight(vScreen.x + fHalf, vScreen.y);
    TVector3 vOrigin1, vOrigin2, vDir1, vDir2;
    pRender->GetScreenRay((ACamera *)pCamera, &vLeft, &vOrigin1, &vDir1);
    pRender->GetScreenRay((ACamera *)pCamera, &vRight, &vOrigin2, &vDir2);
    TVector4 vNormal = ((ACamera *)pCamera)->GetMatrix().AsBasisVector4(BASISVECTOR_FORWARD);
    vNormal.Negate3();
    vNormal.w = 1.0f;
    TPlane oPlane(vNormal.AsVector3(), m_pParticle->m_vPosition.AsVector3());
    TFLOAT fFar = pRender->m_fFogEnd;
    TVector3 vEnd1;
    TVector3 vHit1 = vDir1 * fFar;
    vEnd1.Add(vOrigin1, vHit1);
    if (TMath::LineIntersectsPlane3D(oPlane, vOrigin1, vEnd1, vHit1)) {
        TVector3 vEnd2;
        TVector3 vHit2 = vDir2 * fFar;
        vEnd2.Add(vOrigin2, vHit2);
        if (TMath::LineIntersectsPlane3D(oPlane, vOrigin2, vEnd2, vHit2))
            fWidth = TVector3::Distance(vHit1, vHit2);
    }
    return fWidth;
}
