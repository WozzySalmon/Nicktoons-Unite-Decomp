// Unit 0x7F215A70-0x7F21863C: TUnk7F215A70.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F202744.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F20E260.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F203F38.h"
#include "game/TUnk7F204B5C.h"
#include "game/TUnk7F204C60.h"
#include "game/TUnk7F20A894.h"
#include "game/TUnk7F20B2E8.h"
#include "game/TUnk7F20C4B8.h"
#include "game/TUnk7F20B0CC.h"
#include "game/TUnk7F20CD9C.h"
#include "game/TUnk7F204E20.h"
#include "game/TUnk7F20E668.h"
#include "game/TUnk7F203B2C.h"
#include "game/TUnk7F2034D0.h"
#include "game/TUnk7F20BF94.h"
#include "game/ARandom.h"
#include "game/TUnk7F21171C.h"
#include "game/TUnk7F2132F0.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195C40.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk7F2AE338.h"
#include "game/TUnk7F215A70.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/TUnk801956C0.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80195DE0.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D1C.h"
#include "game/TUnk7F20D7D0.h"
#include "game/TUnk80195D0C.h"
#include "toshi/PPropertyReader.h"
#include "game/TUnk7F21A4EC.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/TUnk7F038FFC.h"

// Two colours the message box's set-up (Unk7F215C34) copies: the text's
// and the background's. TColor has a constructor, so the unit's static
// initialiser sets them.
TColor lbl_80197508 __asm__("lbl_80197508") = 0x00FF00FF;

TColor lbl_8019750C __asm__("lbl_8019750C") = 0x7F;

// The message box (include/game/TUnk7F215A70.h).
TUnk7F215A70::TUnk7F215A70()
    : AHudElement(0x40), m_iUnk2C(0), m_fWidth(0.0f), m_fUnk2F4(50.0f)
{
    Unk7F215B94();
    m_pTitle = TNULL;
    m_pText = TNULL;
    m_pFont2C4 = TUnk801956C0::ms_pSingleton;
    m_pFont2C8 = TUnk801956C0::ms_pUnk801956C4;
    m_fWidth = TUnk801956D8::ms_pSingleton->m_pUnk4->GetWidth() * TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk28;
}

TUnk7F215A70::~TUnk7F215A70()
{
}

void TUnk7F215A70::Unk7F215B94()
{
    m_oFrame.m_oBack.m_pSection = T2GUITextureSectionManager::GetTextureSection("textboxback");
    m_oFrame.m_oBar0.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalbar");
    m_oFrame.m_oBar1.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalbar");
    m_oFrame.m_oBar2.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalbar");
    m_oFrame.m_oBar3.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalbar");
    m_oFrame.m_oCorner0.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalcorner");
    m_oFrame.m_oCorner1.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalcorner");
    m_oFrame.m_oCorner2.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalcorner");
    m_oFrame.m_oCorner3.m_pSection = T2GUITextureSectionManager::GetTextureSection("metalcorner");
}

