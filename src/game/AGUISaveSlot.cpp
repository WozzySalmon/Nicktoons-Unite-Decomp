// Unit 0x7F211D54-0x7F213E64: AGUISaveSlot.
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/ACreditsLine.h"
#include "game/APlasmaBackground.h"
#include "game/TUnk7F219FDC.h"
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

extern TCHAR lbl_800A5004[];

AGUISaveSlot::AGUISaveSlot()
    : m_pUnk64(TNULL), m_pUnk68(TNULL), m_pUnk6C(TNULL), m_pUnk70(TNULL), m_pUnk74(TNULL), m_pUnk78(TNULL),
      m_pUnk7C(TNULL), m_pUnk80(TNULL), m_pUnk84(TNULL), m_pUnk88(TNULL), m_fUnk8C(0.0f), m_fUnk90(0.0f),
      m_iUnk94(0), m_fAlpha(0.0f), m_pUnk9C(TNULL), m_pUnkA0(TNULL), m_fScale(1.0f), m_iGrowing(1), m_iPulsing(0),
      m_iUnkB8(1)
{
}

AGUISaveSlot::~AGUISaveSlot()
{
    TFree(m_wszUnkA4);
    TFree(m_wszUnkA8);
    if (m_pUnkA0) {
        m_pUnkA0->RemoveFromParent();
        if (m_pUnkA0)
            delete m_pUnkA0;
        m_pUnkA0 = TNULL;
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
    m_pUnk68->Create(fWidth * AHudData::ms_pSingleton->m_pUnk3C->m_fUnk68, fHeight);
    m_pUnk68->SetAttachment(3, 3);
    m_pUnk68->m_iUnk3C = 0;
    m_pUnk68->m_uiFlags |= 1;

    m_pUnk84 = new AGUIMenuButton();
    AGUIMenuButtonRecord oText;
    oText.m_pFont = a_pRecord->m_p08;
    oText.m_wszText = m_wszUnkA4;
    oText.m_fUnk24 = a_pRecord->m_p08->GetWidth(a_pRecord->m_wsz30, 1.0f);
    TFLOAT fHalf = fHeight * 0.5f;
    oText.m_uiUnk20 = a_pRecord->m_ui28;
    oText.m_uiUnk14 = a_pRecord->m_ui20;
    oText.m_uiUnk18 = a_pRecord->m_ui1C;
    oText.m_uiUnk1C = a_pRecord->m_ui1C;
    oText.m_fUnk0C = a_pRecord->m_f5C;
    oText.m_fUnk10 = a_pRecord->m_f60;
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

    TFLOAT fRight = fWidth * (1.0f - AHudData::ms_pSingleton->m_pUnk3C->m_fUnk68);
    m_pUnk70 = new T2GUIRectangle();
    m_pUnk70->Create(fRight, fHeight);
    m_pUnk70->SetAttachment(5, 5);
    m_pUnk70->m_iUnk3C = 0;
    m_pUnk70->m_uiFlags |= 1;
    m_pUnk74 = new T2GUIRectangle();
    m_pUnk74->Create(fRight, fHalf);
    m_pUnk74->SetAttachment(1, 1);
    m_pUnk74->m_iUnk3C = 0;
    m_pUnk74->m_uiFlags |= 1;
    m_pUnk78 = new T2GUIRectangle();
    m_pUnk78->Create(fRight, fHalf);
    m_pUnk78->SetAttachment(7, 7);
    m_pUnk78->m_iUnk3C = 0;
    m_pUnk78->m_uiFlags |= 1;

    m_pUnk88 = new AGUIMenuButton();
    AGUIMenuButtonRecord oText2;
    oText2.m_pFont = a_pRecord->m_p04;
    oText2.m_wszText = m_wszUnkA8;
    oText2.m_fUnk24 = a_pRecord->m_p04->GetWidth(a_pRecord->m_wsz34, 1.0f);
    oText2.m_uiUnk20 = a_pRecord->m_ui28;
    oText2.m_uiUnk14 = a_pRecord->m_ui20;
    oText2.m_uiUnk18 = a_pRecord->m_ui1C;
    oText2.m_uiUnk1C = a_pRecord->m_ui1C;
    oText2.m_fUnk0C = a_pRecord->m_f5C;
    oText2.m_fUnk10 = a_pRecord->m_f60;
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
    pTransform->SetTranslation(pTransform->m_aVectors[2].x + AHudData::ms_pSingleton->m_pUnk3C->m_fUnk64, pTransform->m_aVectors[2].y);

    m_pUnk64 = new T2GUIRectangle();
    m_pUnk64->Create(fWidth, fHeight);
    m_pUnk64->SetAttachment(4, 4);
    m_pUnk64->m_iUnk3C = 0;
    m_pUnk64->m_uiFlags |= 1;
    m_pUnk9C = new T2GUIRectangle();
    m_pUnk9C->Create(fWidth * 1.2f, fHeight * 1.5f);
    m_pUnk9C->SetAttachment(4, 4);
    m_pUnk9C->m_iUnk3C = 0;
    m_pUnk9C->m_uiFlags |= 1;

    m_pUnkA0 = new AGUIFrame(0xFFFFFF7F, 0xFF, 1, 1, (const TCHAR **)lbl_800A5004);
    m_pUnkA0->m_fUnkA8 = AHudData::ms_pSingleton->m_pUnk3C->m_fUnk84;
    TUnk8019565C3C *pColours = AHudData::ms_pSingleton->m_pUnk3C;
    m_pUnkA0->SetColourB(Unk7F211480Colour(pColours->m_afUnk88[0], pColours->m_afUnk88[1], pColours->m_afUnk88[2], 1.0f));
    m_pUnk9C->AddChildTail(m_pUnkA0);
    m_pUnk64->AddChildTail(m_pUnk68);
    m_pUnk64->AddChildTail(m_pUnk70);
    AddChildTail(m_pUnk9C);
    AddChildTail(m_pUnk64);
    SetEnabled(TTRUE);
    m_uiFlags |= 1;

    TFLOAT fScale = AHudData::ms_pSingleton->m_pUnk3C->m_fUnk5C;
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
    m_iUnk94 = 1;
    m_pUnk84->Highlight();
    m_pUnk88->Highlight();
    m_pUnk7C->Highlight();
    m_pUnk80->Highlight();
    m_pUnkA0->SetColourA(0xFFFFFFFF);
    m_pUnkA0->SetGlowAlpha(1.0f);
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
    m_iUnk94 = 0;
    m_pUnk84->Unhighlight();
    m_pUnk88->Unhighlight();
    m_pUnk7C->Unhighlight();
    m_pUnk80->Unhighlight();
    TFLOAT fFrameAlpha = 0.5f;
    m_pUnkA0->SetColourA(0xFFFFFF7F);
    m_pUnkA0->SetGlowAlpha(fFrameAlpha);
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
    a_rfWidth = fWidth * AHudData::ms_pSingleton->m_pUnk3C->m_fUnk5C;
    a_rfHeight = fHeight * AHudData::ms_pSingleton->m_pUnk3C->m_fUnk5C;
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
                                AHudData::ms_pSingleton->m_pUnk3C->m_fUnk5C,
                            fHeight * AHudData::ms_pSingleton->m_pUnk3C->m_fUnk5C);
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
    if (m_iUnkB8 == 1 && m_iGrowing == 0 && m_fScale < AHudData::ms_pSingleton->m_pUnk3C->m_fUnk78)
        return;
    if (m_iGrowing == 1)
        m_fScale += a_fDeltaTime * AHudData::ms_pSingleton->m_pUnk3C->m_fUnk6C;
    else
        m_fScale -= a_fDeltaTime * AHudData::ms_pSingleton->m_pUnk3C->m_fUnk6C;
    if (m_fScale > AHudData::ms_pSingleton->m_pUnk3C->m_fUnk74)
        m_iGrowing = 0;
    if (m_fScale < AHudData::ms_pSingleton->m_pUnk3C->m_fUnk70)
        m_iGrowing = 1;
    TMath::Clip(m_fScale, AHudData::ms_pSingleton->m_pUnk3C->m_fUnk70, AHudData::ms_pSingleton->m_pUnk3C->m_fUnk74);
    SetEntryScale(m_fScale);
}

