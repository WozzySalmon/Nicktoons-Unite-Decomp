// Unit 0x7F035CA8-0x7F036A68: AGUISystem, the game's GUI system
// (include/game/AGUISystem.h).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TRenderName.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TString16.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TGlobalEmitter.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"
#include "toshi/TMatrix44.h"
#include "toshi/TGUITextureFactory.h"
#include "game/AGUISystem.h"
#include "game/AGUIDisplayContext.h"
#include "game/AGUIAudioContext.h"
#include "game/AGUISoundFactory.h"
#include "game/AGUIInputContext.h"
#include "game/AGUIRenderObject.h"
#include "game/AGUIGameHudChange.h"
#include "game/T2GUIElement.h"

// game/AGUITextureFactory.h, as far as it is used here: the header would add
// TTextureFactory.h's two strings, which this unit's .rodata doesn't have.
class AGUITextureFactory : public TGUITextureFactory {
public:
    AGUITextureFactory();
    virtual ~AGUITextureFactory();

    virtual TINT16 GetTextureID(const TPString8 &a_rcName);
    virtual TINT16 FindTextureID(const TPString8 &a_rcName);
    virtual const TPString8 &GetTextureName(TINT16 a_iID) const;
    virtual TINT16 GetTextureWidth(TINT16 a_iID) const;
    virtual TINT16 GetTextureHeight(TINT16 a_iID) const;
    virtual TBOOL GetTextureFlag(TINT16 a_iID, TextureFlag a_eFlag) const;
    virtual void SetTextureFlag(TINT16 a_iID, TextureFlag a_eFlag, TBOOL a_bValue);
    virtual TINT16 GetFirstTextureID() const;
    virtual TINT16 GetNextTextureID(TINT16 a_iID) const;
    virtual TINT16 ReserveTextureID(const TPString8 &a_rcName);
    virtual TBOOL IsTextureIDValid(TINT16 a_iID) const;
    virtual TINT LoadTTexture(const TPString8 &a_rcName, TINT &a_rWidth, TINT &a_rHeight);

    void SetPath(const TString8 &a_rPath) { m_oUnk14 = a_rPath; }

    TUINT8 m_aUnk04[0x10]; // 0x4
    TString8 m_oUnk14;     // 0x14
    void *m_pUnk20;        // 0x20
};

// The game state manager (AApplication.h's AGameStateController): only what the
// paint callback calls.
class AGameStateController {
public:
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static AGameStateController *ms_pSingleton __asm__("_t10TSingleton1Z20AGameStateController.ms_pSingleton");

    TINT m_unk00[0x60 / 4];
    virtual ~AGameStateController();
    virtual void Unk7F011778() __asm__("Unk21__20AGameStateController");
};

// The top of a TStack's items (an instance in game/AApplication.cpp).
void *TStack_Top(void *a_pUnk) __asm__("Top__t6TStack2ZP16TGUIInputManageri8");

// The pooled strings "ParkManager" and "Start" (game/APooledStrings.cpp).
extern TPString8 g_strParkManager;
extern TPString8 g_strStart;

template <> AGUISystem *TSingleton<AGUISystem>::ms_pSingleton = TNULL;

// The screen's margins: the HUD's root element is the screen less them.
TINT g_iGUIMarginTop = 16;
TINT g_iGUIMarginLeft = 16;
TINT g_iGUIMarginRight = 16;
TINT g_iGUIMarginBottom = 16;
const TCHAR *g_szManagerMenuFile = "Data/GUI/MngrMenu.ini";
const TCHAR *g_szStartMenuFile = "Data/GUI/StrtMenu.ini";

AGUISystem::AGUISystem()
    : m_pScreen(TNULL), m_iUnk8(0), m_iUnk2C(0), m_iUnk30(0), m_pDisplayContext(TNULL),
      m_pTextureFactory(TNULL), m_pNullResource(TNULL), m_aUnk90(0, 10), m_aUnkA0(0, 10),
      m_uiVisibleMask(0xF)
{
    m_aUnkB0[0] = 0;
    m_aUnkB0[1] = 0;
    m_aUnkB0[2] = 0;
    m_aUnkB0[3] = 0;
    m_aUnkB0[4] = 0;
    m_pRootElement = TNULL;
    m_pScreenRoot = TNULL;
    m_aStrings[0] = g_strParkManager;
    m_aStrings[1] = g_strStart;
    m_pTextureFactory = new AGUITextureFactory;
    TGUIManager *pManager = TGUIManager::ms_pSingleton;
    pManager->SetTextureFactory(m_pTextureFactory);
    m_oManagerMessageListener.Connect((TGenericEmitter *)((TUINT8 *)pManager + 0x118), this, OnManagerMessage, 0);
}

