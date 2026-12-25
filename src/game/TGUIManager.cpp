// Unit 0x7F263650-0x7F265318 (was game/TGUIManager.cpp): TGUIManager, the
// owner of the GUI definitions (include/toshi/TGUIManager.h), after
// OpenBarnyard's TGUI/TGUIManager.cpp.
#include <new>
#include "toshi/TGUIManager.h"
#include "toshi/PPropertyReader.h"
#include "toshi/PPropertyWriter.h"
#include "toshi/TGUIComponentInfo.h"
#include "toshi/TGUIDialogBlock.h"
#include "toshi/TGUILayoutManager.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TGUIStyle.h"
#include "toshi/TGUIStyleBlock.h"
#include "toshi/TGUITextureAnimationBlock.h"
#include "toshi/TGUITextureBlock.h"
#include "toshi/TGUITextureFactory.h"
#include "toshi/TGUITextureSection.h"
#include "toshi/TGUITextureSectionBlock.h"
#include "game/T2GUIFontManager.h"

// Two empty functions of another unit, called first by InitialiseClass and
// last by DeinitialiseClass (OpenBarnyard initialises TGUIFunction's classes
// there).
void TGUIElement_InitialiseStatic() __asm__("InitialiseStatic__11TGUIElement");
void TGUIElement_DeinitialiseStatic() __asm__("DeinitialiseStatic__11TGUIElement");

TClass *TGUIManager::GetClass() const { return &ms_oClass; }
TObject *TGUIManager::CreateTObject() { return new TGUIManager(); }
TObject *TGUIManager::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) TGUIManager(); }

template <> TGUIManager *TSingleton<TGUIManager>::ms_pSingleton = TNULL;

static TBOOL s_bStaticsInitialised = TFALSE;

TGUIManager::TGUIManager()
    : m_pReader(TNULL),
      m_pWriter(TNULL),
      m_pTextureFactory(TNULL),
      m_pSoundFactory(TNULL),
      m_aSkus(10, 0),
      m_pUnk6C(TNULL),
      m_oErrorEmitter(this)
{
    m_pReader = new PPropertyReader();
    m_oReaderListener.Connect(m_pReader->GetParseErrorEmitter(), this,
                              (TGenericListener::t_Callback)OnReaderError, 0);

    AddDefinitionBlock(TRef<PPropertyBlock>(new TGUITextureBlock()));
    AddDefinitionBlock(TRef<PPropertyBlock>(new TGUITextureSectionBlock()));
    AddDefinitionBlock(TRef<PPropertyBlock>(new TGUITextureAnimationBlock()));
    AddDefinitionBlock(TRef<PPropertyBlock>(new TGUIDialogBlock()));
    AddDefinitionBlock(TRef<PPropertyBlock>(new TGUIStyleBlock()));

    // The actions of the input doodads (as in OpenBarnyard): the navigation
    // (North 0x200, East 0x400, South 0x800, West 0x1000), the pointer's
    // moves (0x2000) and clicks (0x10000)...
    m_oActionMap.AddActionMapping(65538, 64);
    m_oActionMap.AddActionMapping(65540, 32);
    m_oActionMap.AddActionMapping(131189, 64);
    m_oActionMap.AddActionMapping(131188, 32);
    m_oActionMap.AddActionMapping(131108, 64);
    m_oActionMap.AddActionMapping(131106, 32);
    m_oActionMap.AddActionMapping(65537, 512);
    m_oActionMap.AddActionMapping(65538, 1024);
    m_oActionMap.AddActionMapping(65539, 2048);
    m_oActionMap.AddActionMapping(65540, 4096);
    m_oActionMap.AddActionMapping(65553, 512);
    m_oActionMap.AddActionMapping(65554, 1024);
    m_oActionMap.AddActionMapping(65555, 2048);
    m_oActionMap.AddActionMapping(65556, 4096);
    m_oActionMap.AddActionMapping(131186, 512);
    m_oActionMap.AddActionMapping(131189, 1024);
    m_oActionMap.AddActionMapping(131191, 2048);
    m_oActionMap.AddActionMapping(131188, 4096);
    m_oActionMap.AddActionMapping(131093, 512);
    m_oActionMap.AddActionMapping(131108, 1024);
    m_oActionMap.AddActionMapping(131107, 2048);
    m_oActionMap.AddActionMapping(131106, 4096);
    m_oActionMap.AddActionMapping(65545, 2);
    m_oActionMap.AddActionMapping(65547, 1);
    m_oActionMap.AddActionMapping(65547, 0x20000);
    m_oActionMap.AddActionMapping(196619, 0x2000);
    m_oActionMap.AddActionMapping(196609, 0x4000);
    m_oActionMap.AddActionMapping(196610, 0x8000);
    m_oActionMap.AddActionMapping(196609, 0x10000);
    m_oActionMap.AddActionMapping(196610, 0x10000);
    m_oActionMap.AddActionMapping(196611, 0x10000);
    m_oActionMap.AddActionMapping(131133, 1);
    m_oActionMap.AddActionMapping(131104, 1);
    m_oActionMap.AddActionMapping(131178, 1);
    m_oActionMap.AddActionMapping(131090, 2);
    m_oActionMap.AddActionMapping(131077, 2);

    InitialiseClass();
}

