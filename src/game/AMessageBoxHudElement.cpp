// Unit 0x7F215A70-0x7F21863C: AMessageBoxHudElement.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/ACreditsLine.h"
#include "game/APlasmaBackground.h"
#include "game/AGUIFader.h"
#include "game/AGUIFadingPicture.h"
#include "game/AGUIFadingText.h"
#include "game/AHudIcon.h"
#include "game/AGUIMaterialPicture.h"
#include "game/AHudHealthIcon.h"
#include "game/AHudLivesCounter.h"
#include "game/AHudCharacterIcon.h"
#include "game/AHudPlayerIcon.h"
#include "game/AHudEnergyIcon.h"
#include "game/AHudWeaponIcon.h"
#include "game/ACharacterHud.h"
#include "game/AHudCountIcon.h"
#include "game/AButtonHint.h"
#include "game/AButtonHintRow.h"
#include "game/AHudPlayerIconRow.h"
#include "game/ARandom.h"
#include "game/AGUIMenuButton.h"
#include "game/AGUISpinEntry.h"
#include "toshi/TStringManager.h"
#include "game/AWeaponManager.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/AHudData.h"
#include "game/T2GUIPolygon.h"
#include "game/AMessageBoxHudElement.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/AMenuFont.h"
#include "toshi/T2Locale.h"
#include "game/AInGameHud.h"
#include "game/APlayerEntity.h"
#include "game/ATokenManager.h"
#include "game/AGUIQuestionBox.h"
#include "game/ALivesManager.h"
#include "toshi/PPropertyReader.h"
#include "game/AGUIFrame.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/A2GUIRenderer.h"

// Two colours the message box's set-up (Create) copies: the text's
// and the background's. TColor has a constructor, so the unit's static
// initialiser sets them.
TColor g_oMessageBoxTextColour __asm__("g_oMessageBoxTextColour") = 0x00FF00FF;

TColor g_oMessageBoxBackColour __asm__("g_oMessageBoxBackColour") = 0x7F;

// The message box (include/game/AMessageBoxHudElement.h).
AMessageBoxHudElement::AMessageBoxHudElement()
    : AHudElement(0x40), m_iShown(0), m_fWidth(0.0f), m_fTextY(50.0f)
{
    FindSections();
    m_pTitle = TNULL;
    m_pText = TNULL;
    m_pFont2C4 = AMenuFont::ms_pSingleton;
    m_pFont2C8 = AMenuFont::ms_pMediumFont;
    m_fWidth = AGUISystemView::ms_pSingleton->m_pUnk4->GetWidth() * AHudData::ms_pSingleton->m_pMessageBox->m_fWidthScale;
}

AMessageBoxHudElement::~AMessageBoxHudElement()
{
}

void AMessageBoxHudElement::FindSections()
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

void AMessageBoxHudElement::Create(const TWCHAR *a_wszTitle, const TWCHAR *a_wszText, TINT a_iUnk)
{
    T2GUIElement *pRoot = AGUISystemView::ms_pSingleton->GetRootElement();
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_fWidth = fWidth * AHudData::ms_pSingleton->m_pMessageBox->m_fWidthScale;

    m_pTitle = new AGUIText();
    m_pTitle->SetUpText(m_pFont2C4, a_wszTitle, m_fWidth);
    m_pTitle->SetEnabled(TTRUE);
    m_pText = new AGUIText();
    m_pText->SetUpText(m_pFont2C8, a_wszText, m_fWidth);
    m_pText->SetEnabled(TTRUE);

    SetColours(g_oMessageBoxTextColour, g_oMessageBoxBackColour);

    if (a_iUnk == 5) {
        m_pTitle->RemoveFromParent();
        m_pTitle->SetAttachment(0, 1);
        m_pText->RemoveFromParent();
        m_pText->SetAttachment(0, 6);
        UpdateTitleSize();
    }

    CreateBack(&m_oFrame.m_oBack);
    CreatePiece(&m_oFrame.m_oBar0);
    CreatePiece(&m_oFrame.m_oBar1);
    CreatePiece(&m_oFrame.m_oBar2);
    CreatePiece(&m_oFrame.m_oBar3);
    CreatePiece(&m_oFrame.m_oCorner0);
    CreatePiece(&m_oFrame.m_oCorner1);
    CreatePiece(&m_oFrame.m_oCorner2);
    CreatePiece(&m_oFrame.m_oCorner3);
    LayOutFrame();

    PlaceBack(m_oFrame.m_oBack);
    PlacePiece(m_oFrame.m_oBar1);
    PlacePiece(m_oFrame.m_oBar0);
    PlacePiece(m_oFrame.m_oBar2);
    PlacePiece(m_oFrame.m_oBar3);
    PlacePiece(m_oFrame.m_oCorner0);
    PlacePiece(m_oFrame.m_oCorner1);
    PlacePiece(m_oFrame.m_oCorner2);
    PlacePiece(m_oFrame.m_oCorner3);

    pRoot->AddChildTail(m_pTitle);
    pRoot->AddChildTail(m_pText);
    m_pTitle->m_uiVisibilityMask = 9;
    m_pText->m_uiVisibilityMask = 9;
    ShowBox(TFALSE);
}

