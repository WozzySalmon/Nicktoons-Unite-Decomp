#ifndef GAME_AGUIMENU_H
#define GAME_AGUIMENU_H

#include "toshi/TInputInterface.h"
#include "toshi/TColor.h"
#include "game/T2GUIElement.h"
#include "game/AGUIPictureEntry.h"
#include "game/AGUIMenuButton.h"
#include "game/AMenuFont.h"
#include "game/TLevelEntry.h"
#include "game/T2GUITextBox.h"
#include "game/AGUIFrame.h"
#include "toshi/TString16.h"
#include "toshi/T2Vector.h"
#include "game/AButtonHintTexts.h"
#include "game/AGUIHighlightBar.h"

// The front end's menu (AGUIMenu), its entries and the records they are
// built from, with the functions that fill them. Split from
// game/AGoddardSlotSelect.h: the record constructors' L"" is in the .rodata
// of every unit that includes this, and the slot-select class's "" only in
// the units that include that (game/AConceptArtScreen.cpp has the first only).

class PPropertyValue;
class T2GUITextureSection;

// The huddata colour block at AHudData+0x3C.
class AHudSaveSlotData {
public:
    TFLOAT m_fBarRed, m_fBarGreen, m_fBarBlue, m_fBarAlpha;
    TFLOAT m_fChosenTextRed, m_fChosenTextGreen, m_fChosenTextBlue, m_fIdleTextRed;
    TFLOAT m_fIdleTextGreen, m_fIdleTextBlue, m_fTextRed, m_fTextGreen;
    TFLOAT m_fTextBlue, m_fSelectedTextRed, m_fSelectedTextGreen, m_fSelectedTextBlue;
    TFLOAT m_fSlotWidth, m_fTextScale, m_fSelectedTextScale, m_fMarginTop;
    TFLOAT m_fMarginBottom, m_fNameScale, m_fAlpha, m_fSecondTextScale, m_fMenuMargin;
    TFLOAT m_fNameOffsetX, m_fLeftPart, m_fPulseSpeed, m_fPulseMin, m_fPulseMax, m_fPulseStop;
    TFLOAT m_fSaveSlotSpin; // 0x7C: the save slot entry's picture's turning speed
    TFLOAT m_fExtraHeight;
    TFLOAT m_fBorderScale;             // 0x84: the save slot entry's frame's 0xA8
    TFLOAT m_afSaveSlotGlow[3];         // 0x88: its glow colour (red, green, blue, 0 to 1)
};

class AGUIHighlightBar;
class AGUIMenuEntry;

// One slot of the menu's entry array (12 bytes).
struct AGUIMenuSlot {
    AGUIMenuSlot() { m_pEntry = TNULL; }

    void (*m_pCallback)(void *); // 0x0
    void *m_pData;               // 0x4
    AGUIMenuEntry *m_pEntry;      // 0x8
};

class T2GUIRectangle;

// What AGUIMenu::AddToggleEntry builds a menu's on/off entry from (0x30 bytes). The
// empty texts are a 4-byte L"" in the original's .rodata (GCC's wchar_t),
// first in the string pool of the unit that builds one.
struct AGUIMenuToggleRecord {
    AGUIMenuToggleRecord()
    {
        m_pFont = TNULL;
        m_pMaterial = TNULL;
        m_wszTitle = (const TWCHAR *)L"";
        m_wszOn = (const TWCHAR *)L"";
        m_wszOff = (const TWCHAR *)L"";
        m_fTextScale = 1.0f;
        m_fHeightScale = 1.25f;
        m_fPictureWidth = 0.0f;
        m_fWidth = 0.0f;
        m_fMargin = 0.0f;
        m_iValue = 0;
    }

    AMenuFont *m_pFont;     // 0x0
    T2GUITextureSection *m_pMaterial; // 0x4
    TUINT32 m_uiColour;        // 0x8
    const TWCHAR *m_wszTitle;  // 0xC
    const TWCHAR *m_wszOn;     // 0x10
    const TWCHAR *m_wszOff;    // 0x14
    TFLOAT m_fTextScale;           // 0x18
    TFLOAT m_fHeightScale;           // 0x1C
    TFLOAT m_fPictureWidth;           // 0x20
    TFLOAT m_fWidth;           // 0x24
    TFLOAT m_fMargin;           // 0x28
    TINT m_iValue;             // 0x2C
};

