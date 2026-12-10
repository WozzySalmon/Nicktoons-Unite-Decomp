// Unit 0x7F21B410-0x7F21BEE4: the location icon.


#include <new>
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
#include "game/TUnk7F21B410.h"
#include "game/TUnk7F21863C.h"
#include "game/TUnk7F219FDC.h"
#include "game/ASoundManager.h"
#include "game/AInputMapManager.h"
#include "game/TUnk801956C0.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F218C84.h"
#include "game/TUnk801958E8.h"
#include "game/AFreeCamera.h"


// ---- TUnk7F21B410: the location icon ----

TUnk7F21B410::TUnk7F21B410(ANTWorldEntity *a_pOwner, const TCHAR *a_szName)
{
    TINT iZero = 0;
    m_pOwner = a_pOwner;
    m_iUnk6C = iZero;
    m_fUnk64 = 1.0f;
    m_fUnk68 = 0.1f;
    m_uiUnk44 = 1;

    m_pFrame = new TUnk7F2AE338();
    m_pFrame->Unk7F2AE3F0(4);
    TUnk7F2AECAC *pFrameEntry = Unk7F2AECAC("LocationIcon");
    m_pFrame->m_pUnk4C = pFrameEntry->m_pUnk18;
    m_pFrame->m_uiFlags &= ~1u;
    AddChildTail(m_pFrame);
    TFLOAT *pUV = m_pFrame->m_pFloats58;
    pUV[0] = pFrameEntry->m_fUnk1C;
    pUV[1] = pFrameEntry->m_fUnk20;
    pUV[2] = pFrameEntry->m_fUnk24;
    pUV[3] = pFrameEntry->m_fUnk28;
    pUV[4] = pFrameEntry->m_fUnk34;
    pUV[5] = pFrameEntry->m_fUnk38;
    pUV[7] = pFrameEntry->m_fUnk30;
    pUV[6] = pFrameEntry->m_fUnk2C;

    TUnk7F2AECAC *pEntry = Unk7F2AECAC(a_szName);
    m_fUnk54 = (TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08) * 0.6f;
    m_fUnk58 = (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C) * 0.6f;
    m_pIcon = new TUnk7F2AE5C0();
    m_pIcon->Unk7F2AE640(m_fUnk54, m_fUnk58);
    Unk7F2AE710(m_pIcon, pEntry);
    AddChildTail(m_pIcon);

    TVector2 vSize(30.0f, 50.0f);
    m_fUnk60 = vSize.y;
    Unk7F2AC9D8(vSize.y, vSize.y);
    m_iUnk2C = iZero;
    m_iUnk30 = 4;
    Unk7F21B710(0.0f);
    TUnk801956D8::ms_pSingleton->GetRootElement()->AddChildTail(this);
    m_uiFlags &= ~1u;
}

TUnk7F21B410::~TUnk7F21B410()
{
    m_pFrame->RemoveFromParent();
    delete m_pFrame;
    m_pIcon->RemoveFromParent();
    delete m_pIcon;
    RemoveFromParent();
}

void TUnk7F21B410::Unk7F21B710(TFLOAT a_fAngle)
{
    TVector2 *pCorners = (TVector2 *)m_pFrame->m_pFloats54;
    pCorners[0].Set(m_fUnk64 * -7.5f, m_fUnk64 * 10.0f);
    pCorners[1].Set(m_fUnk64 * 7.5f, m_fUnk64 * 10.0f);
    pCorners[2].Set(m_fUnk64 * -7.5f, m_fUnk64 * 15.0f + m_fUnk64 * 10.0f);
    pCorners[3].Set(m_fUnk64 * 7.5f, m_fUnk64 * 15.0f + m_fUnk64 * 10.0f);
    for (TINT i = 0; i < 4; i++)
        pCorners[i].Rotate(a_fAngle);
    m_fUnk60 = TMath::Max(m_fUnk64 * 15.0f * 2.0f, (m_fUnk64 * 15.0f + m_fUnk64 * 10.0f) * 2.0f);
    SetDimensions(m_fUnk60, m_fUnk60);
    m_pIcon->SetDimensions(m_fUnk54 * m_fUnk64, m_fUnk58 * m_fUnk64);
}

void TUnk7F21B410::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pOwner->Unk7F0846AC() && ((APlayerEntity *)m_pOwner)->m_uiFlags528) {
        m_uiFlags &= ~1u;
    } else {
        if (m_iUnk6C == 1)
            m_uiFlags |= 1;
        else
            m_uiFlags &= ~1u;
        if (!(m_pOwner->m_ucUnkB8 & 0x10)) {
            m_fUnk64 = 1.0f;
            Unk7F21BBC0(a_fDeltaTime);
        } else {
            m_fUnk64 = 0.8f;
            Unk7F21BC04(a_fDeltaTime);
        }
    }
}

