#ifndef TOSHI_TGUIMANAGER_H
#define TOSHI_TGUIMANAGER_H

#include "toshi/TArray.h"
#include "toshi/TEvent.h"
#include "toshi/TGUIActionMap.h"
#include "toshi/TGUIWidget.h"
#include "toshi/TNodeList.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"
#include "toshi/TRefCounted.h"
#include "toshi/TSingleton.h"
#include "toshi/TString16.h"
#include "toshi/TSumOfMinterms.h"

class T2GUIFont;

class PPropertyBlock;
class PPropertyReader;
class PPropertyReaderParseError;
class PPropertyWriter;
class TGUIComponentInfo;
class TGUIFont;
class TGUILayoutInfo;
class TGUIScreen;
class TGUISoundFactory;
class TGUIStyle;
class TGUITextureFactory;
class TGUITextureSection;
struct TGUIWidgetInfo;

// The owner of the GUI definitions (OpenBarnyard's TGUI/TGUIManager.h, a
// singleton): its property reader loads the .gui files with the definition
// blocks it registers, and it keeps the styles, top-level widgets, screens
// and texture sections those files declare. The widget, component and layout
// classes register themselves in its static class lists. The code is in
// src/game/TGUIManager.cpp. The fonts are T2GUIFontManager's (this game has
// no font block or font list), and the definition-file loaders were stripped
// (their messages are still in the unit's .rodata).
class TGUIManager : public TObject, public TRefCounted, public TSingleton<TGUIManager> {
    TDECLARE_CLASS();

public:
    // A runtime error, thrown by the error emitter (OpenBarnyard's
    // RuntimeError).
    struct RuntimeError {
        RuntimeError(const TString16 &a_rcTitle, const TString16 &a_rcMessage)
            : m_strTitle(a_rcTitle), m_strMessage(a_rcMessage)
        {
        }

        TString16 m_strTitle;   // 0x0
        TString16 m_strMessage; // 0xC
    };

    // A top-level widget of a [dialog] block and the block's SKU condition
    // ("skufunction").
    struct TopLevelInfo : public TNodeList<TopLevelInfo>::TNode {
        TopLevelInfo(TGUIWidget *a_pWidget, const TSumOfMinterms &a_rcSkuFunction)
            : m_pWidget(a_pWidget), m_oSkuFunction(a_rcSkuFunction)
        {
        }

        TGUIWidget *m_pWidget;         // 0xC
        TSumOfMinterms m_oSkuFunction; // 0x10
    };

    TGUIManager();
    virtual ~TGUIManager();

    void AddDefinitionBlock(TRef<PPropertyBlock> a_pBlock);

    // The texture factory's ID of a texture.
    TINT16 FindTexture(const TPString8 &a_rcName);
    TGUITextureSection *FindTextureSection(const TPString8 &a_rcName);
    // The font T2GUIFontManager has with that name.
    TGUIFont *FindFont(const TPString8 &a_rcName);
    TGUIStyle *FindStyleInstance(const TPString8 &a_rName);
    void AddStyleInstance(TGUIStyle *a_pStyle);
    void AddTopLevelInstance(TGUIWidget *a_pWidget, TSumOfMinterms &a_rSkuFunction);
    // Shows a screen and adds it to the screens.
    void AddScreenInstance(TGUIScreen *a_pScreen);
    TGUITextureSection *AddTextureSection(TGUITextureSection *a_pSection);

    // Deletes the screens, the top-level widgets, the styles, the texture
    // sections and the fonts.
    void DeleteAllInstances();
    void DeleteAllStyleInstances();
    // Deletes the widgets, then the top-level entries.
    void DeleteAllTopLevelInstances();
    void DeleteAllScreenInstances();
    void DeleteAllTextureSections();
    void DeleteAllFonts();

    TNodeList<TGUIStyle> *GetStyleInstanceList();
    TNodeList<TopLevelInfo> &GetTopLevelInstanceList();
    TNodeList<TGUITextureSection> *GetTextureSectionList();
    TArray<TPString8> &GetSkuArray();
    void SetTextureFactory(TGUITextureFactory *a_pFactory);
    void SetSoundFactory(TGUISoundFactory *a_pFactory);
    TGUITextureFactory *GetTextureFactory();
    TGUISoundFactory *GetSoundFactory();

    // The widgets (with their top-level entry's SKU condition) using a
    // style: a new list that the caller deletes.
    TNodeList<TopLevelInfo> *FindStyleReferences(const TGUIStyle *a_pStyle);

    static void AddWidgetClass(TGUIWidgetInfo *a_pInfo);
    // (Static in OpenBarnyard.)
    TGUIWidgetInfo *FindWidgetClass(const TPString8 &a_rName);
    static void AddComponentClass(TGUIComponentInfo *a_pInfo);

    // Report a runtime error: print it and throw it with the error emitter.
    static void Error(const TString8 &a_rcMessage);
    static void Error(const TString8 &a_rcTitle, const TString8 &a_rcMessage);

private:
    // The reader's parse errors.
    static TBOOL OnReaderError(TGUIManager *a_pManager, PPropertyReader *a_pReader,
                               PPropertyReaderParseError *a_pError);

public:
    PPropertyReader *m_pReader;                       // 0xC
    PPropertyWriter *m_pWriter;                       // 0x10: never created
    TGUITextureFactory *m_pTextureFactory;            // 0x14
    TGUISoundFactory *m_pSoundFactory;                // 0x18
    TNodeList<TGUIStyle> m_oStyles;                   // 0x1C
    TNodeList<TopLevelInfo> m_oTopLevelInstances;     // 0x2C
    TNodeList<TGUIWidget> m_oScreens;                 // 0x3C
    TNodeList<TGUITextureSection> m_oTextureSections; // 0x4C
    TArray<TPString8> m_aSkus;                        // 0x5C
    TGUIScreen *m_pUnk6C;                             // 0x6C: JPOG's default screen?
    TGUIActionMap m_oActionMap;                       // 0x70
    TGenericListener m_oReaderListener;               // 0x104
    TGenericEmitter m_oErrorEmitter;                  // 0x118

    static TNodeList<TGUIWidgetInfo> ms_oWidgetClassList;
    static TNodeList<TGUILayoutInfo> ms_oLayoutClassList;
    static TNodeList<TGUIComponentInfo> ms_oComponentClassList;
};

#endif