// A menu's on/off entry (0x84 bytes, constructor AGUIMenuToggle::AGUIMenuToggle, code in
// game/AGUIMenuToggle.cpp; vtable _vt.14AGUIMenuToggle): a picture entry
// (AGUIPictureEntry) with five more elements.
class AGUIMenuToggle : public AGUIPictureEntry {
public:
    AGUIMenuToggle();
    virtual ~AGUIMenuToggle();
    virtual void Render();
    virtual void Highlight();
    virtual void Unhighlight();
    virtual void SetEnabled(TBOOL a_bEnabled);
    virtual void UpdateEntry(TFLOAT a_fUnk);
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual TINT HandleButtons(const TUINT32 *a_puiFlags);
    virtual TFLOAT GetMarginTop();
    virtual TFLOAT GetMarginBottom();

    // Sets the entry up from a record.
    void Create(const struct AGUIMenuToggleRecord &a_rEntry);
    // Sets the value (0 or 1).
    void SetValue(TINT a_iValue, TINT a_iUnk);

    T2GUIRectangle *m_pFrame;    // 0x64: the frame of the title and values
    T2GUIRectangle *m_pValueFrame;    // 0x68: the frame of the two values
    AGUIMenuButton *m_pTitle;    // 0x6C: the title text
    AGUIMenuButton *m_pValue0;    // 0x70: the text of the 0 value
    AGUIMenuButton *m_pValue1;    // 0x74: the text of the 1 value
    TFLOAT m_fEntryMargin;           // 0x78
    TINT m_iValue;             // 0x7C
    TINT m_iIsHighlighted;             // 0x80
};

class AGUIMenuSlider;

// What AGUIMenu::AddSliderEntry builds a slider entry (AGUIMenuSlider, in
// game/AGUISpinEntry.h) from (0x4C bytes; read by its Init).
struct AGUIMenuSliderRecord {
    AGUIMenuSliderRecord()
    {
        m_pBarPicture = TNULL;
        m_pKnobPicture = TNULL;
        m_pTrackPicture = TNULL;
        m_pLeftEndPicture = TNULL;
        m_pRightEndPicture = TNULL;
        m_fMargin = 0.0f;
        m_uiSelectedColour = Unk7F211480Colour(0.0f, 1.0f, 0.0f, 1.0f);
        m_uiKnobColour = Unk7F211480Colour(1.0f, 1.0f, 0.0f, 1.0f);
        m_uiDisabledColour = Unk7F211480Colour(0.0f, 1.0f, 1.0f, 1.0f);
        m_uiKnobSelectedColour = Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f);
        m_uiBarColour = Unk7F211480Colour(0.0f, 0.5f, 0.0f, 1.0f);
        m_fTrackLength = 0.0f;
        m_fBarWidth = 0.0f;
        m_fTextWidth = 0.0f;
        m_fLabelWidth = 0.0f;
        m_wszLabel = (const TWCHAR *)L"";
        m_pFont = AMenuFont::ms_pMediumFont;
        m_fTextScale = 1.0f;
        m_fScale = 1.2f;
    }

    T2GUITextureSection *m_pBarPicture; // 0x00: the bar
    T2GUITextureSection *m_pKnobPicture; // 0x04
    T2GUITextureSection *m_pTrackPicture; // 0x08: the track's pictures
    T2GUITextureSection *m_pLeftEndPicture; // 0x0C
    T2GUITextureSection *m_pRightEndPicture; // 0x10
    TFLOAT m_fMargin;            // 0x14: the slider's 0x8C
    TUINT32 m_uiSelectedColour;          // 0x18
    TUINT32 m_uiKnobColour;          // 0x1C: the knob's when not selected
    TUINT32 m_uiDisabledColour;          // 0x20
    TUINT32 m_uiKnobSelectedColour;          // 0x24: the knob's when selected
    TUINT32 m_uiBarColour;          // 0x28: the bar's
    TFLOAT m_fTrackLength;            // 0x2C
    TFLOAT m_fBarWidth;            // 0x30
    TFLOAT m_fTextWidth;            // 0x34
    TFLOAT m_fLabelWidth;            // 0x38
    const TWCHAR *m_wszLabel;   // 0x3C
    AMenuFont *m_pFont;      // 0x40
    TFLOAT m_fTextScale;            // 0x44
    TFLOAT m_fScale;            // 0x48: of the font's line height
};

