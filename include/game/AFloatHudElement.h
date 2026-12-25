#ifndef GAME_AFLOATHUDELEMENT_H
#define GAME_AFLOATHUDELEMENT_H

#include "game/AHudElement.h"
#include "game/AApplication.h"
#include "toshi/TKernelInterface.h"
#include "game/AFriendEntity.h"
#include "game/ANTWorldEntity.h"
#include "game/ANTCharEntity.h"
#include "game/AEnemy.h"
#include "game/ALetterBoxHudElement.h"
#include "game/APictureHudElement.h"
#include "game/ABossBarHudElement.h"
#include "game/AFleabotBossBar.h"
#include "game/ACounterHudElement.h"
#include "game/T2GUIElement.h"
#include "game/AInGameHud.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TEvent.h"
#include "toshi/TGUIColour.h"
#include "toshi/TGUIDisplayContext.h"
#include "toshi/TGUIRectangle.h"
#include "toshi/TNodeList.h"
#include "toshi/TSortedArray.h"

// A floating score record (0x38 bytes). The first 0x18 bytes are screen-space
// data, then an intrusive list node and the world position.
class AFloatingScore {
public:
    TFLOAT m_fUnk00;          // 0x0
    TFLOAT m_fUnk04;          // 0x4
    TUINT32 m_uiColour08;     // 0x8: alpha, red, green, blue
    const TWCHAR *m_pwzUnk0C; // 0xC
    struct Screen {
        TINT16 m_iScreenX; // 0x0
        TINT16 m_iScreenY; // 0x2
    };
    Screen m_oScreen;         // 0x10
    TFLOAT m_fUnk14;          // 0x14
    AFloatingScore *m_pUnk18; // 0x18: owning list
    AFloatingScore *m_pNext;  // 0x1C
    AFloatingScore *m_pPrev;  // 0x20
    TFLOAT m_fUnk24;         // 0x24
    TFLOAT m_fUnk28;         // 0x28
    TFLOAT m_fUnk2C;         // 0x2C
    TFLOAT m_fUnk30;         // 0x30
    TFLOAT m_fUnk34;         // 0x34

    // The node's owner is 0x18 bytes before it; the list owns nodes embedded
    // in a larger record.
    AFloatingScore *GetOwner()
    {
        return (AFloatingScore *)((TUINT32)this - 0x18);
    }
};

// The display context is TGUIDisplayContext (toshi/TGUIDisplayContext.h).

void ProjectToScreen(void *a_pUnk, TFLOAT *a_pfValue) __asm__("ProjectToScreen__9ARendererP8TVector3");

// The Vlad/Calamitous/Crocker/Plankton score popup element
// (fn_7F019BD4, vtable lbl_80046810).
class ACalamitousWalkBar : public AWalkBarHudElement {
public:
    ACalamitousWalkBar(void *a_pUnk);
    virtual ~ACalamitousWalkBar();

    virtual void Update(TFLOAT a_fDeltaTime);

    void SetFrame(TINT a_iIndex);
    void Unk7F01A118();
    void Unk7F01A130();
    void UpdateFrame(TFLOAT a_fDeltaTime);

    TFLOAT m_fWheelPosition;                  // 0xC4
    TFLOAT m_fWheelSpeed;                  // 0xC8
    TFLOAT m_fUnkCC;                  // 0xCC
    TINT m_iWheelState;                    // 0xD0
    TINT m_iShownWheelState;                    // 0xD4
    TINT m_iShownCharacter;                    // 0xD8
};

void SetTransform(void *a_pElement, TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fZ) __asm__("SetTransform__12T2GUIElementfff");
// Formats text a_iText of the locale into a_wszOut (as in AGUIMenu.h).
void FormatTagsValue(TWCHAR *a_wszOut, TINT a_iSize, TINT a_iText, const PPropertyValue &a_rValue) __asm__("FormatTags__FPUsiiRC14PPropertyValue");
void T2GUIElement_SetAlpha(void *a_pElement, TFLOAT a_fValue) __asm__("SetAlpha__12T2GUIElementf");
void T2GUITransform_Construct(TFLOAT *a_pf) __asm__("__14T2GUITransform");
void T2GUITransform_PreMultiply(void *a_pDst, TFLOAT *a_pf) __asm__("PreMultiply__14T2GUITransformRC14T2GUITransform");

