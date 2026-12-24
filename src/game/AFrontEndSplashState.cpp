// Unit 0x7F00879C-0x7F008F88 (was game/Unk7F00879C.cpp): AFrontEndSplashState
// (include/game/AFrontEndSplashState.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc" (TRenderName.h's "" and "[ERROR]" message, then the two HAL
// names), so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "game/AFrontEndSplashState.h"
#include "toshi/T2Locale.h"
#include "game/AMenuFont.h"

// The classes AFrontEndSplashState uses, named after their constructors or
// their instance pointers, with only what it uses.

// A text box (0xEC bytes, in game/AGUIFramedText.cpp).
class AGUIFramedText : public AGUIMenuEntry {
public:
    AGUIFramedText() __asm__("__14AGUIFramedText");
    void SetText(AMenuFont *a_pFont, TFLOAT a_fWidth, const TWCHAR *a_wszText, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3) __asm__("SetText__14AGUIFramedTextP9AMenuFontfPCUsfff");

    TUINT8 m_aUnk58[0xEC - 0x58];
};

// The GUI system (as in AGameState.cpp).
class AGUISystemView {
public:
    TUINT8 m_aUnk00[0xCC];
    T2GUIElement *m_pUnkCC; // 0xCC

    static AGUISystemView *ms_pSingleton __asm__("_t10TSingleton1Z10AGUISystem.ms_pSingleton");
};

// The movie player (see src/game/AFrontEndMovieState.cpp).
class AMoviePlayer {
public:
    TUINT8 m_aUnk00[0x20];

    virtual ~AMoviePlayer();
    virtual TBOOL PlayMovie(const TCHAR *a_szName, TUINT32 a_eFlags, TFLOAT a_fVolume) = 0;
    virtual void StopMovie() = 0;
    virtual void PauseMovie(TBOOL a_bPause) = 0;
    virtual void Mute(TBOOL a_bMute);
    virtual TBOOL IsMoviePlaying() = 0;

    static AMoviePlayer *ms_pSingleton __asm__("_t10TSingleton1Z12AMoviePlayer.ms_pSingleton");
};

// The sound manager (game/Unk7F037D6C.cpp).
class ASoundManager {
public:
    // Plays sound a_iSound?
    void PlayCue(TINT a_iSound) __asm__("PlayCue__13ASoundManageri");
    // Looks a_rName up in a tree and returns a float of that entry (the
    // volume of a group of sounds?).
    TFLOAT GetCategoryVolume(const TPString8 &a_rName) __asm__("GetCategoryVolume__13ASoundManagerRC9TPString8");

    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static ASoundManager *ms_pSingleton __asm__("_t10TSingleton1Z13ASoundManager.ms_pSingleton");
};

// The input map manager (AApplication.cpp's AInputMapManagerView).
class AInputMapManagerView {
public:
    void *GetInputMap(const TPString8 &a_rName) __asm__("FindMap__16AInputMapManagerRC9TPString8");

    static AInputMapManagerView *ms_pSingleton __asm__("_t10TSingleton1Z16AInputMapManager.ms_pSingleton");
};

// The game state controller (AApplication.h's AGameStateController, OpenBarnyard's
// AGameStateController).
class AGameStateController {
public:
    void PushState(AGameState *a_pState) __asm__("PushState__20AGameStateControllerP10AGameState");
    // Removes the states (AApplication.h's Shutdown).
    void Shutdown() __asm__("Shutdown__20AGameStateController");

    static AGameStateController *ms_pSingleton __asm__("_t10TSingleton1Z20AGameStateController.ms_pSingleton");
};

// The main menu (game/Unk7F006B28.cpp, 0x78 bytes).
class AFrontEndMainMenuState : public AFrontEndState {
public:
    AFrontEndMainMenuState(TBOOL a_bUnk) __asm__("__22AFrontEndMainMenuStatei");
    virtual ~AFrontEndMainMenuState();

    TUINT8 m_aUnk58[0x78 - 0x58];
};

TDEFINE_CLASS(AFrontEndSplashState, AFrontEndState, 0x10000, 4);