void AGUISaveSlot::StopPulse()
{
    m_iPulsing = 0;
    m_iGrowing = 1;
    m_fScale = AHudData::ms_pSingleton->m_pUnk3C->m_fUnk5C;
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
    : m_pUnk58(TNULL), m_pUnk5C(TNULL), m_pUnk60(TNULL), m_pUnk64(TNULL), m_pUnk68(TNULL), m_fUnk6C(0.0f), m_iUnk70(0),
      m_fAlpha(0.0f), m_uiColour(0xFF), m_iUnk84(0)
{
}

AGUISpinEntry::~AGUISpinEntry()
{
    TFree(m_wszText);
    TFree(m_wszText2);
    if (m_pUnk5C) {
        m_pUnk5C->RemoveFromParent();
        if (m_pUnk5C)
            delete m_pUnk5C;
        m_pUnk5C = TNULL;
    }
    if (m_pUnk60) {
        m_pUnk60->RemoveFromParent();
        if (m_pUnk60)
            delete m_pUnk60;
        m_pUnk60 = TNULL;
    }
    if (m_pUnk68) {
        m_pUnk68->RemoveFromParent();
        if (m_pUnk68)
            delete m_pUnk68;
        m_pUnk68 = TNULL;
    }
    if (m_pUnk64) {
        m_pUnk64->RemoveFromParent();
        if (m_pUnk64)
            delete m_pUnk64;
        m_pUnk64 = TNULL;
    }
    if (m_pUnk58) {
        m_pUnk58->RemoveFromParent();
        if (m_pUnk58)
            delete m_pUnk58;
        m_pUnk58 = TNULL;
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
    TUnk8019565C3C *pColours = AHudData::ms_pSingleton->m_pUnk3C;
    m_fUnk6C = a_pRecord->m_fUnk20;
    TUINT32 uiSelected = Unk7F211480Colour(pColours->m_fUnk34, pColours->m_fUnk38, pColours->m_fUnk3C, 1.0f);
    m_uiColour = Unk7F211480Colour(pColours->m_fUnk28, pColours->m_fUnk2C, pColours->m_fUnk30, 1.0f);
    m_fAlpha = a_pRecord->m_fAlpha;
    TFLOAT fWidth = a_pRecord->m_fWidth;
    TFLOAT fHeight = a_pRecord->m_pFont->GetLineHeight();

    m_pUnk64 = new AGUIMenuButton();
    AGUIMenuButtonRecord oText;
    oText.m_pFont = a_pRecord->m_pFont;
    oText.m_wszText = m_wszText;
    oText.m_fUnk24 = a_pRecord->m_pFont->GetWidth(a_pRecord->m_wszText, 1.0f);
    oText.m_uiUnk14 = a_pRecord->m_uiUnk10;
    oText.m_uiUnk18 = a_pRecord->m_uiUnk0C;
    oText.m_uiUnk1C = m_uiColour;
    oText.m_uiUnk20 = uiSelected;
    oText.m_fUnk0C = a_pRecord->m_fScale;
    oText.m_fUnk10 = a_pRecord->m_fScaleSelected;
    m_pUnk64->Create(&oText);
    m_pUnk64->SetAttachment(3, 3);
    m_pUnk64->SetDimensions(oText.m_fUnk24, oText.m_pFont->GetLineHeight());
    m_pUnk64->SetEnabled(TTRUE);
    m_pUnk64->m_iUnkEC = 1;

    m_pUnk68 = new AGUIMenuButton();
    AGUIMenuButtonRecord oText2;
    oText2.m_pFont = a_pRecord->m_pFont2;
    oText2.m_wszText = m_wszText2;
    oText2.m_fUnk24 = a_pRecord->m_pFont2->GetWidth(a_pRecord->m_wszText2, 1.0f);
    oText2.m_uiUnk14 = a_pRecord->m_uiUnk10;
    oText2.m_uiUnk18 = a_pRecord->m_uiUnk0C;
    oText2.m_uiUnk1C = m_uiColour;
    oText2.m_uiUnk20 = uiSelected;
    oText2.m_fUnk0C = a_pRecord->m_fScale;
    oText2.m_fUnk10 = a_pRecord->m_fScaleSelected;
    m_pUnk68->Create(&oText2);
    m_pUnk68->SetAttachment(8, 6);
    m_pUnk68->SetDimensions(oText2.m_fUnk24, oText2.m_pFont->GetLineHeight());
    m_pUnk68->SetEnabled(TTRUE);
    m_pUnk68->m_iUnkEC = 1;

    if (a_pRecord->m_pSection) {
        m_pUnk5C = new T2GUIRectangle();
        m_pUnk5C->Create(a_pRecord->m_pSection->GetWidth(), a_pRecord->m_pSection->GetHeight());
        m_pUnk5C->SetMaterial(a_pRecord->m_pSection);
        m_pUnk5C->SetAttachment(4, 4);
        m_pUnk5C->m_uiFlags |= 1;
        m_pUnk5C->m_oTransform.Scale(0.75f, 0.75f);
        m_pUnk60 = new T2GUIRectangle();
        m_pUnk60->Create(a_pRecord->m_pSection->GetWidth(), a_pRecord->m_pSection->GetHeight());
        m_pUnk60->SetAttachment(8, 6);
        m_pUnk60->m_iUnk3C = 0;
        m_pUnk60->m_uiFlags |= 1;
        m_pUnk60->m_oTransform.Scale(0.75f, 0.75f);
    }

    m_pUnk58 = new T2GUIRectangle();
    m_pUnk58->Create(fWidth, fHeight);
    m_pUnk58->SetAttachment(4, 4);
    m_pUnk58->m_iUnk3C = 0;
    m_pUnk58->m_uiFlags |= 1;
    if (m_pUnk60) {
        m_pUnk60->AddChildTail(m_pUnk5C);
        m_pUnk68->AddChildTail(m_pUnk60);
    }
    m_pUnk64->AddChildTail(m_pUnk68);
    m_pUnk58->AddChildTail(m_pUnk64);
    AddChildTail(m_pUnk58);
}

void AGUISpinEntry::Highlight()
{
    AGUIMenuEntry::Highlight();
    m_iUnk70 = 1;
    m_pUnk64->Highlight();
    m_pUnk68->Highlight();
    m_pUnk64->SetAlpha(1.0f);
    m_pUnk68->SetAlpha(1.0f);
    if (m_pUnk5C) {
        m_pUnk5C->m_iUnk3C = -1;
        m_pUnk5C->SetAlpha(1.0f);
        m_iUnk84 = 1;
    }
}

void AGUISpinEntry::Unhighlight()
{
    AGUIMenuEntry::Unhighlight();
    m_iUnk70 = 0;
    m_pUnk64->Unhighlight();
    m_pUnk68->Unhighlight();
    m_pUnk64->SetAlpha(m_fAlpha);
    m_pUnk68->SetAlpha(m_fAlpha);
    if (m_pUnk5C) {
        m_pUnk5C->m_iUnk3C = m_uiColour;
        m_pUnk5C->SetAlpha(m_fAlpha);
        StopSpin();
    }
}

void AGUISpinEntry::SetEnabled(TBOOL a_bEnabled)
{
    m_bEnabled = a_bEnabled;
    m_pUnk64->SetEnabled(a_bEnabled);
    m_pUnk68->SetEnabled(a_bEnabled);
}

void AGUISpinEntry::Render() { T2GUIElement::Render(); }

TFLOAT AGUISpinEntry::Unk17() { return m_fUnk6C; }

TFLOAT AGUISpinEntry::Unk18() { return m_fUnk6C; }

void AGUISpinEntry::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_pUnk58->GetDimensions(a_rfWidth, a_rfHeight);
}

void AGUISpinEntry::UpdateEntry(TFLOAT a_fDeltaTime)
{
    AGUIMenuEntry::UpdateEntry(a_fDeltaTime);
    if (m_pUnk5C && m_iUnk84 == 1)
        UpdateSpin(a_fDeltaTime);
}

TINT AGUISpinEntry::Unk14(const TUINT32 *a_puiFlags) { return AGUIMenuEntry::Unk14(a_puiFlags); }

void AGUISpinEntry::UpdateSpin(TFLOAT a_fDeltaTime)
{
    m_pUnk5C->m_oTransform.Rotate(AHudData::ms_pSingleton->m_pUnk3C->m_fUnk7C * a_fDeltaTime * 0.017453294f);
}

void AGUISpinEntry::StopSpin()
{
    m_iUnk84 = 0;
    m_pUnk5C->m_oTransform.SetIdentity();
    m_pUnk5C->m_oTransform.Scale(0.75f, 0.75f);
}
