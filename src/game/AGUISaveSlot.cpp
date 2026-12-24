// Unit 0x7F211D54-0x7F213E64: AGUISaveSlot.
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
#include "game/AGUIMenu.h"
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

// ---- AGUIMenu: the front-end menu ----

extern TCHAR g_apszFrameStyle[];

AGUISaveSlot::AGUISaveSlot()
    : m_pUnk64(TNULL), m_pUnk68(TNULL), m_pUnk6C(TNULL), m_pUnk70(TNULL), m_pUnk74(TNULL), m_pUnk78(TNULL),
      m_pUnk7C(TNULL), m_pUnk80(TNULL), m_pUnk84(TNULL), m_pUnk88(TNULL), m_fUnk8C(0.0f), m_fUnk90(0.0f),
      m_iSelected(0), m_fAlpha(0.0f), m_pUnk9C(TNULL), m_pFrame(TNULL), m_fScale(1.0f), m_iGrowing(1), m_iPulsing(0),
      m_iUnkB8(1)
{
}

AGUISaveSlot::~AGUISaveSlot()
{
    TFree(m_wszUnkA4);
    TFree(m_wszUnkA8);
    if (m_pFrame) {
        m_pFrame->RemoveFromParent();
        if (m_pFrame)
            delete m_pFrame;
        m_pFrame = TNULL;
    }
    if (m_pUnk9C) {
        m_pUnk9C->RemoveFromParent();
        if (m_pUnk9C)
            delete m_pUnk9C;
        m_pUnk9C = TNULL;
    }
    if (m_pUnk84) {
        m_pUnk84->RemoveFromParent();
        if (m_pUnk84)
            delete m_pUnk84;
        m_pUnk84 = TNULL;
    }
    if (m_pUnk6C) {
        m_pUnk6C->RemoveFromParent();
        if (m_pUnk6C)
            delete m_pUnk6C;
        m_pUnk6C = TNULL;
    }
    if (m_pUnk68) {
        m_pUnk68->RemoveFromParent();
        if (m_pUnk68)
            delete m_pUnk68;
        m_pUnk68 = TNULL;
    }
    if (m_pUnk7C) {
        m_pUnk7C->RemoveFromParent();
        if (m_pUnk7C)
            delete m_pUnk7C;
        m_pUnk7C = TNULL;
    }
    if (m_pUnk80) {
        m_pUnk80->RemoveFromParent();
        if (m_pUnk80)
            delete m_pUnk80;
        m_pUnk80 = TNULL;
    }
    if (m_pUnk78) {
        m_pUnk78->RemoveFromParent();
        if (m_pUnk78)
            delete m_pUnk78;
        m_pUnk78 = TNULL;
    }
    if (m_pUnk88) {
        m_pUnk88->RemoveFromParent();
        if (m_pUnk88)
            delete m_pUnk88;
        m_pUnk88 = TNULL;
    }
    if (m_pUnk74) {
        m_pUnk74->RemoveFromParent();
        if (m_pUnk74)
            delete m_pUnk74;
        m_pUnk74 = TNULL;
    }
    if (m_pUnk70) {
        m_pUnk70->RemoveFromParent();
        if (m_pUnk70)
            delete m_pUnk70;
        m_pUnk70 = TNULL;
    }
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        if (m_pUnk64)
            delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
}