void AMessageBoxHudElement::SetVisible(TBOOL a_bVisible)
{
    m_iShown = a_bVisible;

    if (a_bVisible == TTRUE) {
        if (ANickToonsWorldState::IsSingletonCreated() == TTRUE) {
            AHUDParams &rParams = ANickToonsWorldState::ms_pSingleton->m_HUDParams;
            rParams.SetFlags(rParams.m_uiFlags & ~2);
        }
    } else {
        if (ANickToonsWorldState::IsSingletonCreated() == TTRUE) {
            AHUDParams &rParams = ANickToonsWorldState::ms_pSingleton->m_HUDParams;
            rParams.SetFlags(rParams.m_uiFlags | 2);
        }
    }

    ShowBox(a_bVisible);
}

void AMessageBoxHudElement::ShowBox(TBOOL a_bVisible)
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

void AMessageBoxHudElement::CreatePiece(AMessageBoxPiece *a_pPiece)
{
    if (a_pPiece->m_pElement == TNULL) {
        a_pPiece->m_pElement = new AGUIPicture();
        a_pPiece->m_pElement->SetSize(a_pPiece->m_pSection->GetWidth(), a_pPiece->m_pSection->GetHeight());
        a_pPiece->m_pElement->SetSection(a_pPiece->m_pSection);
        a_pPiece->m_pElement->SetEnabled(TTRUE);

        TVector2 vMin, vMax, vUnk3, vUnk4;
        a_pPiece->m_pElement->m_oPicture.GetUV(&vMin, &vMax, &vUnk3, &vUnk4);
        a_pPiece->m_vSize = TVector2(vMax.x - vMin.x, vMax.y - vMin.y);
        a_pPiece->m_fSectionWidth = a_pPiece->m_pSection->GetWidth();
        AttachPiece(*a_pPiece);
    }
}

void AMessageBoxHudElement::CreateBack(AMessageBoxBack *a_pBack)
{
    if (a_pBack->m_pElement == TNULL) {
        a_pBack->m_pElement = new T2GUIPolygon();
        a_pBack->m_pElement->CreateBuffers(4);
        a_pBack->m_pElement->m_pMaterial = a_pBack->m_pSection->GetMaterial();
        a_pBack->m_fWidth = a_pBack->m_pSection->GetWidth();
        a_pBack->m_fWidth = a_pBack->m_pSection->GetHeight();
        AttachBack(*a_pBack);
    }
}

// Pi and half pi (shared .sdata2 constants).
extern const TFLOAT g_fPi;

extern const TFLOAT g_fHalfPi;

