// Unit 0x7F21B410-0x7F21BEE4: the location icon.
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/APlayerEntity.h"
#include "game/AApplication.h"
#include "toshi/TRenderInterface.h"
#include "game/ALetterBoxHudElement.h"
#include "toshi/TMemory.h"
#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/ALocationIcon.h"
#include "game/AGUIMessagePrompt.h"
#include "game/AGUIFader.h"
#include "game/ASoundManager.h"
#include "game/AInputMapManager.h"
#include "game/AMenuFont.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/AHudTimer.h"
#include "game/ACollisionManager2.h"
#include "game/AFreeCamera.h"

extern const TFLOAT g_fPi;

extern const TFLOAT g_fHalfPi;

// ---- ALocationIcon: the location icon ----

ALocationIcon::ALocationIcon(ANTWorldEntity *a_pOwner, const TCHAR *a_szName)
{
    TINT iZero = 0;
    m_pOwner = a_pOwner;
    m_iEnabled = iZero;
    m_fIconScale = 1.0f;
    m_fVisibilityCheckTime = 0.1f;
    m_uiVisibilityMask = 1;

    m_pFrame = new T2GUIPolygon();
    m_pFrame->CreateBuffers(4);
    T2GUITextureSection *pEntry = T2GUITextureSectionManager_GetTextureSection("LocationIcon");
    m_pFrame->m_pMaterial = pEntry->m_pMaterial;
    m_pFrame->m_uiFlags &= ~1u;
    AddChildTail(m_pFrame);
    TVector2 *pUV = (TVector2 *)m_pFrame->m_pFloats58;
    pUV[0].Set(pEntry->m_fU0, pEntry->m_fV0);
    pUV[1].Set(pEntry->m_fU1, pEntry->m_fV1);
    pUV[2].Set(pEntry->m_fU3, pEntry->m_fV3);
    pUV[3].Set(pEntry->m_fU2, pEntry->m_fV2);

    pEntry = T2GUITextureSectionManager_GetTextureSection(a_szName);
    m_fIconWidth = (TFLOAT)(pEntry->m_iRight - pEntry->m_iLeft) * 0.6f;
    m_fIconHeight = (TFLOAT)(pEntry->m_iBottom - pEntry->m_iTop) * 0.6f;
    m_pIcon = new T2GUIRectangle();
    m_pIcon->Create(m_fIconWidth, m_fIconHeight);
    SetMaterial(m_pIcon, pEntry);
    AddChildTail(m_pIcon);

    TVector2 vSize(30.0f, 50.0f);
    m_fIconSize = vSize.y;
    Unk7F2AC9D8(vSize.y, vSize.y);
    m_iAnchor = iZero;
    m_iPivot = 4;
    SetArrowAngle(0.0f);
    AGUISystemView::ms_pSingleton->GetRootElement()->AddChildTail(this);
    m_uiFlags &= ~1u;
}

ALocationIcon::~ALocationIcon()
{
    m_pFrame->RemoveFromParent();
    delete m_pFrame;
    m_pIcon->RemoveFromParent();
    delete m_pIcon;
    RemoveFromParent();
}

void ALocationIcon::SetArrowAngle(TFLOAT a_fAngle)
{
    TVector2 *pCorners = (TVector2 *)m_pFrame->m_pFloats54;
    pCorners[0].Set(m_fIconScale * -7.5f, m_fIconScale * 10.0f);
    pCorners[1].Set(m_fIconScale * 7.5f, m_fIconScale * 10.0f);
    pCorners[2].Set(m_fIconScale * -7.5f, m_fIconScale * 15.0f + m_fIconScale * 10.0f);
    pCorners[3].Set(m_fIconScale * 7.5f, m_fIconScale * 15.0f + m_fIconScale * 10.0f);
    for (TINT i = 0; i < 4; i++)
        pCorners[i].Rotate(a_fAngle);
    m_fIconSize = TMath::Max(m_fIconScale * 15.0f * 2.0f, (m_fIconScale * 15.0f + m_fIconScale * 10.0f) * 2.0f);
    SetDimensions(m_fIconSize, m_fIconSize);
    m_pIcon->SetDimensions(m_fIconWidth * m_fIconScale, m_fIconHeight * m_fIconScale);
}

void ALocationIcon::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pOwner->IsPlayer() && ((APlayerEntity *)m_pOwner)->m_uiFlags528) {
        m_uiFlags &= ~1u;
    } else {
        if (m_iEnabled == 1)
            m_uiFlags |= 1;
        else
            m_uiFlags &= ~1u;
        if (!(m_pOwner->m_ucEntityBits & 0x10)) {
            m_fIconScale = 1.0f;
            ShowAlways(a_fDeltaTime);
        } else {
            m_fIconScale = 0.8f;
            ShowWhenHidden(a_fDeltaTime);
        }
    }
}