void AGUISaveSlot::Create(const AGUISaveSlotRecord *a_pRecord)
{
    m_wszUnkA4 = TStringManager::String16Duplicate(a_pRecord->m_wsz30, -1);
    m_wszUnkA8 = TStringManager::String16Duplicate(a_pRecord->m_wsz34, -1);
    m_fAlpha = a_pRecord->m_f58;
    TFLOAT fWidth = a_pRecord->m_f48;
    TFLOAT fHeight = a_pRecord->m_p08->GetLineHeight() * a_pRecord->m_f54 + a_pRecord->m_f64;

    AGUIPictureEntryRecord oBar;
    oBar.m_pMaterial = a_pRecord->m_p10;
    oBar.m_uiColour = a_pRecord->m_ui2C;
    oBar.m_fWidth = fWidth;
    oBar.m_fHeight = fHeight;
    CreatePicture(&oBar);
    m_fUnk8C = a_pRecord->m_f4C;
    m_fUnk90 = a_pRecord->m_f50;

    m_pUnk68 = new T2GUIRectangle();
    m_pUnk68->Create(fWidth * AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk68, fHeight);
    m_pUnk68->SetAttachment(3, 3);
    m_pUnk68->m_iColour = 0;
    m_pUnk68->m_uiFlags |= 1;

    m_pUnk84 = new AGUIMenuButton();
    AGUIMenuButtonRecord oText;
    oText.m_pFont = a_pRecord->m_p08;
    oText.m_wszText = m_wszUnkA4;
    oText.m_fWidth = a_pRecord->m_p08->GetWidth(a_pRecord->m_wsz30, 1.0f);
    TFLOAT fHalf = fHeight * 0.5f;
    oText.m_uiUnk20 = a_pRecord->m_ui28;
    oText.m_uiUnk14 = a_pRecord->m_ui20;
    oText.m_uiUnk18 = a_pRecord->m_ui1C;
    oText.m_uiUnk1C = a_pRecord->m_ui1C;
    oText.m_fScale = a_pRecord->m_f5C;
    oText.m_fSelectedScale = a_pRecord->m_f60;
    m_pUnk84->Create(&oText);
    m_pUnk84->SetAttachment(3, 3);
    m_pUnk84->SetEnabled(TTRUE);
    m_pUnk84->m_oTransform.Scale(a_pRecord->m_f54, a_pRecord->m_f54);
    m_pUnk84->m_iUnkEC = 1;

    m_pUnk6C = new T2GUIRectangle();
    m_pUnk6C->Create(fHeight, fHeight);
    m_pUnk6C->SetMaterial(a_pRecord->m_p14);
    m_pUnk6C->SetAttachment(5, 5);
    m_pUnk6C->m_uiFlags |= 1;
    m_pUnk68->AddChildTail(m_pUnk84);
    m_pUnk68->AddChildTail(m_pUnk6C);

    TFLOAT fRight = fWidth * (1.0f - AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk68);
    m_pUnk70 = new T2GUIRectangle();
    m_pUnk70->Create(fRight, fHeight);
    m_pUnk70->SetAttachment(5, 5);
    m_pUnk70->m_iColour = 0;
    m_pUnk70->m_uiFlags |= 1;
    m_pUnk74 = new T2GUIRectangle();
    m_pUnk74->Create(fRight, fHalf);
    m_pUnk74->SetAttachment(1, 1);
    m_pUnk74->m_iColour = 0;
    m_pUnk74->m_uiFlags |= 1;
    m_pUnk78 = new T2GUIRectangle();
    m_pUnk78->Create(fRight, fHalf);
    m_pUnk78->SetAttachment(7, 7);
    m_pUnk78->m_iColour = 0;
    m_pUnk78->m_uiFlags |= 1;

    m_pUnk88 = new AGUIMenuButton();
    AGUIMenuButtonRecord oText2;
    oText2.m_pFont = a_pRecord->m_p04;
    oText2.m_wszText = m_wszUnkA8;
    oText2.m_fWidth = a_pRecord->m_p04->GetWidth(a_pRecord->m_wsz34, 1.0f);
    oText2.m_uiUnk20 = a_pRecord->m_ui28;
    oText2.m_uiUnk14 = a_pRecord->m_ui20;
    oText2.m_uiUnk18 = a_pRecord->m_ui1C;
    oText2.m_uiUnk1C = a_pRecord->m_ui1C;
    oText2.m_fScale = a_pRecord->m_f5C;
    oText2.m_fSelectedScale = a_pRecord->m_f60;
    m_pUnk88->Create(&oText2);
    m_pUnk88->SetAttachment(0, 0);
    m_pUnk88->SetEnabled(TTRUE);
    m_pUnk88->m_oText.SetUnk58(0);
    m_pUnk88->m_iUnkEC = 1;

    m_pUnk7C = new AGUISpinEntry();
    AGUISpinEntryRecord oSub;
    oSub.m_pSection = a_pRecord->m_p18;
    oSub.m_pFont = a_pRecord->m_p08;
    oSub.m_pFont2 = a_pRecord->m_p0C;
    oSub.m_uiUnk0C = a_pRecord->m_ui1C;
    oSub.m_uiUnk10 = a_pRecord->m_ui24;
    oSub.m_wszText = a_pRecord->m_wsz38;
    oSub.m_wszText2 = a_pRecord->m_wsz3C;
    oSub.m_fWidth = fRight * 0.35f;
    oSub.m_fAlpha = a_pRecord->m_f58;
    m_pUnk7C->Init(&oSub);
    m_pUnk7C->SetAttachment(3, 3);
    m_pUnk7C->SetDimensions(oSub.m_fWidth, fHalf);
    m_pUnk7C->m_uiFlags |= 1;

    m_pUnk80 = new AGUISpinEntry();
    AGUISpinEntryRecord oSub2;
    oSub2.m_pFont = a_pRecord->m_p08;
    oSub2.m_pFont2 = a_pRecord->m_p0C;
    oSub2.m_uiUnk0C = a_pRecord->m_ui1C;
    oSub2.m_uiUnk10 = a_pRecord->m_ui28;
    oSub2.m_wszText = a_pRecord->m_wsz40;
    oSub2.m_wszText2 = a_pRecord->m_wsz44;
    oSub2.m_fWidth = fRight * 0.65f;
    oSub2.m_fAlpha = a_pRecord->m_f58;
    m_pUnk80->Init(&oSub2);
    m_pUnk80->SetAttachment(5, 5);
    m_pUnk80->SetDimensions(oSub2.m_fWidth, fHalf);
    m_pUnk80->m_uiFlags |= 1;

    m_pUnk78->AddChildTail(m_pUnk7C);
    m_pUnk78->AddChildTail(m_pUnk80);
    m_pUnk74->AddChildTail(m_pUnk88);
    m_pUnk70->AddChildTail(m_pUnk78);
    m_pUnk70->AddChildTail(m_pUnk74);
    T2GUITransform *pTransform = &m_pUnk70->m_oTransform;
    pTransform->SetTranslation(pTransform->m_aVectors[2].x + AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk64, pTransform->m_aVectors[2].y);

    m_pUnk64 = new T2GUIRectangle();
    m_pUnk64->Create(fWidth, fHeight);
    m_pUnk64->SetAttachment(4, 4);
    m_pUnk64->m_iColour = 0;
    m_pUnk64->m_uiFlags |= 1;
    m_pUnk9C = new T2GUIRectangle();
    m_pUnk9C->Create(fWidth * 1.2f, fHeight * 1.5f);
    m_pUnk9C->SetAttachment(4, 4);
    m_pUnk9C->m_iColour = 0;
    m_pUnk9C->m_uiFlags |= 1;

    m_pFrame = new AGUIFrame(0xFFFFFF7F, 0xFF, 1, 1, (const TCHAR **)g_apszFrameStyle);
    m_pFrame->m_fBorderScale = AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk84;
    TUnk8019565C3C *pColours = AHudData::ms_pSingleton->m_pSaveSlots;
    m_pFrame->SetColourB(Unk7F211480Colour(pColours->m_afSaveSlotGlow[0], pColours->m_afSaveSlotGlow[1], pColours->m_afSaveSlotGlow[2], 1.0f));
    m_pUnk9C->AddChildTail(m_pFrame);
    m_pUnk64->AddChildTail(m_pUnk68);
    m_pUnk64->AddChildTail(m_pUnk70);
    AddChildTail(m_pUnk9C);
    AddChildTail(m_pUnk64);
    SetEnabled(TTRUE);
    m_uiFlags |= 1;

    TFLOAT fScale = AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk5C;
    m_oTransform.Scale(fScale, fScale);
    TFLOAT fFrameWidth, fFrameHeight;
    m_pUnk9C->GetDimensions(fFrameWidth, fFrameHeight);
    SetDimensions(fFrameWidth * fScale, fFrameHeight * fScale);
}

