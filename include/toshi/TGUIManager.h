#ifndef TOSHI_TGUIMANAGER_H
#define TOSHI_TGUIMANAGER_H

#include "toshi/TGUIActionMap.h"
#include "toshi/TGUIWidget.h"
#include "toshi/TNodeList.h"
#include "toshi/TSumOfMinterms.h"

class TGUIComponentInfo;
class TGUIStyle;
class TGUITextureFactory;
class TGUITextureSection;
class TGUIWidgetInfo;
class TGUISoundFactory;
class TGUIScreen;

// The parts of TGUIManager (a singleton, as in OpenBarnyard's
// TGUI/TGUIManager.h) used by the style and dialog blocks. None of these
// functions is decompiled yet, so they keep their addresses. The two lists are at the same
// offsets as in OpenBarnyard (0x2C and 0x5C).
class TGUIManager : public TObject {
public:
    struct TopLevelInfo : public TNodeList<TopLevelInfo>::TNode {
        TGUIWidget *m_pWidget;          // 0xC
        TSumOfMinterms m_oUnk10;        // 0x10
    };

    static TGUIManager *GetSingleton() { return ms_pSingleton; }

    // The widget classes and the named styles (fn_7F26421C and fn_7F264278
    // return the found object, TNULL when there is none).
    TGUIWidgetInfo *FindWidgetClass(const TPString8 &a_rName) __asm__("fn_7F26421C");
    TGUIStyle *FindStyleInstance(const TPString8 &a_rName) __asm__("fn_7F264278");
    // The widgets using a style (fn_7F264AE0).
    TNodeList<TopLevelInfo> *FindStyleReferences(const TGUIStyle *a_pStyle) __asm__("fn_7F264AE0");

    // Registers a widget class's description (the widget classes' static
    // initialisers call it; the code is in another unit).
    static void AddWidgetClass(TGUIWidgetInfo *a_pInfo) __asm__("fn_7F264CC4");

    // Registers a component class's description (OpenBarnyard's
    // TGUIManager::AddComponentClass; the code is in another unit).
    static void AddComponentClass(TGUIComponentInfo *a_pInfo) __asm__("fn_7F264CF4");

    // OpenBarnyard's error reports: one message, or a class name and a
    // message. Both are in another unit and keep their addresses.
    static void Error(const TString8 &a_rcMessage) __asm__("fn_7F264E5C");
    static void Error(const TString8 &a_rcClass, const TString8 &a_rcMessage)
        __asm__("fn_7F264D24");
    static TGUIManager *ms_pSingleton __asm__("lbl_80195F70");

    TGUISoundFactory *GetSoundFactory() { return m_pSoundFactory; }

    void AddStyleInstance(TGUIStyle *a_pStyle) __asm__("fn_7F2643A0");
    TNodeList<TGUIStyle> *GetStyleInstanceList() __asm__("fn_7F26495C");

    TNodeList<TopLevelInfo> &GetTopLevelInstanceList() __asm__("fn_7F264964");
    TArray<TPString8> &GetSkuArray() __asm__("fn_7F264974");
    void AddTopLevelInstance(TGUIWidget *a_pWidget, TSumOfMinterms &a_rSkuFunction)
        __asm__("fn_7F2643D0");

    // The texture-section parts, as in OpenBarnyard (TGUIManager.h). The
    // list is at 0x48 in this game, m_pTextureFactory at 0x14.
    TINT16 FindTexture(const TPString8 &a_rcName) __asm__("fn_7F2642D0");
    TGUITextureSection *FindTextureSection(const TPString8 &a_rcName) __asm__("fn_7F264308");
    // OpenBarnyard's FindFont (the [font] blocks' fonts).
    class TGUIFont *FindFont(const TPString8 &a_rcName) __asm__("fn_7F264360");
    void AddTextureSection(TGUITextureSection *a_pSection) __asm__("fn_7F264568");
    TNodeList<TGUITextureSection> *GetTextureSectionList() __asm__("fn_7F26496C");
    TGUITextureFactory *GetTextureFactory() __asm__("fn_7F26498C");
    // Setters of the factories at 0x14 and 0x18 (game/AGUISystem.cpp).
    void SetTextureFactory(TGUITextureFactory *a_pFactory) __asm__("fn_7F26497C");
    void SetSoundFactory(TGUISoundFactory *a_pFactory) __asm__("fn_7F264984");
    // Shows a screen and links it in the manager's list of screens at 0x38.
    void AddScreen(TGUIScreen *a_pScreen) __asm__("fn_7F264500");

    TUINT8 m_aUnk04[0x14];       // 0x4..0x17
    TGUISoundFactory *m_pSoundFactory; // 0x18
    TUINT8 m_aUnk1C[0x54];      // 0x1C..0x6F
    TGUIActionMap *m_pActionMap; // 0x70
};

#endif