// Lays out the frame around the title: the background's four corners, the
// four corner pieces (turned by -pi/2, 0, pi and pi/2), and each bar at the
// middle of its two ends, turned to their direction and stretched to their
// distance.
void AMessageBoxHudElement::LayOutFrame()
{
    if (!m_pTitle)
        return;

    TVector2 vPos = TVector2::VEC_ZERO;
    TVector2 vTopLeft = TVector2::VEC_ZERO;
    TVector2 vTopRight = TVector2::VEC_ZERO;
    TVector2 vBottomLeft = TVector2::VEC_ZERO;
    TVector2 vBottomRight = TVector2::VEC_ZERO;
    m_pTitle->GetTransform().GetTranslation(vPos.x, vPos.y);

    TFLOAT fWidth, fHeight;
    m_pTitle->GetText()->GetDimensions(fWidth, fHeight);

    AHudData *pData = AHudData::ms_pSingleton;
    vTopLeft = vPos - TVector2(fWidth * 0.5f + pData->m_pMessageBox->m_fPaddingLeft,
                               pData->m_pMessageBox->m_fUnk18);
    vTopRight = vPos + TVector2(fWidth * 0.5f + pData->m_pMessageBox->m_fPaddingRight,
                                -pData->m_pMessageBox->m_fUnk18);
    vBottomLeft = vPos + TVector2((-fWidth * 0.5f - pData->m_pMessageBox->m_fPaddingLeft) *
                                      pData->m_pMessageBox->m_fBottomCornerScale,
                                  fHeight + pData->m_pMessageBox->m_fTop);
    vBottomRight = vPos + TVector2((fWidth * 0.5f + pData->m_pMessageBox->m_fPaddingRight) *
                                       pData->m_pMessageBox->m_fBottomCornerScale,
                                   fHeight + pData->m_pMessageBox->m_fTop);

    m_oFrame.m_oBack.m_vPosition.x = 0.0f;
    m_oFrame.m_oBack.m_vPosition.y = 0.0f;

    TVector2 *pPositions = (TVector2 *)m_oFrame.m_oBack.m_pElement->m_pVertices;
    TVector2 v0 = vTopLeft + TVector2(-pData->m_pMessageBox->m_fTopOverhangX,
                                      -pData->m_pMessageBox->m_fTopOverhangY);
    TVector2 v1 = vTopRight + TVector2(pData->m_pMessageBox->m_fTopOverhangX,
                                       -pData->m_pMessageBox->m_fTopOverhangY);
    TVector2 v2 = vBottomLeft + TVector2(-pData->m_pMessageBox->m_fBottomOverhangX,
                                         pData->m_pMessageBox->m_fBottomOverhangY);
    TVector2 v3 = vBottomRight + TVector2(pData->m_pMessageBox->m_fBottomOverhangX,
                                          pData->m_pMessageBox->m_fBottomOverhangY);
    pPositions[0] = v0;
    pPositions[1] = v1;
    pPositions[2] = v2;
    pPositions[3] = v3;

    T2GUITextureSection *pSection = m_oFrame.m_oBack.m_pSection;
    TFLOAT *pUVs = m_oFrame.m_oBack.m_pElement->m_pUVs;
    pUVs[0] = pSection->m_fU0;
    pUVs[1] = pSection->m_fV0;
    pUVs[2] = pSection->m_fU1;
    pUVs[3] = pSection->m_fV1;
    pUVs[4] = pSection->m_fU3;
    pUVs[5] = pSection->m_fV3;
    pUVs[6] = pSection->m_fU2;
    pUVs[7] = pSection->m_fV2;
    m_oFrame.m_oBack.m_pElement->m_iSizeValid = 0;

    m_oFrame.m_oCorner0.m_vOffset = vTopLeft;
    m_oFrame.m_oCorner0.m_fAngle = -g_fHalfPi;
    m_oFrame.m_oCorner1.m_vOffset = vTopRight;
    m_oFrame.m_oCorner1.m_fAngle = 0.0f;
    m_oFrame.m_oCorner2.m_vOffset = vBottomLeft;
    m_oFrame.m_oCorner2.m_fAngle = g_fPi;
    m_oFrame.m_oCorner3.m_vOffset = vBottomRight;
    m_oFrame.m_oCorner3.m_fAngle = g_fHalfPi;

    // The left bar.
    v0 = vBottomLeft + TVector2(-pData->m_pMessageBox->m_fSideOverhangX,
                                -pData->m_pMessageBox->m_fSideOverhangY);
    v2 = vTopLeft + TVector2(-pData->m_pMessageBox->m_fSideOverhangX,
                             pData->m_pMessageBox->m_fSideOverhangY);
    m_oFrame.m_oBar1.m_vOffset = (v0 + v2) * 0.5f;
    TVector2 vLeft = v2 - v0;
    m_oFrame.m_oBar1.m_fAngle = vLeft.GetVector3XY().GetAngleBetweenVector(TVector3::VEC_NEGX);
    TFLOAT fBar1Scale = TMath::Abs((v0 - v2).Magnitude()) / m_oFrame.m_oBar1.m_fSectionWidth;
    ScalePiece(&m_oFrame.m_oBar1, fBar1Scale);

    // The top bar.
    v2 = vTopLeft + TVector2(AHudData::ms_pSingleton->m_pMessageBox->m_fSideOverhangX,
                             -AHudData::ms_pSingleton->m_pMessageBox->m_fSideOverhangY);
    v3 = vTopRight + TVector2(-AHudData::ms_pSingleton->m_pMessageBox->m_fSideOverhangX,
                              -AHudData::ms_pSingleton->m_pMessageBox->m_fSideOverhangY);
    m_oFrame.m_oBar0.m_vOffset = (v2 + v3) * 0.5f;
    m_oFrame.m_oBar0.m_fAngle = 0.0f;
    TFLOAT fBar0Scale = TMath::Abs((v3 - v2).Magnitude()) / m_oFrame.m_oBar0.m_fSectionWidth;
    ScalePiece(&m_oFrame.m_oBar0, fBar0Scale);

    // The right bar.
    v3 = vTopRight + TVector2(AHudData::ms_pSingleton->m_pMessageBox->m_fSideOverhangX,
                              AHudData::ms_pSingleton->m_pMessageBox->m_fSideOverhangY);
    v1 = vBottomRight + TVector2(AHudData::ms_pSingleton->m_pMessageBox->m_fSideOverhangX,
                                 -AHudData::ms_pSingleton->m_pMessageBox->m_fSideOverhangY);
    m_oFrame.m_oBar3.m_vOffset = (v3 + v1) * 0.5f;
    TVector2 vRight = v3 - v1;
    m_oFrame.m_oBar3.m_fAngle = vRight.GetVector3XY().GetAngleBetweenVector(TVector3::VEC_NEGX);
    TFLOAT fBar3Scale = TMath::Abs((v3 - v1).Magnitude()) / m_oFrame.m_oBar3.m_fSectionWidth;
    ScalePiece(&m_oFrame.m_oBar3, fBar3Scale);

    // The bottom bar.
    v0 = vBottomLeft + TVector2(AHudData::ms_pSingleton->m_pMessageBox->m_fSideOverhangX,
                                AHudData::ms_pSingleton->m_pMessageBox->m_fSideOverhangY);
    v1 = vBottomRight + TVector2(-AHudData::ms_pSingleton->m_pMessageBox->m_fSideOverhangX,
                                 AHudData::ms_pSingleton->m_pMessageBox->m_fSideOverhangY);
    m_oFrame.m_oBar2.m_vOffset = (v0 + v1) * 0.5f;
    m_oFrame.m_oBar2.m_fAngle = 0.0f;
    TFLOAT fBar2Scale = TMath::Abs((v0 - v1).Magnitude()) / m_oFrame.m_oBar2.m_fSectionWidth;
    ScalePiece(&m_oFrame.m_oBar2, fBar2Scale);
}