void AGUISaveSlot::Highlight()
{
    m_pUnk9C->RemoveFromParent();
    AddChildTail(m_pUnk9C);
    AGUIPictureEntry::Highlight();
    m_pUnk64->RemoveFromParent();
    AddChildTail(m_pUnk64);
    m_iSelected = 1;
    m_pUnk84->Highlight();
    m_pUnk88->Highlight();
    m_pUnk7C->Highlight();
    m_pUnk80->Highlight();
    m_pFrame->SetColourA(0xFFFFFFFF);
    m_pFrame->SetGlowAlpha(1.0f);
    m_pUnk84->SetAlpha(1.0f);
    m_pUnk6C->SetAlpha(1.0f);
    m_pUnk88->SetAlpha(1.0f);
    m_pUnk7C->SetAlpha(1.0f);
    m_pUnk80->SetAlpha(1.0f);
    m_iPulsing = 1;
}

void AGUISaveSlot::Unhighlight()
{
    AGUIPictureEntry::Unhighlight();
    m_iSelected = 0;
    m_pUnk84->Unhighlight();
    m_pUnk88->Unhighlight();
    m_pUnk7C->Unhighlight();
    m_pUnk80->Unhighlight();
    TFLOAT fFrameAlpha = 0.5f;
    m_pFrame->SetColourA(0xFFFFFF7F);
    m_pFrame->SetGlowAlpha(fFrameAlpha);
    m_pUnk84->SetAlpha(m_fAlpha);
    m_pUnk6C->SetAlpha(m_fAlpha);
    m_pUnk88->SetAlpha(m_fAlpha);
    m_pUnk7C->SetAlpha(m_fAlpha);
    m_pUnk80->SetAlpha(m_fAlpha);
    StopPulse();
}