AGUISystem::~AGUISystem()
{
}

TBOOL AGUISystem::Init()
{
    m_pNullResource = (TNullResource *)TRenderInterface::ms_pSingleton->CreateResource(&TNullResource::ms_oClass, TNULL, TNULL);
    TGUIManager *pManager = TGUIManager::ms_pSingleton;
    pManager->SetSoundFactory(m_pSoundFactory);
    m_pDisplayContext = new AGUIDisplayContext;
    m_pDisplayContext->Create(m_pTextureFactory);
    m_pSoundFactory = new AGUISoundFactory;
    m_pAudioContext = new AGUIAudioContext;
    m_pInputContext = new AGUIInputContext;
    m_pTextureFactory->SetPath(TString8("data/gui/textures"));
    pManager->SetSoundFactory(m_pSoundFactory);
    TINT *pMode = (TINT *)TRenderInterface::ms_pSingleton->GetCurrentDisplayParams();
    m_pScreen = new TGUIScreen;
    m_pScreen->SetSize(pMode[0], pMode[1]);
    m_pScreen->m_pDisplayContext = m_pDisplayContext;
    m_pScreen->m_pAudioContext = m_pAudioContext;
    m_pScreen->SetInputContext(m_pInputContext);
    m_pScreen->SetState(4, 4);
    m_oFocusChangeListener.Connect(&m_pScreen->m_oFocusChangeEmitter, this, OnFocusChange, 0);
    m_oScreenPaintListener.Connect(&m_pScreen->m_oScreenPaintEmitter, this, OnScreenPaint, -0x8000);
    m_pInputContext->SetScreen(m_pScreen);
    pManager->AddScreenInstance(m_pScreen);

    for (TINT i = 0; i < 2; i++) {
        TViewport *pViewport = new TViewport(TTRUE);
        pViewport->SetX(0.0f);
        pViewport->SetY(0.0f);
        pViewport->SetWidth((TFLOAT)pMode[0]);
        pViewport->SetHeight((TFLOAT)pMode[1]);
        pViewport->SetMinZ(0.0f);
        pViewport->SetMaxZ(1.0f);
        pViewport->SetBackgroundColor(0, 0, 0, 0xFF);
        pViewport->AllowBackgroundClear(TFALSE);
        pViewport->AllowDepthClear(TTRUE);
        TClass *pClass = &AGUIRenderObject::ms_oClass;
        const TCHAR *szName = "ScreenSet1";
        m_apRenderObjects[i] = (AGUIRenderObject *)TRenderInterface::ms_pSingleton->CreateResource(
            pClass, szName, TNULL);
        m_apRenderObjects[i]->CreateWithIndex(i);
        m_apRenderObjects[i]->SetViewport(pViewport);
        m_apRenderObjects[i]->SetGUISystem((TGUIScreenView *)m_pScreen);
    }

    m_pRootElement = new T2GUIElement;
    m_pRootElement->SetAttachment(4, 4);
    TFLOAT fWidth, fHeight;
    T2GUIElement *pRoot = g_pT2GUI->m_pRootElement;
    pRoot->GetDimensions(fWidth, fHeight);
    m_pRootElement->SetDimensions(fWidth - g_iGUIMarginLeft - g_iGUIMarginRight, fHeight - g_iGUIMarginTop - g_iGUIMarginBottom);
    pRoot->AddChildTail(m_pRootElement);
    T2GUIElement::ms_pfnIsVisible = IsElementVisible;
    return TTRUE;
}

// OpenJPOG's AGUISystem::OnCreate ends with a LoadMain(); the string is
// all that is left of it.
TSTRIPPED const TCHAR *AGUISystem_LoadMain()
{
    return "data/gui/main.gui";
}

void AGUISystem::Destroy()
{
    T2GUIElement::ms_pfnIsVisible = TNULL;
    if (m_pScreenRoot) {
        m_pScreenRoot->RemoveFromParent();
        delete m_pScreenRoot;
        m_pScreenRoot = TNULL;
    }
    if (m_pRootElement) {
        m_pRootElement->RemoveFromParent();
        delete m_pRootElement;
        m_pRootElement = TNULL;
    }
    if (m_pDisplayContext) {
        delete m_pDisplayContext;
        m_pDisplayContext = TNULL;
    }
    if (m_pNullResource)
        m_pNullResource->DestroyResource();
    delete m_pSoundFactory;
    m_pSoundFactory = TNULL;
    delete m_pAudioContext;
    m_pAudioContext = TNULL;
    delete m_pInputContext;
    m_pInputContext = TNULL;
    m_oManagerMessageListener.Disconnect();
}