void AMessageBoxHudElement::ScalePiece(AMessageBoxPiece *a_pPiece, TFLOAT a_fScale)
{
    TFLOAT fNewWidth = a_pPiece->m_fSectionWidth * a_fScale;
    TFLOAT fWidth, fHeight;
    a_pPiece->m_pElement->GetPicture()->GetDimensions(fWidth, fHeight);
    a_pPiece->m_pElement->GetPicture()->SetDimensions(fNewWidth, fHeight);
}

void AMessageBoxHudElement::AttachPiece(AMessageBoxPiece a_oPiece)
{
    T2GUIElement *pRoot = AGUISystemView::ms_pSingleton->GetRootElement();
    a_oPiece.m_pElement->RemoveFromParent();
    a_oPiece.m_pElement->SetAttachment(0, 4);
    pRoot->AddChildTail(a_oPiece.m_pElement);
    a_oPiece.m_pElement->m_uiVisibilityMask = 9;
}

void AMessageBoxHudElement::AttachBack(AMessageBoxBack a_oBack)
{
    T2GUIElement *pRoot = AGUISystemView::ms_pSingleton->GetRootElement();
    a_oBack.m_pElement->RemoveFromParent();
    a_oBack.m_pElement->SetAttachment(0, 4);
    pRoot->AddChildTail(a_oBack.m_pElement);
    a_oBack.m_pElement->m_uiVisibilityMask = 9;
}

