// Unit 0x7F1C9F80-0x7F1CAEC0: AInGameMainMenuState
// (include/game/AInGameMainMenuState.h), the in-game (pause) menu state.
// Its screens are in the files before it (include/game/AInGameTwoEntryScreen.h) and
// in game/AInGameMenuScreen.cpp.

#include <new>
#include "toshi/TRenderName.h"
#include "game/AInGameMainMenuState.h"
#include "game/AGUIMenu.h"
#include "game/AInGameMenuScreen.h"
#include "game/AInGameOptionsScreen.h"
#include "game/AInGameMessageScreen.h"
#include "game/AInGameTwoEntryScreen.h"
#include "game/APlasmaBackground.h"
#include "game/T2GUIPolygon.h"
#include "game/AHudData.h"
#include "game/AJoinManager.h"
#include "game/AWorldStateView.h"
#include "game/AGUISystem.h"
#include "game/AGameLoader.h"
#include "game/AGoddardSaveState.h"
#include "game/AControllerRemovedState.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TMath.h"

TFLOAT cosf(TFLOAT a_fValue) __asm__("cosf");

TDEFINE_CLASS_NORUNTIME(AInGameMainMenuState, ANTGameState, 0x10000, 1);

AInGameMainMenuState::AInGameMainMenuState(TINT a_iKind)
{
    m_iKind = a_iKind;
    m_pPlasma = TNULL;
    m_pMenu = TNULL;
    m_iCloseRequested = 0;
    m_iReturnToGame = 0;
    m_iQuitRequested = 0;
    m_pDevice = TNULL;
    ClearCommand(&m_oCommand);
    m_iBackgroundMade = 0;
    m_iFadingIn = 0;
    m_iBackgroundFadingIn = 0;
    m_pMetalBackground = TNULL;
    m_pPulse = TNULL;
    m_fFadeDelay = 0.0f;
    m_fPulseAngle = 0.0f;
    void *pInputMap = AInputMapManagerView::ms_pSingleton->GetInputMap(TPString8::Create(TStringPools::GetTPString8Pool(), "FrontEndInputMap"));
    m_pInputMap = pInputMap;
}

AInGameMainMenuState::AInGameMainMenuState(TINT a_iKind, TUnk7F1CA0A4Command a_oCommand)
    : m_pPlasma(TNULL), m_pMenu(TNULL), m_iCloseRequested(0), m_iReturnToGame(0), m_iQuitRequested(0), m_pDevice(TNULL),
      m_iKind(a_iKind), m_oCommand(a_oCommand), m_iBackgroundMade(0), m_iFadingIn(0), m_fFadeDelay(0.0f),
      m_pMetalBackground(TNULL), m_pPulse(TNULL), m_fPulseAngle(0.0f)
{
    void *pInputMap = AInputMapManagerView::ms_pSingleton->GetInputMap(TPString8::Create(TStringPools::GetTPString8Pool(), "FrontEndInputMap"));
    m_pInputMap = pInputMap;
}

AInGameMainMenuState::~AInGameMainMenuState() {}

void AInGameMainMenuState::Unk7F1CA1DC() {}

void AInGameMainMenuState::OnInsertion()
{
    AGameState::OnInsertion();
    Unk7F1CA1DC();
    switch (m_iKind) {
    case 0:
        StartBackgroundFade(0);
        m_pMenu = new AInGameOptionsScreen(this, 0);
        break;
    case 2:
        StartBackgroundFade(1);
        m_pMenu = new AInGamePlayerScreen(this, 1);
        break;
    case 3:
        StartBackgroundFade(1);
        m_pMenu = new AInGamePlayerScreen(this, 0);
        break;
    case 4:
        StartBackgroundFade(1);
        m_pMenu = new AInGamePlayerScreen(this, 2);
        break;
    case 5:
        m_pMenu = new AControllerLostScreen(this, m_oCommand);
        break;
    case 6:
        CreateQuitPictures();
        m_pMenu = new AInGameQuitScreen(this);
        break;
    case 7:
        m_pMenu = new AInGameHintScreen(this);
        break;
    case 8:
        m_pMenu = new AInGameCharacterScreen(this);
        break;
    case 1:
    default:
        m_pMenu = new AInGamePauseScreen(this);
        break;
    }
    if (m_pDevice)
        m_pMenu->SetDevice(m_pDevice);
    m_pMenu->Open();
}