void ALocationIcon::PlaceAtScreenEdge()
{
    TVector2 vScreen;
    TVector4 vPos = m_pOwner->GetEyePosition();
    vPos.y -= 0.5f;
    TINT iRegion = ARenderer::ms_pSingleton->ConvertWorldToScreenClipped(&vPos, (TVector4 *)&vScreen, m_fIconSize * 0.5f,
                                                           m_fIconSize * 0.5f, m_fIconSize * 0.5f, m_fIconSize * 0.5f);
    static TFLOAT s_fUnk = g_fHalfPi * 0.5f;
    switch (iRegion) {
    case 0:
    case 4:
        SetArrowAngle(0.0f);
        break;
    case 1:
        SetArrowAngle(-g_fHalfPi);
        break;
    case 2:
        SetArrowAngle(g_fHalfPi);
        break;
    case 3:
        SetArrowAngle(-g_fPi);
        break;
    case 5:
        SetArrowAngle(-g_fHalfPi - s_fUnk);
        break;
    case 6:
        SetArrowAngle(g_fHalfPi + s_fUnk);
        break;
    case 7:
        SetArrowAngle(-s_fUnk);
        break;
    case 8:
        SetArrowAngle(s_fUnk);
        break;
    default:
        m_pIcon->m_uiFlags &= ~1u;
        m_pFrame->m_uiFlags &= ~1u;
        break;
    }
    TRenderDisplayMode *pMode = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    AGUISystemView::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = fWidth / (TFLOAT)((TINT *)pMode)[0];
    TFLOAT fScaleY = fHeight / (TFLOAT)((TINT *)pMode)[1];
    vScreen.x *= fScaleX;
    vScreen.y *= fScaleY;
    SetTransform(vScreen.x, vScreen.y, 0.0f);
}

void ALocationIcon::ShowAlways(TFLOAT a_fDeltaTime)
{
    m_pFrame->m_uiFlags |= 1;
    m_pIcon->m_uiFlags |= 1;
    PlaceAtScreenEdge();
}

// The hidden-owner check: every 0.1 seconds, casts a ray from the camera to
// the owner and shows both pictures only when a hit on the way has a normal
// facing the camera (dot product below zero). Then places the icon if
// either picture is showing.
void ALocationIcon::ShowWhenHidden(TFLOAT a_fDeltaTime)
{
    m_fVisibilityCheckTime -= a_fDeltaTime;
    if (m_fVisibilityCheckTime <= 0.0f) {
        m_fVisibilityCheckTime = 0.1f;
        ACollisionHitList oHits;
        ACollisionManager2 *pWorld = ACollisionManager2::ms_pSingleton;
        const TVector4 &rCamera = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation();
        const TVector4 &rPos = m_pOwner->GetEyePosition();
        TVector4 vDir = rPos - rCamera;
        TFLOAT fDistance = vDir.Magnitude();
        if (fDistance <= 0.0f) {
            m_pFrame->m_uiFlags &= ~1u;
            m_pIcon->m_uiFlags &= ~1u;
            return;
        }
        vDir.Divide(fDistance);
        pWorld->CollideRay(rCamera, vDir, fDistance, &oHits, TNULL, TNULL, 1, -0xB1, 0x20);
        TBOOL bHidden = TFALSE;
        ACollisionHitList *pHits = &oHits;
        for (TINT i = 0; i < pHits->Size(); i++) {
            if (TVector4::DotProduct3(GetHitNormal(&pHits->m_aHits[i]), vDir) < 0.0f) {
                bHidden = TTRUE;
                break;
            }
        }
        if (bHidden) {
            m_pFrame->m_uiFlags |= 1;
            m_pIcon->m_uiFlags |= 1;
        } else {
            m_pFrame->m_uiFlags &= ~1u;
            m_pIcon->m_uiFlags &= ~1u;
        }
    }
    if (m_pFrame->IsVisible() || m_pIcon->IsVisible())
        PlaceAtScreenEdge();
}

void ALocationIcon::Render()
{
    T2GUIElement::Render();
}

void ALocationIcon::SetFrameColour(TINT a_iUnk)
{
    m_pFrame->m_iColour = a_iUnk;
}

// The original's last function constant, -1.0f, belongs to no function left
// in the file (a stripped one).
static TSTRIPPED TFLOAT ALocationIcon_StrippedMinusOne() { return -1.0f; }