void AMessageBoxHudElement::PlacePiece(AMessageBoxPiece a_oPiece)
{
    if (a_oPiece.m_pElement) {
        a_oPiece.m_pElement->SetTransform(a_oPiece.m_vOffset.x, a_oPiece.m_vOffset.y, a_oPiece.m_fAngle);
        if (a_oPiece.m_iWholeSection == 0)
            SetPieceUVs(a_oPiece);
    }
}

void AMessageBoxHudElement::PlaceBack(AMessageBoxBack a_oBack)
{
    if (a_oBack.m_pElement)
        a_oBack.m_pElement->SetTransform(a_oBack.m_vPosition.x, a_oBack.m_vPosition.y, a_oBack.m_fRotation);
}

void AMessageBoxHudElement::SetBoxText(const TWCHAR *a_wszText)
{
    if (m_pText && m_pFont2C8) {
        m_pText->GetText()->SetText(a_wszText);
        m_pText->GetText()->SetColour(m_uiTextColour);
        m_pText->GetText()->SetFixedSize(0, m_pFont2C8->GetWidth(a_wszText, 1.0f), 0.0f);
    }
}

void AMessageBoxHudElement::SetText(const TWCHAR *a_wszText, TINT a_iPriority)
{
    if (!m_pTitle || !m_pFont2C4)
        return;

    m_pTitle->GetText()->SetText(a_wszText);
    SetBoxText(TS16_LITERAL("\000h\000e\000l\000l\000o\000:\000"));

    AHudMessageBoxData *pHud = AHudData::ms_pSingleton->m_pMessageBox;
    TFLOAT fScreenWidth, fScreenHeight;
    AGUISystemView::ms_pSingleton->GetRootElement()->GetDimensions(fScreenWidth, fScreenHeight);
    m_fTextY = 50.0f;

    switch (a_iPriority) {
        case 0:
            m_oFrame.m_oBack.m_uiColour = ((TINT)(pHud->m_fBackRed1 * 255.0f) << 24) | ((TINT)(pHud->m_fBackGreen1 * 255.0f) << 16) |
                                         ((TINT)(pHud->m_fBackBlue1 * 255.0f) << 8) | 0xFF;
            break;
        case 1: {
            m_oFrame.m_oBack.m_uiColour = ((TINT)(pHud->m_fBackRed3 * 255.0f) << 24) | ((TINT)(pHud->m_fBackGreen3 * 255.0f) << 16) |
                                         ((TINT)(pHud->m_fBackBlue3 * 255.0f) << 8) | 0xFF;
            TFLOAT fWidth, fHeight;
            m_pTitle->GetDimensions(fWidth, fHeight);
            m_fTextY = fScreenHeight * 0.5f - fHeight * 0.5f - AHudData::ms_pSingleton->m_pMessageBox->m_fTop;
            break;
        }
        case -2000:
        case -1000:
        case 2:
        case 400:
        case 500:
            m_oFrame.m_oBack.m_uiColour = ((TINT)(pHud->m_fBackRed2 * 255.0f) << 24) | ((TINT)(pHud->m_fBackGreen2 * 255.0f) << 16) |
                                         ((TINT)(pHud->m_fBackBlue2 * 255.0f) << 8) | 0xFF;
            break;
        default:
            m_oFrame.m_oBack.m_uiColour = ((TINT)(pHud->m_fBackRed2 * 255.0f) << 24) | ((TINT)(pHud->m_fBackGreen2 * 255.0f) << 16) |
                                         ((TINT)(pHud->m_fBackBlue2 * 255.0f) << 8) | 0xFF;
            break;
    }

    m_oFrame.m_oBack.m_pElement->SetColour(m_oFrame.m_oBack.m_uiColour);
    UpdateTitleSize();
    LayOutFrame();

    PlaceBack(m_oFrame.m_oBack);
    PlacePiece(m_oFrame.m_oBar1);
    PlacePiece(m_oFrame.m_oBar0);
    PlacePiece(m_oFrame.m_oBar2);
    PlacePiece(m_oFrame.m_oBar3);
    PlacePiece(m_oFrame.m_oCorner0);
    PlacePiece(m_oFrame.m_oCorner1);
    PlacePiece(m_oFrame.m_oCorner2);
    PlacePiece(m_oFrame.m_oCorner3);
}