// Crocker's and FleeBot's walk bars (fn_7F01B184 and fn_7F01B398). They
// only override the destructor of ABossBarHudElement.
class ACrockerBossBar : public ABossBarHudElement {
public:
    ACrockerBossBar(ANTWorldEntity *a_pOwner);
    virtual ~ACrockerBossBar();
};

// One floating number as drawn (0x18 bytes): its colour, the text handed to
// the renderer, the screen position and the squared distance it is sorted by
// (AFloatHudElement::Draw draws the far ones first).
class AFloatHudItem {
public:
    TUINT8 m_aUnk00[0x8];  // 0x0
    TGUIColour m_oColour;  // 0x8: opaque white at first
    void *m_pText;         // 0xC: passed to the renderer's slot 21
    TINT16 m_iX;           // 0x10
    TINT16 m_iY;           // 0x12
    TFLOAT m_fDistanceSq;  // 0x14
};

// A floating number in the world (0x38 bytes): AFloatHudElement keeps 64 of
// them, in its list of free ones (0x640) or of shown ones (0x630).
class AFloatHudEntry : public AFloatHudItem, public TNodeList<AFloatHudEntry>::TNode {
public:
    // A copy of the position (AFloatHudElement::UpdateItems copies it
    // straight into its locals).
    TVector3 GetPosition() const { return m_vPosition; }

    TVector3 m_vPosition;  // 0x24
    TFLOAT m_fTimeLeft;       // 0x30: the time left
    TFLOAT m_fRiseSpeed;       // 0x34: the rise speed
};

// The order of the shown numbers: nearest first (a difference within 1e-6
// counts as equal).
struct AFloatHudEntrySort {
    TINT operator()(AFloatHudEntry *const &a_rpFirst, AFloatHudEntry *const &a_rpSecond) const
    {
        TFLOAT fDiff = a_rpFirst->m_fDistanceSq - a_rpSecond->m_fDistanceSq;
        TINT iResult;
        if (fDiff < -0.000001f)
            iResult = -1;
        else
            iResult = fDiff > 0.000001f;
        return iResult;
    }
};

// The floating numbers HUD element (0x678 bytes, vtable lbl_80046C20).
class AFloatHudElement : public AHudElement {
    TDECLARE_CLASS();

public:
    AFloatHudElement();
    virtual ~AFloatHudElement();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Reset();

    static TBOOL DrawCallback(void *a_pCaller, void *a_pOwner, void *a_pData);
    TBOOL Draw(void *a_pOwner, void *a_pData);
    void Clear();
    void UpdateItems();

    TGUIFont *m_pFont;                      // 0x18: "Speechfont_10pt"
    AFloatHudItem m_aItems[64];             // 0x1C
    TArray<AFloatHudItem *> m_oVector61C;   // 0x61C: grows by 10
    TINT m_iNumItems;                         // 0x62C
    TNodeList<AFloatHudEntry> m_oShown;     // 0x630
    TNodeList<AFloatHudEntry> m_oFree;      // 0x640
    TSortedArray<AFloatHudEntry *, AFloatHudEntrySort> m_oVector650; // 0x650: grows by 10; the shown entries in view, nearest first
    TINT m_iNumTexts;                         // 0x660
    TGenericListener m_oListener;           // 0x664
};

extern void *lbl_801956C4;
extern void *lbl_80046700[];
extern void *lbl_80046810[];
extern void *lbl_80046928[];
extern void *lbl_800469E8[];
extern void *lbl_80046AD8[];
extern void *lbl_80046C20[];

typedef TINT TUnk48Offset;

#endif