TGUIManager::~TGUIManager()
{
    if (m_pReader)
        delete m_pReader;
    if (m_pWriter)
        delete m_pWriter;
    DeleteAllInstances();
    DeinitialiseClass();
}

// Makes the manager (AApplication::OnCreate).
void CreateTGUIManager() __asm__("CreateTGUIManager__Fv");
void CreateTGUIManager()
{
    new TGUIManager;
}

// Deletes the manager (AApplication's shutdown).
void DestroyTGUIManager() __asm__("DestroyTGUIManager__Fv");
void DestroyTGUIManager()
{
    delete TGUIManager::GetSingleton();
}

// (AApplication.cpp has callbacks with the same names: these keep their labels.)
static TBOOL InitialiseGUIClassCallback(TClass *a_pClass, void *a_pUserData) __asm__("InitialiseGUIClassCallback__FP6TClassPv");
static TBOOL InitialiseGUIClassCallback(TClass *a_pClass, void *a_pUserData)
{
    if (!a_pClass->IsInitialized())
        a_pClass->Initialize();
    return TTRUE;
}

void TGUIManager::InitialiseClass()
{
    if (s_bStaticsInitialised == TTRUE)
        return;

    TGUIElement_InitialiseStatic();
    const_cast<TClass *>(TClass::Find("TGUIDeserialisable", TNULL))
        ->RecurseTree(TNULL, TNULL, InitialiseGUIClassCallback, TNULL);
    const_cast<TClass *>(TClass::Find("TGUIComponent", TNULL))
        ->RecurseTree(TNULL, TNULL, InitialiseGUIClassCallback, TNULL);
    s_bStaticsInitialised = TTRUE;
}

static TBOOL DeinitialiseGUIClassCallback(TClass *a_pClass, void *a_pUserData) __asm__("DeinitialiseGUIClassCallback__FP6TClassPv");
static TBOOL DeinitialiseGUIClassCallback(TClass *a_pClass, void *a_pUserData)
{
    if (a_pClass->IsInitialized())
        a_pClass->Deinitialize();
    return TTRUE;
}

void TGUIManager::DeinitialiseClass()
{
    if (s_bStaticsInitialised == TFALSE)
        return;

    const_cast<TClass *>(TClass::Find("TGUIComponent", TNULL))
        ->RecurseTree(TNULL, TNULL, DeinitialiseGUIClassCallback, TNULL);
    const_cast<TClass *>(TClass::Find("TGUIDeserialisable", TNULL))
        ->RecurseTree(TNULL, TNULL, DeinitialiseGUIClassCallback, TNULL);
    TGUIElement_DeinitialiseStatic();
    s_bStaticsInitialised = TFALSE;
}

void TGUIManager::AddDefinitionBlock(TRef<PPropertyBlock> a_pBlock)
{
    m_pReader->AddDefinitionBlock(a_pBlock);
}

// OpenBarnyard's LoadDefinitionFile, stripped here: only its messages are
// left. (This game's reader has no Load() without a property list; the
// code that gives the strings is a guess.)
TSTRIPPED TBOOL LoadDefinitionFile(PPropertyReader *a_pReader, const TString8 &a_rcFileName)
{
    TString8 strMessage;
    if (!a_pReader->Open(a_rcFileName, 2)) {
        strMessage.Format("TGUIManager::LoadDefinitionFile(\"%s\") Failed to open file!", a_rcFileName.m_pBuffer);
        TGUIManager::Error(strMessage);
        return TFALSE;
    }
    strMessage.Format("TGUIManager::LoadDefinitionFile(\"%s\") Failed to load correctly!", a_rcFileName.m_pBuffer);
    TGUIManager::Error(strMessage);
    return TFALSE;
}