void TUnk7F21B410::Unk7F21BBC0(TFLOAT a_fDeltaTime)
{
    m_pFrame->m_uiFlags |= 1;
    m_pIcon->m_uiFlags |= 1;
    Unk7F21B964();
}

extern const TFLOAT lbl_801984C8;
extern const TFLOAT lbl_801984CC;

void TUnk7F21B410::Unk7F21B964()
{
    TVector2 vScreen;
    TVector4 vPos = m_pOwner->Unk7F082C48();
    vPos.y -= 0.5f;
    TINT iRegion = TUnk7F055728::ms_pSingleton->Unk7F056B20(&vPos, (TVector4 *)&vScreen, m_fUnk60 * 0.5f,
                                                           m_fUnk60 * 0.5f, m_fUnk60 * 0.5f, m_fUnk60 * 0.5f);
    static TFLOAT s_fUnk = lbl_801984CC * 0.5f;
    switch (iRegion) {
    case 0:
    case 4:
        Unk7F21B710(0.0f);
        break;
    case 1:
        Unk7F21B710(-lbl_801984CC);
        break;
    case 2:
        Unk7F21B710(lbl_801984CC);
        break;
    case 3:
        Unk7F21B710(-lbl_801984C8);
        break;
    case 5:
        Unk7F21B710(-lbl_801984CC - s_fUnk);
        break;
    case 6:
        Unk7F21B710(lbl_801984CC + s_fUnk);
        break;
    case 7:
        Unk7F21B710(-s_fUnk);
        break;
    case 8:
        Unk7F21B710(s_fUnk);
        break;
    default:
        m_pIcon->m_uiFlags &= ~1u;
        m_pFrame->m_uiFlags &= ~1u;
        break;
    }
    TRenderDisplayMode *pMode = TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    TFLOAT fWidth, fHeight;
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fWidth, fHeight);
    TFLOAT fScaleX = fWidth / (TFLOAT)((TINT *)pMode)[0];
    TFLOAT fScaleY = fHeight / (TFLOAT)((TINT *)pMode)[1];
    vScreen.x *= fScaleX;
    vScreen.y *= fScaleY;
    Unk7F2AC944(vScreen.x, vScreen.y, 0.0f);
}

// The hidden-owner check: every 0.1 seconds, casts a ray from the camera to
// the owner and shows both pictures only when a hit on the way has a normal
// facing the camera (dot product below zero). Then places the icon if
// either picture is showing.
void TUnk7F21B410::Unk7F21BC04(TFLOAT a_fDeltaTime)
{
    m_fUnk68 -= a_fDeltaTime;
    if (!(m_fUnk68 > 0.0f)) {
        m_fUnk68 = 0.1f;
        TUnk7F063540Hits oHits;
        oHits.m_iCount = 0;
        TUnk7F0649Hit *pHit = oHits.m_aHits;
        for (TINT i = 0; i < 0x100; i++) {
            pHit->m_iUnk0 = 0;
            pHit->m_iUnk4 = -1;
            pHit->m_iUnk8 = -1;
            pHit->m_fUnkC = -1.0f;
            pHit->m_iUnk10 = 0;
            pHit++;
        }
        TUnk801958E8 *pWorld = TUnk801958E8::ms_pSingleton;
        const TVector4 &rCamera = TUnk7F01FCE8::ms_pSingleton->GetUnk4()->GetMatrix().GetTranslation();
        const TVector4 &rPos = m_pOwner->Unk7F082C48();
        TVector4 vDir = rPos - rCamera;
        TFLOAT fDistance = vDir.Magnitude();
        if (!(fDistance > 0.0f)) {
            m_pFrame->m_uiFlags &= ~1u;
            m_pIcon->m_uiFlags &= ~1u;
            return;
        }
        vDir.Divide(fDistance);
        pWorld->Unk7F063540(rCamera, vDir, fDistance, &oHits, TNULL, TNULL, 1, -0xB1, 0x20);
        TBOOL bHidden = TFALSE;
        TUnk7F063540Hits *pHits = &oHits;
        for (TINT i = 0; i < pHits->Unk7F00FCA4(); i++) {
            if (!(TVector4::DotProduct3(Unk7F067D3C(&pHits->m_aHits[i]), vDir) >= 0.0f)) {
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
        Unk7F21B964();
}

void TUnk7F21B410::Render()
{
    TUnkGUIElement::Render();
}

void TUnk7F21B410::Unk7F21BED8(TINT a_iUnk)
{
    m_pFrame->m_iUnk3C = a_iUnk;
}