void TUnk7F215A70::Unk7F215C34(const TWCHAR *a_wszTitle, const TWCHAR *a_wszText, TINT a_iUnk)
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_fWidth = fWidth * TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk28;

    m_pTitle = new TUnk7F038DD8();
    m_pTitle->Unk7F038E74(m_pFont2C4, a_wszTitle, m_fWidth);
    m_pTitle->SetEnabled(TTRUE);
    m_pText = new TUnk7F038DD8();
    m_pText->Unk7F038E74(m_pFont2C8, a_wszText, m_fWidth);
    m_pText->SetEnabled(TTRUE);

    SetColours(lbl_80197508, lbl_8019750C);

    if (a_iUnk == 5) {
        m_pTitle->RemoveFromParent();
        m_pTitle->SetAttachment(0, 1);
        m_pText->RemoveFromParent();
        m_pText->SetAttachment(0, 6);
        Unk7F217B64();
    }

    Unk7F2167FC(&m_oFrame.m_oBack);
    Unk7F216604(&m_oFrame.m_oBar0);
    Unk7F216604(&m_oFrame.m_oBar1);
    Unk7F216604(&m_oFrame.m_oBar2);
    Unk7F216604(&m_oFrame.m_oBar3);
    Unk7F216604(&m_oFrame.m_oCorner0);
    Unk7F216604(&m_oFrame.m_oCorner1);
    Unk7F216604(&m_oFrame.m_oCorner2);
    Unk7F216604(&m_oFrame.m_oCorner3);
    Unk7F2168E8();

    Unk7F2172EC(m_oFrame.m_oBack);
    Unk7F21728C(m_oFrame.m_oBar1);
    Unk7F21728C(m_oFrame.m_oBar0);
    Unk7F21728C(m_oFrame.m_oBar2);
    Unk7F21728C(m_oFrame.m_oBar3);
    Unk7F21728C(m_oFrame.m_oCorner0);
    Unk7F21728C(m_oFrame.m_oCorner1);
    Unk7F21728C(m_oFrame.m_oCorner2);
    Unk7F21728C(m_oFrame.m_oCorner3);

    pRoot->AddChildTail(m_pTitle);
    pRoot->AddChildTail(m_pText);
    m_pTitle->m_uiUnk44 = 9;
    m_pText->m_uiUnk44 = 9;
    Unk7F216430(TFALSE);
}

void TUnk7F215A70::SetVisible(TBOOL a_bVisible)
{
    m_iUnk2C = a_bVisible;

    if (a_bVisible == TTRUE) {
        if (ANickToonsWorldState::IsSingletonCreated() == TTRUE) {
            TUnk7F034AE8 &rParams = ANickToonsWorldState::ms_pSingleton->m_HUDParams;
            rParams.SetFlags(rParams.m_uiFlags & ~2);
        }
    } else {
        if (ANickToonsWorldState::IsSingletonCreated() == TTRUE) {
            TUnk7F034AE8 &rParams = ANickToonsWorldState::ms_pSingleton->m_HUDParams;
            rParams.SetFlags(rParams.m_uiFlags | 2);
        }
    }

    Unk7F216430(a_bVisible);
}

void TUnk7F215A70::Unk7F216430(TBOOL a_bVisible)
{
    if (m_oFrame.m_oBack.m_pElement)
        m_oFrame.m_oBack.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oBar0.m_pElement)
        m_oFrame.m_oBar0.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oBar1.m_pElement)
        m_oFrame.m_oBar1.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oBar2.m_pElement)
        m_oFrame.m_oBar2.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oBar3.m_pElement)
        m_oFrame.m_oBar3.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oCorner0.m_pElement)
        m_oFrame.m_oCorner0.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oCorner1.m_pElement)
        m_oFrame.m_oCorner1.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oCorner2.m_pElement)
        m_oFrame.m_oCorner2.m_pElement->SetFlag(1, a_bVisible);
    if (m_oFrame.m_oCorner3.m_pElement)
        m_oFrame.m_oCorner3.m_pElement->SetFlag(1, a_bVisible);
    if (m_pTitle)
        m_pTitle->SetFlag(1, a_bVisible);
    if (m_pText)
        m_pText->SetFlag(1, TFALSE);
}

void TUnk7F215A70::Unk7F216604(TUnk7F215A70Piece *a_pPiece)
{
    if (a_pPiece->m_pElement == TNULL) {
        a_pPiece->m_pElement = new TUnk7F038C88();
        a_pPiece->m_pElement->SetSize(a_pPiece->m_pSection->GetWidth(), a_pPiece->m_pSection->GetHeight());
        a_pPiece->m_pElement->SetSection(a_pPiece->m_pSection);
        a_pPiece->m_pElement->SetEnabled(TTRUE);

        TVector2 vMin, vMax, vUnk3, vUnk4;
        a_pPiece->m_pElement->m_oPicture.Unk7F2AE748(&vMin, &vMax, &vUnk3, &vUnk4);
        a_pPiece->m_vUnk3C = TVector2(vMax.x - vMin.x, vMax.y - vMin.y);
        a_pPiece->m_fUnk44 = a_pPiece->m_pSection->GetWidth();
        Unk7F2171B4(*a_pPiece);
    }
}