// The menu built at AGUIMenu::AGUIMenu (0x74 bytes); the vtable pointer is at 0x70,
// after the data. One class, no base: its constructor stores the vtable
// pointer before it builds the strings at 0x3C-0x5C.
// The menu's two floats at 0x18 (nothing reads them): an object with its own
// inline constructor. A float constant in an inlined function is loaded only
// after the stores before it, as the menu's constructor does.
struct TUnk7F20EFA4Unk18 {
    TUnk7F20EFA4Unk18() : m_fUnk00(0.0f), m_fUnk04(0.0f) {}

    TFLOAT m_fUnk00; // 0x0
    TFLOAT m_fUnk04; // 0x4
};

class AGUIMenu {
public:
    AGUIMenu(TINT a_iUnk0, T2GUIElement *a_pElement, TINT a_iUnk2, TINT a_iUnk3,
                 TUINT32 a_uiColour, TINT a_iUnk5, TFLOAT a_fUnk6,
                 TFLOAT a_fWidth, TFLOAT a_fHeight);
    virtual ~AGUIMenu();
    virtual TBOOL ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent);
    // Turns a button event into a command for ProcessCommand (slot 2).
    virtual TBOOL ProcessInput(const TInputInterface::InputEvent *a_pEvent);

    void SetMargins(TFLOAT a_f0, TFLOAT a_f1);
    // Adds a slider entry; choosing it calls a_pCallback(a_pData).
    AGUIMenuSlider *AddSliderEntry(const AGUIMenuSliderRecord *a_pRecord, void (*a_pCallback)(void *), void *a_pData);
    void ShowEntries(TINT a_bOn);
    void MoveHint(TFLOAT a_fUnk);
    // The command a button event stands for.
    static TINT GetCommand(const TInputInterface::InputEvent *a_pEvent);
    // Adds an on/off entry; choosing it calls a_pCallback(a_pData).
    AGUIMenuToggle *AddToggleEntry(const AGUIMenuToggleRecord &a_rEntry, void (*a_pCallback)(void *), void *a_pData);
    // Adds an entry (a text box, AGUIFramedText) showing a_wszText; choosing
    // it calls a_pCallback(a_pData). a_pFont TNULL: the menu's own.
    AGUIMenuEntry *AddTextEntry(const TWCHAR *a_wszText, void (*a_pCallback)(void *), void *a_pData,
                              AMenuFont *a_pFont, TFLOAT a_fUnk1, TFLOAT a_fUnk2);
    // The question dialog calls it (0, -1, 1) after adding its text.
    void SetEntryColour(TINT a_iUnk0, TINT a_iUnk1, TINT a_iUnk2);
    TINT Update(TFLOAT a_fDeltaTime);
    void Show(TINT a_bOn);
    AGUIMenuEntry *GetEntry(TINT a_iIndex);
    void SetHint(const TWCHAR *a_wszText);
    void SetScrollText(const AButtonHintTexts *a_pData);
    // Shows a subtitle (a text on a picture) below the title.
    void SetSubtitle(const TWCHAR *a_wszText, TUINT32 a_uiColour, TFLOAT a_fScale);
    void SetTitle(const TWCHAR *a_wszText, TUINT32 a_uiColour);
    void LayOut(TINT a_iUnk, TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4);
    // Adds a save slot's entry; choosing it calls a_pCallback(a_pData).
    class AGUISaveSlot *AddSaveSlotEntry(const struct AGUISaveSlotRecord *a_pRecord, void (*a_pCallback)(void *), void *a_pData);

    AGUIMenuSlot *m_pSlots; // 0x0
    TINT m_iCount;              // 0x4: the entries added
    TINT m_iCapacity;           // 0x8
    AGUIHighlightBar *m_pHighlightBar;      // 0xC: the highlight bar
    AMenuFont *m_pFont;      // 0x10
    TINT m_iInputFlags;              // 0x14
    TUnk7F20EFA4Unk18 m_oUnk18; // 0x18
    TFLOAT m_fUnk20;            // 0x20
    TFLOAT m_fUnselectedScale;            // 0x24
    TFLOAT m_fSelectedScale;            // 0x28
    T2GUITextBox *m_pTitleText;     // 0x2C
    T2GUITextBox *m_pSubtitleText;     // 0x30
    T2GUIRectangle *m_pSubtitleHolder;     // 0x34
    AGUIFrame *m_pTitle;     // 0x38: the title
    TString16 m_oSubtitle;         // 0x3C
    TString16 m_oSubtitleString;         // 0x48
    T2GUITextBox *m_pTitleBox;     // 0x54
    T2GUIRectangle *m_pTitleBar;     // 0x58
    TString16 m_oTitleString;         // 0x5C
    T2GUIElement *m_pHintRow;   // 0x68: the text record (AButtonHintRow)
    TINT m_iPlaysSound;              // 0x6C
};