TGUIWidgetInfo *TGUIManager::FindWidgetClass(const TPString8 &a_rName)
{
    TNodeList<TGUIWidgetInfo>::Iterator it = ms_oWidgetClassList.Begin();
    TNodeList<TGUIWidgetInfo>::Iterator end = ms_oWidgetClassList.End();
    for (; it != end; it++) {
        if (it->GetWidgetName() == a_rName)
            return it;
    }
    return TNULL;
}

TGUIStyle *TGUIManager::FindStyleInstance(const TPString8 &a_rName)
{
    TNodeList<TGUIStyle>::Iterator it = m_oStyles.Begin();
    TNodeList<TGUIStyle>::Iterator end = m_oStyles.End();
    for (; it != end; it++) {
        if (it->GetName() == a_rName)
            return it;
    }
    return TNULL;
}

TINT16 TGUIManager::FindTexture(const TPString8 &a_rcName)
{
    return m_pTextureFactory->GetTextureID(a_rcName);
}

TGUITextureSection *TGUIManager::FindTextureSection(const TPString8 &a_rcName)
{
    TNodeList<TGUITextureSection>::Iterator it = m_oTextureSections.Begin();
    TNodeList<TGUITextureSection>::Iterator end = m_oTextureSections.End();
    for (; it != end; it++) {
        if (it->GetName() == a_rcName)
            return it;
    }
    return TNULL;
}

TGUIFont *TGUIManager::FindFont(const TPString8 &a_rcName)
{
    return T2GUIFontManager::FindGUIFont(static_cast<const TString8 *>(a_rcName)->m_pBuffer);
}

void TGUIManager::AddStyleInstance(TGUIStyle *a_pStyle)
{
    m_oStyles.InsertTail(a_pStyle);
}

void TGUIManager::AddTopLevelInstance(TGUIWidget *a_pWidget, TSumOfMinterms &a_rSkuFunction)
{
    m_oTopLevelInstances.InsertTail(new TopLevelInfo(a_pWidget, a_rSkuFunction));
}

void TGUIManager::AddScreenInstance(TGUIScreen *a_pScreen)
{
    a_pScreen->SetState(4, 4);
    m_oScreens.InsertTail(a_pScreen);
}

TGUITextureSection *TGUIManager::AddTextureSection(TGUITextureSection *a_pSection)
{
    m_oTextureSections.InsertTail(a_pSection);
    return a_pSection;
}

void TGUIManager::DeleteAllInstances()
{
    DeleteAllScreenInstances();
    DeleteAllTopLevelInstances();
    DeleteAllStyleInstances();
    DeleteAllTextureSections();
    DeleteAllFonts();
}

void TGUIManager::DeleteAllStyleInstances()
{
    m_oStyles.DeleteAll();
}

void TGUIManager::DeleteAllTopLevelInstances()
{
    TNodeList<TopLevelInfo>::Iterator it = m_oTopLevelInstances.Begin();
    TNodeList<TopLevelInfo>::Iterator end = m_oTopLevelInstances.End();
    for (; it != end; it++) {
        if (it->m_pWidget)
            delete it->m_pWidget;
    }
    m_oTopLevelInstances.DeleteAll();
}

void TGUIManager::DeleteAllScreenInstances()
{
    m_oScreens.DeleteAll();
}

void TGUIManager::DeleteAllTextureSections()
{
    m_oTextureSections.DeleteAll();
}

void TGUIManager::DeleteAllFonts()
{
    T2GUIFontManager::DestroyGUIFonts();
}

TNodeList<TGUIStyle> *TGUIManager::GetStyleInstanceList()
{
    return &m_oStyles;
}

TNodeList<TGUIManager::TopLevelInfo> &TGUIManager::GetTopLevelInstanceList()
{
    return m_oTopLevelInstances;
}

TNodeList<TGUITextureSection> *TGUIManager::GetTextureSectionList()
{
    return &m_oTextureSections;
}

TArray<TPString8> &TGUIManager::GetSkuArray()
{
    return m_aSkus;
}

void TGUIManager::SetTextureFactory(TGUITextureFactory *a_pFactory)
{
    m_pTextureFactory = a_pFactory;
}

void TGUIManager::SetSoundFactory(TGUISoundFactory *a_pFactory)
{
    m_pSoundFactory = a_pFactory;
}

TGUITextureFactory *TGUIManager::GetTextureFactory()
{
    return m_pTextureFactory;
}

TGUISoundFactory *TGUIManager::GetSoundFactory()
{
    return m_pSoundFactory;
}

// The data of FindStyleReferences's callback.
struct FindReferencesData {
    TNodeList<TGUIManager::TopLevelInfo> *m_pList; // 0x0
    const TGUIStyle *m_pStyle;                     // 0x4
    TSumOfMinterms m_oSkuFunction;                 // 0x8
};