void AMessageBoxHudElement::SetPieceUVs(AMessageBoxPiece &a_rPiece)
{
    if (a_rPiece.m_iWholeSection == 0)
        a_rPiece.m_pElement->m_oPicture.SetUV(&a_rPiece.m_vCorner, &a_rPiece.m_vUnk20, &a_rPiece.m_vUnk30, &a_rPiece.m_vUnk28);
}

void AMessageBoxHudElement::UpdateTitleSize()
{
    TFLOAT fWidth, fHeight;
    m_pTitle->GetDimensions(fWidth, fHeight);
    m_fTitleHeight = fHeight;
    m_fTitleWidth = fWidth;

    TFLOAT fScreenWidth, fScreenHeight;
    AGUISystemView::ms_pSingleton->GetRootElement()->GetDimensions(fScreenWidth, fScreenHeight);
    m_fTitleX = fScreenWidth * 0.5f;
    m_fTitleY = fScreenHeight - fHeight - m_fTextY - AHudData::ms_pSingleton->m_pMessageBox->m_fTop;
    m_pTitle->SetTransform(m_fTitleX, m_fTitleY, 0.0f);

    TFLOAT fX = m_fTitleX - fWidth * 0.5f;
    m_pText->SetTransform(fX, m_fTitleY - m_pFont2C8->GetLinesMargin(), 0.0f);
}

void AMessageBoxHudElement::Update(TFLOAT a_fDeltaTime)
{
}

TBOOL AMessageBoxHudElement::OnAttach()
{
    return TTRUE;
}

// Takes an element off the screen and deletes it.
#define AMESSAGEBOXHUDELEMENT_DELETE(ELEMENT)      \
    if (ELEMENT) {                        \
        (ELEMENT)->RemoveFromParent();    \
        delete (ELEMENT);                 \
        (ELEMENT) = TNULL;                \
    }

void AMessageBoxHudElement::OnDetach()
{
    AMESSAGEBOXHUDELEMENT_DELETE(m_oFrame.m_oBack.m_pElement);
    AMESSAGEBOXHUDELEMENT_DELETE(m_oFrame.m_oBar0.m_pElement);
    AMESSAGEBOXHUDELEMENT_DELETE(m_oFrame.m_oBar1.m_pElement);
    AMESSAGEBOXHUDELEMENT_DELETE(m_oFrame.m_oBar2.m_pElement);
    AMESSAGEBOXHUDELEMENT_DELETE(m_oFrame.m_oBar3.m_pElement);
    AMESSAGEBOXHUDELEMENT_DELETE(m_oFrame.m_oCorner0.m_pElement);
    AMESSAGEBOXHUDELEMENT_DELETE(m_oFrame.m_oCorner1.m_pElement);
    AMESSAGEBOXHUDELEMENT_DELETE(m_oFrame.m_oCorner2.m_pElement);
    AMESSAGEBOXHUDELEMENT_DELETE(m_oFrame.m_oCorner3.m_pElement);
    AMESSAGEBOXHUDELEMENT_DELETE(m_pTitle);
    AMESSAGEBOXHUDELEMENT_DELETE(m_pText);
}

#undef AMESSAGEBOXHUDELEMENT_DELETE

TBOOL AMessageBoxHudElement::Show()
{
    AGUIScreenView *pScreen = AGUISystemView::ms_pSingleton->m_pUnk4;
    m_oListener.Connect(&pScreen->m_oDrawEmitter, this, EventCallback, 0);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void AMessageBoxHudElement::Hide()
{
    m_oListener.Disconnect();
    m_bCurrentlyVisible = TFALSE;
}

TBOOL AMessageBoxHudElement::EventCallback(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return ((AMessageBoxHudElement *)a_pCaller)->OnEvent(a_pOwner, a_pData);
}

TBOOL AMessageBoxHudElement::OnEvent(void *a_pOwner, void *a_pData)
{
    return TTRUE;
}

void AMessageBoxHudElement::AttachToCorner(T2GUIElement *a_pElement)
{
    m_oFrame.m_oCorner0.m_pElement->AddChildTail(a_pElement);
    a_pElement->m_uiVisibilityMask = 9;
}

// Defined after its users, so they call it and it is written out of line
// after the static initialiser (0x7F2180E8).
inline AMessageBoxBack::AMessageBoxBack(const AMessageBoxBack &a_rOther)
{
    *this = a_rOther;
}

inline AMessageBoxFrame::AMessageBoxFrame() {}