void AInGameMainMenuState::OnRemoval()
{
    if (m_pPlasma) {
        m_pPlasma->RemoveFromParent();
        delete m_pPlasma;
        m_pPlasma = TNULL;
    }
    if (m_pMetalBackground) {
        m_pMetalBackground->RemoveFromParent();
        delete m_pMetalBackground;
        m_pMetalBackground = TNULL;
    }
    if (m_pPulse) {
        m_pPulse->RemoveFromParent();
        delete m_pPulse;
        m_pPulse = TNULL;
    }
    AGameState::OnRemoval();
}

TBOOL AInGameMainMenuState::Close()
{
    RemoveSelf();
    return TTRUE;
}

static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}
TBOOL AInGameMainMenuState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_pMenu == TNULL) {
        if (m_iCloseRequested == 1 || m_iReturnToGame == 1) {
            Close();
            return TTRUE;
        } else if (m_iQuitRequested == 1) {
            QuitToFrontEnd();
            return TFALSE;
        } else {
            Close();
            return TTRUE;
        }
    }
    m_pMenu->Update(a_fDeltaTime);
    if (m_pMenu == TNULL)
        return TTRUE;
    if (m_iBackgroundMade == 1) {
        if (m_iFadingIn == 1) {
            if (m_fFadeDelay > 0.0f)
                m_fFadeDelay -= a_fDeltaTime;
            else
                UpdateBackgroundFade(a_fDeltaTime);
        } else if (m_iBackgroundFadingIn == 0) {
            m_pPlasma->SetAlpha(1.0f);
        } else {
            m_pPlasma->SetAlpha(AHudData::ms_pSingleton->m_pMenu->m_fBackgroundAlpha);
        }
    }
    if (m_pPulse) {
        m_fPulseAngle += a_fDeltaTime + a_fDeltaTime;
        TMath::NormaliseAngle(m_fPulseAngle);
        TFLOAT fAlpha = (cosf(m_fPulseAngle) + 1.0f) * 0.5f;
        fAlpha = TMath::Max(0.2f, fAlpha);
        TINT iAlpha = (TINT)(fAlpha * 255.0f);
        m_pPulse->m_iColour = MakeColour(iAlpha, 0xFF, iAlpha, 0xFF);
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AInGameMainMenuState::OnActivate()
{
    AGameState::OnActivate();
    m_pMenu->OnActivate();
    AGUISystem::ms_pSingleton->m_uiVisibleMask = 4;
}

void AInGameMainMenuState::OnDeactivate()
{
    if (m_pPlasma)
        m_pPlasma->m_uiFlags &= ~1;
    if (m_pPulse)
        m_pPulse->m_uiFlags &= ~1;
    AGameState::OnDeactivate();
    if (m_pMenu)
        m_pMenu->OnDeactivate();
}

void AInGameMainMenuState::OnSuspend() {}

void AInGameMainMenuState::OnResume(AGameState *a_pPreviousState) {}

TBOOL AInGameMainMenuState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pMenu)
        return m_pMenu->ProcessCommand(a_iCommand, a_pInputEvent);
    return TFALSE;
}

TBOOL AInGameMainMenuState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pMenu)
        return m_pMenu->ProcessInput(a_pInputEvent);
    return TFALSE;
}

void AInGameMainMenuState::OnInputEvent(const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pMenu)
        m_pMenu->OnInputEvent(a_pInputEvent);
}

TBOOL AInGameMainMenuState::OnDeviceInserted(void *a_pInputEvent)
{
    if (m_pMenu)
        return m_pMenu->OnDeviceInserted(a_pInputEvent);
    return TTRUE;
}