// Adds the widget to the list when it uses the style.
static TBOOL FindStyleReferencesCallback(TGUIWidget *a_pWidget, void *a_pUserData) __asm__("FindStyleReferencesCallback__FP10TGUIWidgetPv");
static TBOOL FindStyleReferencesCallback(TGUIWidget *a_pWidget, void *a_pUserData)
{
    FindReferencesData *pData = (FindReferencesData *)a_pUserData;
    if (a_pWidget->m_pStyle == pData->m_pStyle)
        pData->m_pList->InsertTail(new TGUIManager::TopLevelInfo(a_pWidget, pData->m_oSkuFunction));
    return TTRUE;
}

TNodeList<TGUIManager::TopLevelInfo> *TGUIManager::FindStyleReferences(const TGUIStyle *a_pStyle)
{
    TNodeList<TopLevelInfo> *pList = new TNodeList<TopLevelInfo>();
    FindReferencesData oData;
    oData.m_pList = pList;
    oData.m_pStyle = a_pStyle;

    TNodeList<TopLevelInfo>::Iterator it = m_oTopLevelInstances.Begin();
    TNodeList<TopLevelInfo>::Iterator end = m_oTopLevelInstances.End();
    for (; it != end; it++) {
        TopLevelInfo *pInfo = it;
        oData.m_oSkuFunction = pInfo->m_oSkuFunction;
        pInfo->m_pWidget->RecurseTree(TNULL, TNULL, FindStyleReferencesCallback, &oData);
    }
    return pList;
}

void TGUIManager::AddWidgetClass(TGUIWidgetInfo *a_pInfo)
{
    ms_oWidgetClassList.InsertHead(a_pInfo);
}

void TGUIManager::AddComponentClass(TGUIComponentInfo *a_pInfo)
{
    ms_oComponentClassList.InsertHead(a_pInfo);
}

void TGUIManager::Error(const TString8 &a_rcTitle, const TString8 &a_rcMessage)
{
    {
        TString16 strError;
        strError
            .Format(TS16_LITERAL("\000R\000u\000n\000t\000i\000m\000e\000 \000e\000r\000r\000o\000r\000 \000i\000n\000 "
                                 "\000T\000G\000U\000I\000M\000a\000n\000a\000g\000e\000r\000:\000\n\000\t\000%\000s"
                                 "\000\n\000"),
                    TString16(a_rcMessage.m_pBuffer).GetString())
            .ConvertToStaticBuffer();
    }
    RuntimeError oError((TString16(a_rcTitle)), TString16(a_rcMessage));
    GetSingleton()->m_oErrorEmitter.Throw(&oError);
}

void TGUIManager::Error(const TString8 &a_rcMessage)
{
    {
        TString16 strError;
        strError
            .Format(TS16_LITERAL("\000R\000u\000n\000t\000i\000m\000e\000 \000e\000r\000r\000o\000r\000 \000i\000n\000 "
                                 "\000T\000G\000U\000I\000M\000a\000n\000a\000g\000e\000r\000:\000\n\000\t\000%\000s"
                                 "\000\n\000"),
                    TString16(a_rcMessage.m_pBuffer).GetString())
            .ConvertToStaticBuffer();
    }
    RuntimeError oError(TString16(""), TString16(a_rcMessage));
    GetSingleton()->m_oErrorEmitter.Throw(&oError);
}

TBOOL TGUIManager::OnReaderError(TGUIManager *a_pManager, PPropertyReader *a_pReader,
                                 PPropertyReaderParseError *a_pError)
{
    RuntimeError oError(TString16(TS16_LITERAL("\000P\000P\000r\000o\000p\000e\000r\000t\000y\000R\000e\000a\000d\000e\000r\000")),
                        TString16(TString8().Format("%s", a_pError->m_szMessage)));
    a_pManager->m_oErrorEmitter.Throw(&oError);
    return TTRUE;
}

TClass TGUIManager::ms_oClass("TGUIManager", &TObject::ms_oClass, TGUIManager::CreateTObject,
                              TGUIManager::CreateTObjectInPlace, TGUIManager::InitialiseClass,
                              TGUIManager::DeinitialiseClass, 0x10000, sizeof(TGUIManager), 4);
TNodeList<TGUIWidgetInfo> TGUIManager::ms_oWidgetClassList;
TNodeList<TGUILayoutInfo> TGUIManager::ms_oLayoutClassList;
TNodeList<TGUIComponentInfo> TGUIManager::ms_oComponentClassList;