void AGUISystem::Update(TFLOAT a_fDeltaTime)
{
    static TFLOAT s_fTimer = 0.2f;
    m_pDisplayContext->m_fCurrentTime = TKernelInterface::ms_pSingleton->m_pScheduler->m_TotalTime;
    if (a_fDeltaTime > 0.0f) {
        s_fTimer -= a_fDeltaTime;
        if (s_fTimer < 0.0f)
            s_fTimer = 0.2f;
    }
}

TBOOL AGUISystem::OnButtonPress(const TInputInterface::InputEvent *a_pEvent)
{
    TGUIInputManager *pManager = *(TGUIInputManager **)TStack_Top(&m_pScreen->m_iInputManagerTop);
    if (pManager == m_pScreen)
        return m_pScreen->NotifyInputEvent(const_cast<TInputInterface::InputEvent *>(a_pEvent));
    if (!m_pScreen->NotifyInputEvent(const_cast<TInputInterface::InputEvent *>(a_pEvent)))
        return TFALSE;
    return TTRUE;
}

TBOOL AGUISystem::OnManagerMessage(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    TString16 oMessage(TString16::GetAllocator());
    oMessage.Format(TS16_LITERAL("\000T\000G\000U\000I\000M\000a\000n\000a\000g\000e\000r\000 \000M\000e\000s\000s\000a\000g\000e\000:\000\t\000%\000s\000\n\000"),
                    ((TString16 *)((TUINT8 *)a_pData + 0xC))->GetString(0));
    return TTRUE;
}

// Left out by the original linker: only their constants are left.
TSTRIPPED const TCHAR *AGUISystem_UnkStripped1()
{
    return "WIN_";
}

TSTRIPPED TFLOAT AGUISystem_UnkStripped2()
{
    return 2.0f;
}

void AGUISystem::Shutdown()
{
}

void AGUISystem::ShowDialog(TGUIWidget *a_pDialog, TBOOL a_bFocus)
{
    a_pDialog->SetState(4, 4);
    m_pScreen->AddWidget(a_pDialog, TFALSE);
    if (a_bFocus)
        a_pDialog->RequestFocus();
}

void AGUISystem::HideDialog(TGUIWidget *a_pDialog)
{
    m_pScreen->ReleaseFocus(a_pDialog);
    m_pScreen->RemoveWidget(a_pDialog);
}

TBOOL AGUISystem::OnFocusChange(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return TTRUE;
}

static TINT s_iPaintDisabled = 0;

TBOOL AGUISystem::OnScreenPaint(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    if (s_iPaintDisabled != 1) {
        TINT iEvent = *(TINT *)a_pData;
        if (iEvent == 0) {
            if (AGameStateController::IsSingletonCreated())
                AGameStateController::ms_pSingleton->Unk7F011778();
        } else if (iEvent == 1) {
            if (AGameStateController::IsSingletonCreated())
                AGameStateController::ms_pSingleton->Unk7F011778();
        }
    }
    return TTRUE;
}

void AGUISystem::ApplyHUDParams()
{
    m_pInputContext->UpdateStatusDisplay();
}

TBOOL AGUISystem::IsElementVisible(T2GUIElement *a_pElement)
{
    return (a_pElement->m_uiVisibilityMask & ms_pSingleton->m_uiVisibleMask) != 0;
}

// Copies of the margins.
TINT g_iMarginTopCopy = g_iGUIMarginTop;
TINT g_iMarginLeftCopy = g_iGUIMarginLeft;
TINT g_iMarginRightCopy = g_iGUIMarginRight;
TINT g_iMarginBottomCopy = g_iGUIMarginBottom;

TMatrix44 lbl_800E8E30(0.47f, -0.74f, 0.47f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f, 0.0f);
TMatrix44 lbl_800E8E70(1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                       0.0f);

// Uses the HUD change event's listener list, which the static initialiser
// builds here.
TSTRIPPED void Unk_ThrowHudChange(const AGUIGameHudChange &a_rEvent)
{
    TGlobalEmitter<AGUIGameHudChange>::sm_oListeners.m_oRoot.Next();
}