TBOOL AInGameMainMenuState::OnDeviceRemoved(void *a_pUnk)
{
    if (m_pMenu && m_iKind == 5 && AJoinManager::IsSingletonCreated() == TTRUE &&
        AJoinManager::ms_pSingleton->m_iJoinMode == 0 && HasFreePlayer(static_cast<TObject *>(a_pUnk)) == TTRUE)
        return m_pMenu->OnDeviceRemoved(a_pUnk);
    if (m_iKind != 0) {
        TryJoin(static_cast<TObject *>(a_pUnk), this);
        if (AWorldStateView::IsSingletonCreated())
            AWorldStateView::ms_pSingleton->m_iJoining = 0;
    } else {
        return AGameState::OnDeviceRemoved(a_pUnk);
    }
}

TBOOL AInGameMainMenuState::OnPlayerDeviceRemoved(TInputDevice *a_pDevice)
{
    return ANTGameState::OnDeviceRemoved(a_pDevice);
}

void AInGameMainMenuState::SetMenu(AInGameMenuScreen *a_pMenu)
{
    if (a_pMenu)
        a_pMenu->Open();
    m_pMenu = a_pMenu;
}

void AInGameMainMenuState::RequestClose()
{
    m_iCloseRequested = 1;
}

void AInGameMainMenuState::RequestQuit()
{
    m_iQuitRequested = 1;
}

void AInGameMainMenuState::QuitToFrontEnd()
{
    AGameLoader::EndLevel(0x12, 0);
}

void AInGameMainMenuState::SetInputEvent(void *a_pInputEvent)
{
    m_pDevice = static_cast<TInputDevice *>(a_pInputEvent);
}

void AInGameMainMenuState::StartBackgroundFade(TINT a_iFadeIn)
{
    m_iBackgroundMade = 1;
    m_iFadingIn = a_iFadeIn;
    m_iBackgroundFadingIn = a_iFadeIn;
    if (a_iFadeIn == 1)
        m_fFadeDelay = AHudData::ms_pSingleton->m_pMenu->m_fBackgroundDelay;
    else
        m_fFadeDelay = 0.0f;
    CreateBackground();
}

void AInGameMainMenuState::CreateBackground()
{
    T2GUIElement *pRoot = g_pT2GUI->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_pPlasma = new APlasmaBackground("data/matlibs/gui_plasma.ttl", "GradientBg", "PlasmaCloud", "PlasmaCloudAdditive");
    m_pPlasma->SetDimensions(fWidth, fHeight);
    pRoot->AddChildHead(m_pPlasma);
    m_pPlasma->Tick(0.0f);
    m_pPlasma->SetAlpha(0.0f);
}

void AInGameMainMenuState::CreateQuitPictures()
{
    m_pMetalBackground = new T2GUIPolygon();
    m_pMetalBackground->CreateMetalBackground();
    g_pT2GUI->m_pRootElement->AddChildHead(m_pMetalBackground);
    m_pPulse = new T2GUIPolygon();
    m_pPulse->CreateMetalOverlay(&m_fPulseAngle);
    g_pT2GUI->m_pRootElement->InsertChildAfter(m_pPulse, m_pMetalBackground);
    m_pMetalBackground->m_uiFlags |= 1;
    m_pPulse->m_uiFlags |= 1;
}

void AInGameMainMenuState::HideQuitPictures()
{
    m_pMetalBackground->m_uiFlags &= ~1;
    m_pPulse->m_uiFlags &= ~1;
}

void AInGameMainMenuState::UpdateBackgroundFade(TFLOAT a_fDeltaTime)
{
    TBOOL bFading = TFALSE;
    TFLOAT fAlpha = a_fDeltaTime * AHudData::ms_pSingleton->m_pMenu->m_fBackgroundFadeSpeed + m_pPlasma->GetPictureAlpha(2);
    TMath::Clip(fAlpha, 0.0f, 1.0f);
    if (fAlpha < AHudData::ms_pSingleton->m_pMenu->m_fBackgroundAlpha) {
        m_pPlasma->SetAlpha(fAlpha);
        bFading = fAlpha < AHudData::ms_pSingleton->m_pMenu->m_fBackgroundAlpha;
    }
    m_iFadingIn = bFading;
}