void AGUISaveSlot::SetEnabled(TBOOL a_bEnabled)
{
    AGUIPictureEntry::SetEnabled(a_bEnabled);
    m_pUnk84->SetEnabled(a_bEnabled);
    m_pUnk88->SetEnabled(a_bEnabled);
    m_pUnk7C->SetEnabled(a_bEnabled);
    m_pUnk80->SetEnabled(a_bEnabled);
}

void AGUISaveSlot::Render() { AGUIPictureEntry::Render(); }

TFLOAT AGUISaveSlot::Unk17() { return m_fUnk8C; }

TFLOAT AGUISaveSlot::Unk18() { return m_fUnk90; }

void AGUISaveSlot::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    TFLOAT fWidth, fHeight;
    m_pUnk9C->GetDimensions(fWidth, fHeight);
    a_rfWidth = fWidth * AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk5C;
    a_rfHeight = fHeight * AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk5C;
}

void AGUISaveSlot::UpdateEntry(TFLOAT a_fDeltaTime)
{
    AGUIPictureEntry::UpdateEntry(a_fDeltaTime);
    m_pUnk7C->UpdateEntry(a_fDeltaTime);
    m_pUnk80->UpdateEntry(a_fDeltaTime);
    if (m_iPulsing == 1)
        UpdatePulse(a_fDeltaTime);
}

TINT AGUISaveSlot::Unk14(const TUINT32 *a_puiFlags) { return AGUIMenuEntry::Unk14(a_puiFlags); }

void AGUISaveSlot::SetSecondText(const TWCHAR *a_wszText)
{
    m_pUnk88->SetText(a_wszText);
    TFLOAT fWidth, fHeight;
    m_pUnk88->GetDimensions(fWidth, fHeight);
    m_pUnk88->SetDimensions(m_pUnk88->m_oStyle.m_pFont->GetWidth(a_wszText, 1.0f) *
                                AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk5C,
                            fHeight * AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk5C);
}

void AGUISaveSlot::SetUsed(TINT a_iUnk)
{
    if (a_iUnk != 1) {
        m_pUnk6C->RemoveFromParent();
        m_pUnk78->RemoveFromParent();
        m_pUnk7C->SetEnabled(TFALSE);
        m_pUnk80->SetEnabled(TFALSE);
    }
}

void AGUISaveSlot::UpdatePulse(TFLOAT a_fDeltaTime)
{
    if (m_iUnkB8 == 1 && m_iGrowing == 0 && m_fScale < AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk78)
        return;
    if (m_iGrowing == 1)
        m_fScale += a_fDeltaTime * AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk6C;
    else
        m_fScale -= a_fDeltaTime * AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk6C;
    if (m_fScale > AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk74)
        m_iGrowing = 0;
    if (m_fScale < AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk70)
        m_iGrowing = 1;
    TMath::Clip(m_fScale, AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk70, AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk74);
    SetEntryScale(m_fScale);
}

void AGUISaveSlot::StopPulse()
{
    m_iPulsing = 0;
    m_iGrowing = 1;
    m_fScale = AHudData::ms_pSingleton->m_pSaveSlots->m_fUnk5C;
    SetEntryScale(m_fScale);
}

void AGUISaveSlot::SetEntryScale(TFLOAT a_fScale)
{
    T2GUITransform *pTransform = &m_oTransform;
    TFLOAT fX = pTransform->m_aVectors[2].x;
    TFLOAT fY = pTransform->m_aVectors[2].y;
    m_oTransform.SetIdentity();
    pTransform->m_aVectors[2].x = fX;
    pTransform->m_aVectors[2].y = fY;
    pTransform->Scale(a_fScale, a_fScale);
}