// The 0x68-byte record a save slot's menu entry is built from
// (AGUIMenu::AddSaveSlotEntry). The empty texts are the 4-byte L"" (as in AGUIMenuToggleRecord).
struct AGUISaveSlotRecord {
    AGUISaveSlotRecord()
    {
        TUINT32 uiRed = Unk7F211480Colour(1.0f, 0.0f, 0.0f, 1.0f);
        TUINT32 uiWhite = Unk7F211480Colour(1.0f, 1.0f, 1.0f, 1.0f);
        TUINT32 uiGreen = Unk7F211480Colour(0.0f, 1.0f, 0.0f, 1.0f);
        m_pLargeFont = AMenuFont::ms_pMediumFont;
        m_pTitleFont = AMenuFont::ms_pMediumFont;
        m_pNameFont = AMenuFont::ms_pMediumFont;
        m_pSmallFont = AMenuFont::ms_pSingleton;
        m_pBarPicture = TNULL;
        m_pLevelIcon = TNULL;
        m_pLivesPicture = TNULL;
        m_uiTextColour = uiRed;
        m_uiSelectedColour = uiWhite;
        m_uiLivesSelectedColour = uiWhite;
        m_uiChosenColour = uiGreen;
        m_uiBarColour = uiGreen;
        m_wszName = (const TWCHAR *)L"";
        m_wszLevelName = (const TWCHAR *)L"";
        m_wszLives = (const TWCHAR *)L"";
        m_wszLivesMark = (const TWCHAR *)L"";
        m_wszPercent = (const TWCHAR *)L"";
        m_wszPercentMark = (const TWCHAR *)L"";
        m_fWidth = 0.0f;
        m_fMarginTop = 0.0f;
        m_fMarginBottom = 0.0f;
        m_fAlpha = 0.5f;
        m_fTextScale = 0.9f;
        m_fSelectedTextScale = 1.0f;
        m_fExtraHeight = 0.0f;
    }

    AMenuFont *m_pLargeFont, *m_pTitleFont, *m_pNameFont, *m_pSmallFont; // fonts
    T2GUITextureSection *m_pBarPicture, *m_pLevelIcon, *m_pLivesPicture;         // materials
    TUINT32 m_uiTextColour, m_uiSelectedColour, m_uiLivesSelectedColour, m_uiChosenColour, m_uiBarColour;
    const TWCHAR *m_wszName, *m_wszLevelName, *m_wszLives, *m_wszLivesMark, *m_wszPercent, *m_wszPercentMark;
    TFLOAT m_fWidth, m_fMarginTop, m_fMarginBottom, m_fNameScale, m_fAlpha, m_fTextScale, m_fSelectedTextScale, m_fExtraHeight;
};

// Writes text a_iText into a_wszOut (a_iSize characters), formatted with a_rValue.
void FormatTagsValue(TWCHAR *a_wszOut, TINT a_iSize, TINT a_iText, const PPropertyValue &a_rValue) __asm__("FormatTags__FPUsiiRC14PPropertyValue");
// Copies text a_iText into a_wszOut (a_iSize characters).
void FormatTags(TWCHAR *a_wszOut, TINT a_iSize, TINT a_iText) __asm__("FormatTags__FPUsii");
// A level's name text and icon material name (game/ASaveSlotScreen.cpp).
TINT GetLevelText(TINT a_iLevel);
const TCHAR *GetLevelIcon(TINT a_iLevel);
T2GUITextureSection *T2GUITextureSectionManager_GetTextureSection(const TCHAR *a_szName) __asm__("GetTextureSection__26T2GUITextureSectionManagerPCc");

#endif