void TUnk7F215A70::Unk7F2167FC(TUnk7F215A70Back *a_pBack)
{
    if (a_pBack->m_pElement == TNULL) {
        a_pBack->m_pElement = new TUnk7F2AE338();
        a_pBack->m_pElement->Unk7F2AE3F0(4);
        a_pBack->m_pElement->m_pUnk4C = a_pBack->m_pSection->GetMaterial();
        a_pBack->m_fUnk44 = a_pBack->m_pSection->GetWidth();
        a_pBack->m_fUnk44 = a_pBack->m_pSection->GetHeight();
        Unk7F217220(*a_pBack);
    }
}

// Pi and half pi (shared .sdata2 constants).
extern const TFLOAT lbl_801984C8;

extern const TFLOAT lbl_801984CC;

// Lays out the frame around the title: the background's four corners, the
// four corner pieces (turned by -pi/2, 0, pi and pi/2), and each bar at the
// middle of its two ends, turned to their direction and stretched to their
// distance. NonMatching (register-blind, 70 lines off): the original writes
// the four corners' zero start values with plain stack offsets (this build
// goes through their address registers), saves one register fewer, and
// orders a few stores differently.
void TUnk7F215A70::Unk7F2168E8()
{
    if (!m_pTitle)
        return;

    TVector2 vPos, vTopLeft, vTopRight, vBottomLeft, vBottomRight;
    vPos = TVector2::VEC_ZERO;
    vTopLeft = TVector2::VEC_ZERO;
    vTopRight = TVector2::VEC_ZERO;
    vBottomLeft = TVector2::VEC_ZERO;
    vBottomRight = TVector2::VEC_ZERO;
    m_pTitle->m_oTransform.GetTranslation(vPos);

    TFLOAT fWidth, fHeight;
    m_pTitle->GetText()->GetDimensions(fWidth, fHeight);

    vTopLeft = vPos - TVector2(fWidth * 0.5f + TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk20,
                               TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk18);
    vTopRight = vPos + TVector2(fWidth * 0.5f + TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk24,
                                -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk18);
    vBottomLeft = vPos + TVector2((-fWidth * 0.5f - TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk20) *
                                      TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk2C,
                                  fHeight + TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk1C);
    vBottomRight = vPos + TVector2((fWidth * 0.5f + TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk24) *
                                       TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk2C,
                                   fHeight + TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk1C);

    m_oFrame.m_oBack.m_vUnk0C.x = 0.0f;
    m_oFrame.m_oBack.m_vUnk0C.y = 0.0f;

    TVector2 *pPositions = (TVector2 *)m_oFrame.m_oBack.m_pElement->m_pFloats54;
    TVector2 v0 = vTopLeft + TVector2(-TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk08,
                                      -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk0C);
    TVector2 v1 = vTopRight + TVector2(TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk08,
                                       -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk0C);
    TVector2 v2 = vBottomLeft + TVector2(-TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk10,
                                         TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk14);
    TVector2 v3 = vBottomRight + TVector2(TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk10,
                                          TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk14);
    pPositions[0] = v0;
    pPositions[1] = v1;
    pPositions[2] = v2;
    pPositions[3] = v3;

    TUnk7F2AECAC *pSection = m_oFrame.m_oBack.m_pSection;
    TFLOAT *pUVs = m_oFrame.m_oBack.m_pElement->m_pFloats58;
    pUVs[0] = pSection->m_fUnk1C;
    pUVs[1] = pSection->m_fUnk20;
    pUVs[2] = pSection->m_fUnk24;
    pUVs[3] = pSection->m_fUnk28;
    pUVs[4] = pSection->m_fUnk34;
    pUVs[5] = pSection->m_fUnk38;
    pUVs[6] = pSection->m_fUnk2C;
    pUVs[7] = pSection->m_fUnk30;
    m_oFrame.m_oBack.m_pElement->m_iUnk5C = 0;

    m_oFrame.m_oCorner0.m_vUnk0C = vTopLeft;
    m_oFrame.m_oCorner0.m_fUnk08 = -lbl_801984CC;
    m_oFrame.m_oCorner1.m_vUnk0C = vTopRight;
    m_oFrame.m_oCorner1.m_fUnk08 = 0.0f;
    m_oFrame.m_oCorner2.m_vUnk0C = vBottomLeft;
    m_oFrame.m_oCorner2.m_fUnk08 = lbl_801984C8;
    m_oFrame.m_oCorner3.m_vUnk0C = vBottomRight;
    m_oFrame.m_oCorner3.m_fUnk08 = lbl_801984CC;

    // The left bar.
    v0 = vBottomLeft + TVector2(-TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                                -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    v2 = vTopLeft + TVector2(-TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                             TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    m_oFrame.m_oBar1.m_vUnk0C = (v0 + v2) * 0.5f;
    TVector2 vLeft = v2 - v0;
    m_oFrame.m_oBar1.m_fUnk08 = TVector3(vLeft.x, vLeft.y, 0.0f).GetAngleBetweenVector(TVector3::VEC_NEGX);
    TFLOAT fBar1Scale = TMath::Abs((v0 - v2).Magnitude()) / m_oFrame.m_oBar1.m_fUnk44;
    Unk7F21712C(&m_oFrame.m_oBar1, fBar1Scale);

    // The top bar.
    v2 = vTopLeft + TVector2(TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                             -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    v3 = vTopRight + TVector2(-TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                              -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    m_oFrame.m_oBar0.m_vUnk0C = (v2 + v3) * 0.5f;
    m_oFrame.m_oBar0.m_fUnk08 = 0.0f;
    TFLOAT fBar0Scale = TMath::Abs((v3 - v2).Magnitude()) / m_oFrame.m_oBar0.m_fUnk44;
    Unk7F21712C(&m_oFrame.m_oBar0, fBar0Scale);

    // The right bar.
    v3 = vTopRight + TVector2(TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                              TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    v1 = vBottomRight + TVector2(TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                                 -TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    m_oFrame.m_oBar3.m_vUnk0C = (v3 + v1) * 0.5f;
    TVector2 vRight = v3 - v1;
    m_oFrame.m_oBar3.m_fUnk08 = TVector3(vRight.x, vRight.y, 0.0f).GetAngleBetweenVector(TVector3::VEC_NEGX);
    TFLOAT fBar3Scale = TMath::Abs((v3 - v1).Magnitude()) / m_oFrame.m_oBar3.m_fUnk44;
    Unk7F21712C(&m_oFrame.m_oBar3, fBar3Scale);

    // The bottom bar.
    v0 = vBottomLeft + TVector2(TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                                TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    v1 = vBottomRight + TVector2(-TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk00,
                                 TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk04);
    m_oFrame.m_oBar2.m_vUnk0C = (v0 + v1) * 0.5f;
    m_oFrame.m_oBar2.m_fUnk08 = 0.0f;
    TFLOAT fBar2Scale = TMath::Abs((v0 - v1).Magnitude()) / m_oFrame.m_oBar2.m_fUnk44;
    Unk7F21712C(&m_oFrame.m_oBar2, fBar2Scale);
}

void TUnk7F215A70::Unk7F21712C(TUnk7F215A70Piece *a_pPiece, TFLOAT a_fScale)
{
    TFLOAT fNewWidth = a_pPiece->m_fUnk44 * a_fScale;
    TFLOAT fWidth, fHeight;
    a_pPiece->m_pElement->GetPicture()->GetDimensions(fWidth, fHeight);
    a_pPiece->m_pElement->GetPicture()->SetDimensions(fNewWidth, fHeight);
}

void TUnk7F215A70::Unk7F2171B4(TUnk7F215A70Piece a_oPiece)
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    a_oPiece.m_pElement->RemoveFromParent();
    a_oPiece.m_pElement->SetAttachment(0, 4);
    pRoot->AddChildTail(a_oPiece.m_pElement);
    a_oPiece.m_pElement->m_uiUnk44 = 9;
}

void TUnk7F215A70::Unk7F217220(TUnk7F215A70Back a_oBack)
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    a_oBack.m_pElement->RemoveFromParent();
    a_oBack.m_pElement->SetAttachment(0, 4);
    pRoot->AddChildTail(a_oBack.m_pElement);
    a_oBack.m_pElement->m_uiUnk44 = 9;
}

void TUnk7F215A70::Unk7F21728C(TUnk7F215A70Piece a_oPiece)
{
    if (a_oPiece.m_pElement) {
        a_oPiece.m_pElement->Unk7F2AC944(a_oPiece.m_vUnk0C.x, a_oPiece.m_vUnk0C.y, a_oPiece.m_fUnk08);
        if (a_oPiece.m_iUnk14 == 0)
            Unk7F217B1C(a_oPiece);
    }
}

void TUnk7F215A70::Unk7F2172EC(TUnk7F215A70Back a_oBack)
{
    if (a_oBack.m_pElement)
        a_oBack.m_pElement->Unk7F2AC944(a_oBack.m_vUnk0C.x, a_oBack.m_vUnk0C.y, a_oBack.m_fUnk08);
}

void TUnk7F215A70::Unk7F217324(const TWCHAR *a_wszText)
{
    if (m_pText && m_pFont2C8) {
        m_pText->GetText()->SetText(a_wszText);
        m_pText->GetText()->SetColour(m_uiTextColour);
        m_pText->GetText()->SetFixedSize(0, m_pFont2C8->GetWidth(a_wszText, 1.0f), 0.0f);
    }
}

void TUnk7F215A70::SetText(const TWCHAR *a_wszText, TINT a_iPriority)
{
    if (!m_pTitle || !m_pFont2C4)
        return;

    m_pTitle->GetText()->SetText(a_wszText);
    Unk7F217324(TS16_LITERAL("\000h\000e\000l\000l\000o\000:\000"));

    TUnk8019565C30 *pHud = TUnk8019565C::ms_pSingleton->m_pUnk30;
    TFLOAT fScreenWidth, fScreenHeight;
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fScreenWidth, fScreenHeight);
    m_fUnk2F4 = 50.0f;

    switch (a_iPriority) {
        case 0:
            m_oFrame.m_oBack.m_uiUnk38 = ((TINT)(pHud->m_fUnk30 * 255.0f) << 24) | ((TINT)(pHud->m_fUnk34 * 255.0f) << 16) |
                                         ((TINT)(pHud->m_fUnk38 * 255.0f) << 8) | 0xFF;
            break;
        case 1: {
            m_oFrame.m_oBack.m_uiUnk38 = ((TINT)(pHud->m_fUnk48 * 255.0f) << 24) | ((TINT)(pHud->m_fUnk4C * 255.0f) << 16) |
                                         ((TINT)(pHud->m_fUnk50 * 255.0f) << 8) | 0xFF;
            TFLOAT fWidth, fHeight;
            m_pTitle->GetDimensions(fWidth, fHeight);
            m_fUnk2F4 = fScreenHeight * 0.5f - fHeight * 0.5f - TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk1C;
            break;
        }
        case -2000:
        case -1000:
        case 2:
        case 400:
        case 500:
            m_oFrame.m_oBack.m_uiUnk38 = ((TINT)(pHud->m_fUnk3C * 255.0f) << 24) | ((TINT)(pHud->m_fUnk40 * 255.0f) << 16) |
                                         ((TINT)(pHud->m_fUnk44 * 255.0f) << 8) | 0xFF;
            break;
        default:
            m_oFrame.m_oBack.m_uiUnk38 = ((TINT)(pHud->m_fUnk3C * 255.0f) << 24) | ((TINT)(pHud->m_fUnk40 * 255.0f) << 16) |
                                         ((TINT)(pHud->m_fUnk44 * 255.0f) << 8) | 0xFF;
            break;
    }

    m_oFrame.m_oBack.m_pElement->SetColour(m_oFrame.m_oBack.m_uiUnk38);
    Unk7F217B64();
    Unk7F2168E8();

    Unk7F2172EC(m_oFrame.m_oBack);
    Unk7F21728C(m_oFrame.m_oBar1);
    Unk7F21728C(m_oFrame.m_oBar0);
    Unk7F21728C(m_oFrame.m_oBar2);
    Unk7F21728C(m_oFrame.m_oBar3);
    Unk7F21728C(m_oFrame.m_oCorner0);
    Unk7F21728C(m_oFrame.m_oCorner1);
    Unk7F21728C(m_oFrame.m_oCorner2);
    Unk7F21728C(m_oFrame.m_oCorner3);
}

void TUnk7F215A70::Unk7F217B1C(TUnk7F215A70Piece &a_rPiece)
{
    if (a_rPiece.m_iUnk14 == 0)
        a_rPiece.m_pElement->m_oPicture.Unk7F2AE6CC(&a_rPiece.m_vUnk18, &a_rPiece.m_vUnk20, &a_rPiece.m_vUnk30, &a_rPiece.m_vUnk28);
}

void TUnk7F215A70::Unk7F217B64()
{
    TFLOAT fWidth, fHeight;
    m_pTitle->GetDimensions(fWidth, fHeight);
    m_fTitleHeight = fHeight;
    m_fTitleWidth = fWidth;

    TFLOAT fScreenWidth, fScreenHeight;
    TUnk801956D8::ms_pSingleton->GetRootElement()->GetDimensions(fScreenWidth, fScreenHeight);
    m_fTitleX = fScreenWidth * 0.5f;
    m_fTitleY = fScreenHeight - fHeight - m_fUnk2F4 - TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk1C;
    m_pTitle->Unk7F2AC944(m_fTitleX, m_fTitleY, 0.0f);

    TFLOAT fX = m_fTitleX - fWidth * 0.5f;
    m_pText->Unk7F2AC944(fX, m_fTitleY - m_pFont2C8->GetLinesMargin(), 0.0f);
}

void TUnk7F215A70::Update(TFLOAT a_fDeltaTime)
{
}

TBOOL TUnk7F215A70::OnAttach()
{
    return TTRUE;
}

// Takes an element off the screen and deletes it.
#define TUNK7F215A70_DELETE(ELEMENT)      \
    if (ELEMENT) {                        \
        (ELEMENT)->RemoveFromParent();    \
        delete (ELEMENT);                 \
        (ELEMENT) = TNULL;                \
    }

void TUnk7F215A70::OnDetach()
{
    TUNK7F215A70_DELETE(m_oFrame.m_oBack.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oBar0.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oBar1.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oBar2.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oBar3.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oCorner0.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oCorner1.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oCorner2.m_pElement);
    TUNK7F215A70_DELETE(m_oFrame.m_oCorner3.m_pElement);
    TUNK7F215A70_DELETE(m_pTitle);
    TUNK7F215A70_DELETE(m_pText);
}

#undef TUNK7F215A70_DELETE

TBOOL TUnk7F215A70::Show()
{
    TUnk801956D8_4 *pScreen = TUnk801956D8::ms_pSingleton->m_pUnk4;
    m_oListener.Connect(&pScreen->m_oUnkC0, this, Unk7F218058, 0);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void TUnk7F215A70::Hide()
{
    m_oListener.Disconnect();
    m_bCurrentlyVisible = TFALSE;
}

TBOOL TUnk7F215A70::Unk7F218058(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return ((TUnk7F215A70 *)a_pCaller)->Unk7F218078(a_pOwner, a_pData);
}

TBOOL TUnk7F215A70::Unk7F218078(void *a_pOwner, void *a_pData)
{
    return TTRUE;
}

void TUnk7F215A70::Unk7F218080(TUnkGUIElement *a_pElement)
{
    m_oFrame.m_oCorner0.m_pElement->AddChildTail(a_pElement);
    a_pElement->m_uiUnk44 = 9;
}

// Defined after its users, so they call it and it is written out of line
// after the static initialiser (0x7F2180E8).
inline TUnk7F215A70Back::TUnk7F215A70Back(const TUnk7F215A70Back &a_rOther)
{
    *this = a_rOther;
}