// ---- three more menu entries: the small functions ----

AGUISpinEntry::AGUISpinEntry()
    : m_pHolder(TNULL), m_pPicture(TNULL), m_pPictureBox(TNULL), m_pText1(TNULL), m_pText2(TNULL), m_fUnk6C(0.0f), m_iSelected(0),
      m_fAlpha(0.0f), m_uiColour(0xFF), m_iTurning(0)
{
}

AGUISpinEntry::~AGUISpinEntry()
{
    TFree(m_wszText);
    TFree(m_wszText2);
    if (m_pPicture) {
        m_pPicture->RemoveFromParent();
        if (m_pPicture)
            delete m_pPicture;
        m_pPicture = TNULL;
    }
    if (m_pPictureBox) {
        m_pPictureBox->RemoveFromParent();
        if (m_pPictureBox)
            delete m_pPictureBox;
        m_pPictureBox = TNULL;
    }
    if (m_pText2) {
        m_pText2->RemoveFromParent();
        if (m_pText2)
            delete m_pText2;
        m_pText2 = TNULL;
    }
    if (m_pText1) {
        m_pText1->RemoveFromParent();
        if (m_pText1)
            delete m_pText1;
        m_pText1 = TNULL;
    }
    if (m_pHolder) {
        m_pHolder->RemoveFromParent();
        if (m_pHolder)
            delete m_pHolder;
        m_pHolder = TNULL;
    }
}

// 26 instructions off: the original stores the first record's default colours
// through the record's address register, like plain TUINT32 fields, and the
// second record's through the stack pointer, like TColor fields (one record of
// each kind matches).
void AGUISpinEntry::Init(const AGUISpinEntryRecord *a_pRecord)
{
    m_wszText = TStringManager::String16Duplicate(a_pRecord->m_wszText, -1);
    m_wszText2 = TStringManager::String16Duplicate(a_pRecord->m_wszText2, -1);
    TUnk8019565C3C *pColours = AHudData::ms_pSingleton->m_pSaveSlots;
    m_fUnk6C = a_pRecord->m_fUnk20;
    TUINT32 uiSelected = Unk7F211480Colour(pColours->m_fUnk34, pColours->m_fUnk38, pColours->m_fUnk3C, 1.0f);
    m_uiColour = Unk7F211480Colour(pColours->m_fUnk28, pColours->m_fUnk2C, pColours->m_fUnk30, 1.0f);
    m_fAlpha = a_pRecord->m_fAlpha;
    TFLOAT fWidth = a_pRecord->m_fWidth;
    TFLOAT fHeight = a_pRecord->m_pFont->GetLineHeight();

    m_pText1 = new AGUIMenuButton();
    AGUIMenuButtonRecord oText;
    oText.m_pFont = a_pRecord->m_pFont;
    oText.m_wszText = m_wszText;
    oText.m_fWidth = a_pRecord->m_pFont->GetWidth(a_pRecord->m_wszText, 1.0f);
    oText.m_uiUnk14 = a_pRecord->m_uiUnk10;
    oText.m_uiUnk18 = a_pRecord->m_uiUnk0C;
    oText.m_uiUnk1C = m_uiColour;
    oText.m_uiUnk20 = uiSelected;
    oText.m_fScale = a_pRecord->m_fScale;
    oText.m_fSelectedScale = a_pRecord->m_fScaleSelected;
    m_pText1->Create(&oText);
    m_pText1->SetAttachment(3, 3);
    m_pText1->SetDimensions(oText.m_fWidth, oText.m_pFont->GetLineHeight());
    m_pText1->SetEnabled(TTRUE);
    m_pText1->m_iUnkEC = 1;

    m_pText2 = new AGUIMenuButton();
    AGUIMenuButtonRecord oText2;
    oText2.m_pFont = a_pRecord->m_pFont2;
    oText2.m_wszText = m_wszText2;
    oText2.m_fWidth = a_pRecord->m_pFont2->GetWidth(a_pRecord->m_wszText2, 1.0f);
    oText2.m_uiUnk14 = a_pRecord->m_uiUnk10;
    oText2.m_uiUnk18 = a_pRecord->m_uiUnk0C;
    oText2.m_uiUnk1C = m_uiColour;
    oText2.m_uiUnk20 = uiSelected;
    oText2.m_fScale = a_pRecord->m_fScale;
    oText2.m_fSelectedScale = a_pRecord->m_fScaleSelected;
    m_pText2->Create(&oText2);
    m_pText2->SetAttachment(8, 6);
    m_pText2->SetDimensions(oText2.m_fWidth, oText2.m_pFont->GetLineHeight());
    m_pText2->SetEnabled(TTRUE);
    m_pText2->m_iUnkEC = 1;

    if (a_pRecord->m_pSection) {
        m_pPicture = new T2GUIRectangle();
        m_pPicture->Create(a_pRecord->m_pSection->GetWidth(), a_pRecord->m_pSection->GetHeight());
        m_pPicture->SetMaterial(a_pRecord->m_pSection);
        m_pPicture->SetAttachment(4, 4);
        m_pPicture->m_uiFlags |= 1;
        m_pPicture->m_oTransform.Scale(0.75f, 0.75f);
        m_pPictureBox = new T2GUIRectangle();
        m_pPictureBox->Create(a_pRecord->m_pSection->GetWidth(), a_pRecord->m_pSection->GetHeight());
        m_pPictureBox->SetAttachment(8, 6);
        m_pPictureBox->m_iColour = 0;
        m_pPictureBox->m_uiFlags |= 1;
        m_pPictureBox->m_oTransform.Scale(0.75f, 0.75f);
    }

    m_pHolder = new T2GUIRectangle();
    m_pHolder->Create(fWidth, fHeight);
    m_pHolder->SetAttachment(4, 4);
    m_pHolder->m_iColour = 0;
    m_pHolder->m_uiFlags |= 1;
    if (m_pPictureBox) {
        m_pPictureBox->AddChildTail(m_pPicture);
        m_pText2->AddChildTail(m_pPictureBox);
    }
    m_pText1->AddChildTail(m_pText2);
    m_pHolder->AddChildTail(m_pText1);
    AddChildTail(m_pHolder);
}