AFrontEndSplashState::AFrontEndSplashState()
    : m_pText(TNULL), m_iStep(0), m_fTimer(0.0f)
{
    // Stored after the string is released: a local.
    void *pInputMap = AInputMapManagerView::ms_pSingleton->GetInputMap(TPString8::Create(TStringPools::GetTPString8Pool(), "SplashStateMap"));
    m_pInputMap = pInputMap;
}

AFrontEndSplashState::~AFrontEndSplashState()
{
}

TBOOL AFrontEndSplashState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_iStep == 2 && a_iCommand == 7) {
        if (ASoundManager::IsSingletonCreated() == TTRUE)
            ASoundManager::ms_pSingleton->PlayCue(5);

        GoToMainMenu();
    }

    return TTRUE;
}

TBOOL AFrontEndSplashState::ProcessInactiveDeviceInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    return AFrontEndState::ProcessInactiveDeviceInput(a_pInputEvent);
}

void AFrontEndSplashState::OnInputEvent(const TInputInterface::InputEvent *a_pInputEvent)
{
    if (a_pInputEvent->m_eEventType == TInputInterface::EVENT_TYPE_GONE_DOWN && m_iStep == 1 &&
        AMoviePlayer::ms_pSingleton->IsMoviePlaying() == TTRUE)
        AMoviePlayer::ms_pSingleton->StopMovie();
}

void AFrontEndSplashState::OnInsertion()
{
    AFrontEndState::OnInsertion();

    AMenuFont *pFont = AMenuFont::ms_pSingleton;
    T2Locale::ms_pSingleton->GetString(m_wszText, 0x40, 0x40B);

    m_pText = new AGUIFramedText();
    m_pText->SetText(pFont, pFont->GetWidth(m_wszText, 1.0f), m_wszText, 0.0f, 1.0f, 1.25f);
    m_pText->SetEnabled(TTRUE);
    m_pText->Highlight();
    m_pText->m_uiFlags &= ~1;
}

void AFrontEndSplashState::OnRemoval()
{
    AFrontEndState::OnRemoval();

    AGUIFramedText *pText = m_pText;

    if (pText) {
        pText->RemoveFromParent();
        delete m_pText;
        m_pText = TNULL;
    }

    m_oPicture.DestroyPictures();
    m_oPicture.RemoveFromParent();
    AMoviePlayer::ms_pSingleton->StopMovie();
}

TBOOL AFrontEndSplashState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_pText->UpdateEntry(a_fDeltaTime);

    switch (m_iStep) {
    case 0:
        AMoviePlayer::ms_pSingleton->PlayMovie("Intro_NTSC", 0, ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame")));
        m_iStep = 1;
        break;
    case 1:
        if (!AMoviePlayer::ms_pSingleton->IsMoviePlaying()) {
            m_iStep = 2;
            m_pText->m_uiFlags |= 1;
            m_fTimer = 30.0f;
            lbl_80196140->m_pRootElement->AddChildHead(&m_oPicture);
            m_oPicture.SetTexture("bkg_NTU_startscreen_NTSC");
        }
        break;
    case 2:
        m_fTimer -= a_fDeltaTime;
        if (m_fTimer > 0.0f)
            break;

        m_iStep = 0;
        m_pText->m_uiFlags &= ~1;
        m_oPicture.DestroyPictures();
        m_oPicture.RemoveFromParent();
        break;
    }

    return AFrontEndState::OnUpdate(a_fDeltaTime);
}

void AFrontEndSplashState::GoToMainMenu()
{
    AGameStateController::ms_pSingleton->Shutdown();
    AGameStateController::ms_pSingleton->PushState(new AFrontEndMainMenuState(TFALSE));
}

void AFrontEndSplashState::OnActivate()
{
    AFrontEndState::OnActivate();

    m_pText->RemoveFromParent();
    // The parent is read before the stores: a local.
    T2GUIElement *pParent = AGUISystemView::ms_pSingleton->m_pUnkCC;
    m_pText->m_iUnk30 = m_pText->m_iUnk2C = 7;
    pParent->AddChildTail(m_pText);
}

void AFrontEndSplashState::OnDeactivate()
{
    AFrontEndState::OnDeactivate();

    m_pText->RemoveFromParent();
    AMoviePlayer::ms_pSingleton->StopMovie();
}
