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
#include "game/TUnkGUIElement.h"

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

// The game state manager (AApplication.h's TUnk7F0115C4): only what the
// paint callback calls.
class TUnk7F0115C4 {
public:
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static TUnk7F0115C4 *ms_pSingleton __asm__("_t10TSingleton1Z12TUnk7F0115C4.ms_pSingleton");

    TINT m_unk00[0x60 / 4];
    virtual ~TUnk7F0115C4();
    virtual void Unk7F011778() __asm__("Unk21__12TUnk7F0115C4");
};

// The top of a TStack's items (an instance in game/AApplication.cpp).
void *Unk7F0060D4(void *a_pUnk) __asm__("Top__t6TStack2ZP16TGUIInputManageri8");

// A TGUIScreen function that maps a raw input event to its actions through
// the GUI manager's action map and passes it to the top input manager.
TBOOL Unk7F267400(TGUIScreen *a_pScreen, const TInputInterface::InputEvent *a_pEvent)
    __asm__("fn_7F267400");

// The pooled strings "ParkManager" and "Start" (game/Unk7F045B60.cpp).
extern TPString8 lbl_80196D18;
extern TPString8 lbl_80196D80;

template <> AGUISystem *TSingleton<AGUISystem>::ms_pSingleton = TNULL;

// The screen's margins: the HUD's root element is the screen less them.
TINT lbl_801956DC = 16;
TINT lbl_801956E0 = 16;
TINT lbl_801956E4 = 16;
TINT lbl_801956E8 = 16;
const TCHAR *lbl_801956EC = "Data/GUI/MngrMenu.ini";
const TCHAR *lbl_801956F0 = "Data/GUI/StrtMenu.ini";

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
    m_pUnkD4 = TNULL;
    m_aStrings[0] = lbl_80196D18;
    m_aStrings[1] = lbl_80196D80;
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
    m_pDisplayContext->Unk7F030300(m_pTextureFactory);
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
        m_apRenderObjects[i]->Unk08(i);
        m_apRenderObjects[i]->Unk7F0351CC(pViewport);
        m_apRenderObjects[i]->Unk7F035288((TUnk7F035288 *)m_pScreen);
    }

    m_pRootElement = new TUnkGUIElement;
    m_pRootElement->SetAttachment(4, 4);
    TFLOAT fWidth, fHeight;
    TUnkGUIElement *pRoot = lbl_80196140->m_pRootElement;
    pRoot->GetDimensions(fWidth, fHeight);
    m_pRootElement->SetDimensions(fWidth - lbl_801956E0 - lbl_801956E4, fHeight - lbl_801956DC - lbl_801956E8);
    pRoot->AddChildTail(m_pRootElement);
    TUnkGUIElement::ms_pfnIsVisible = IsElementVisible;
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
    TUnkGUIElement::ms_pfnIsVisible = TNULL;
    if (m_pUnkD4) {
        m_pUnkD4->RemoveFromParent();
        delete m_pUnkD4;
        m_pUnkD4 = TNULL;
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
    if (!(a_fDeltaTime <= 0.0f)) {
        s_fTimer -= a_fDeltaTime;
        if (!(s_fTimer >= 0.0f))
            s_fTimer = 0.2f;
    }
}

TBOOL AGUISystem::OnButtonPress(const TInputInterface::InputEvent *a_pEvent)
{
    TGUIInputManager *pManager = *(TGUIInputManager **)Unk7F0060D4(&m_pScreen->m_iInputManagerTop);
    if (pManager == m_pScreen)
        return Unk7F267400(m_pScreen, a_pEvent);
    if (!Unk7F267400(m_pScreen, a_pEvent))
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
    m_pScreen->Unk7F26734C(a_pDialog);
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
            if (TUnk7F0115C4::IsSingletonCreated())
                TUnk7F0115C4::ms_pSingleton->Unk7F011778();
        } else if (iEvent == 1) {
            if (TUnk7F0115C4::IsSingletonCreated())
                TUnk7F0115C4::ms_pSingleton->Unk7F011778();
        }
    }
    return TTRUE;
}

void AGUISystem::ApplyHUDParams()
{
    m_pInputContext->UpdateStatusDisplay();
}

TBOOL AGUISystem::IsElementVisible(TUnkGUIElement *a_pElement)
{
    return (a_pElement->m_uiUnk44 & ms_pSingleton->m_uiVisibleMask) != 0;
}

// Copies of the margins.
TINT lbl_80196B70 = lbl_801956DC;
TINT lbl_80196B74 = lbl_801956E0;
TINT lbl_80196B78 = lbl_801956E4;
TINT lbl_80196B7C = lbl_801956E8;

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