void AGUISpinEntry::Highlight()
{
    AGUIMenuEntry::Highlight();
    m_iSelected = 1;
    m_pText1->Highlight();
    m_pText2->Highlight();
    m_pText1->SetAlpha(1.0f);
    m_pText2->SetAlpha(1.0f);
    if (m_pPicture) {
        m_pPicture->m_iColour = -1;
        m_pPicture->SetAlpha(1.0f);
        m_iTurning = 1;
    }
}

void AGUISpinEntry::Unhighlight()
{
    AGUIMenuEntry::Unhighlight();
    m_iSelected = 0;
    m_pText1->Unhighlight();
    m_pText2->Unhighlight();
    m_pText1->SetAlpha(m_fAlpha);
    m_pText2->SetAlpha(m_fAlpha);
    if (m_pPicture) {
        m_pPicture->m_iColour = m_uiColour;
        m_pPicture->SetAlpha(m_fAlpha);
        StopSpin();
    }
}

void AGUISpinEntry::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
    m_pText1->SetEnabled(a_bEnabled);
    m_pText2->SetEnabled(a_bEnabled);
}

void AGUISpinEntry::Render() { T2GUIElement::Render(); }

TFLOAT AGUISpinEntry::Unk17() { return m_fUnk6C; }

TFLOAT AGUISpinEntry::Unk18() { return m_fUnk6C; }

void AGUISpinEntry::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pHolder->GetDimensions(a_rfWidth, a_rfHeight);
}

void AGUISpinEntry::UpdateEntry(TFLOAT a_fDeltaTime)
{
    AGUIMenuEntry::UpdateEntry(a_fDeltaTime);
    if (m_pPicture && m_iTurning == 1)
        UpdateSpin(a_fDeltaTime);
}

TINT AGUISpinEntry::Unk14(const TUINT32 *a_puiFlags) { return AGUIMenuEntry::Unk14(a_puiFlags); }

void AGUISpinEntry::UpdateSpin(TFLOAT a_fDeltaTime)
{
    m_pPicture->m_oTransform.Rotate(AHudData::ms_pSingleton->m_pSaveSlots->m_fSaveSlotSpin * a_fDeltaTime * 0.017453294f);
}

void AGUISpinEntry::StopSpin()
{
    m_iTurning = 0;
    m_pPicture->m_oTransform.SetIdentity();
    m_pPicture->m_oTransform.Scale(0.75f, 0.75f);
}
