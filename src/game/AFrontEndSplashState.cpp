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

// The classes AFrontEndSplashState uses, named after their constructors or
// their instance pointers, with only what it uses.

class TUnk801956C0;

// A text box (0xEC bytes, in game/Unk7F202744.cpp).
class TUnk7F214FF0 : public TUnk7F038B90 {
public:
    TUnk7F214FF0() __asm__("fn_7F214FF0");
    void SetText(TUnk801956C0 *a_pFont, const TWCHAR *a_wszText, TFLOAT a_fWidth, TFLOAT a_fUnk1, TFLOAT a_fUnk2, TFLOAT a_fUnk3) __asm__("fn_7F21515C");

    TUINT8 m_aUnk58[0xEC - 0x58];
};

// The font.
class TUnk801956C0 {
public:
    // The width of a_wszText at a_fScale?
    TFLOAT GetWidth(const TWCHAR *a_wszText, TFLOAT a_fScale) __asm__("fn_7F2AD250");

    static TUnk801956C0 *ms_pSingleton __asm__("lbl_801956C0");
};

// The text table: copies string a_iString into a_wszBuffer and returns it
// (TNULL, with an empty buffer, if there is no such string).
class TUnk80196100 {
public:
    TWCHAR *GetString(TWCHAR *a_wszBuffer, TINT a_iSize, TINT a_iString) __asm__("fn_7F2AF674");

    static TUnk80196100 *ms_pSingleton __asm__("lbl_80196100");
};

// The GUI system (as in AGameState.cpp).
class TUnk801956D8 {
public:
    TUINT8 m_aUnk00[0xCC];
    TUnkGUIElement *m_pUnkCC; // 0xCC

    static TUnk801956D8 *ms_pSingleton __asm__("lbl_801956D8");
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

    static AMoviePlayer *ms_pSingleton __asm__("lbl_80195830");
};

// The sound manager (game/Unk7F037D6C.cpp).
class ASoundManager {
public:
    // Plays sound a_iSound?
    void Unk7F03CBE8(TINT a_iSound) __asm__("fn_7F03CBE8");
    // Looks a_rName up in a tree and returns a float of that entry (the
    // volume of a group of sounds?).
    TFLOAT Unk7F03D688(const TPString8 &a_rName) __asm__("fn_7F03D688");

    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }
    static ASoundManager *ms_pSingleton __asm__("lbl_80195730");
};

// The input map manager (AApplication.cpp's TUnk801956AC).
class TUnk801956AC {
public:
    void *GetInputMap(const TPString8 &a_rName) __asm__("fn_7F028BA0");

    static TUnk801956AC *ms_pSingleton __asm__("lbl_801956AC");
};

// The game state controller (AApplication.h's TUnk7F0115C4, OpenBarnyard's
// AGameStateController).
class TUnk7F0115C4 {
public:
    void PushState(AGameState *a_pState) __asm__("fn_7F011918");
    // Removes the states (AApplication.h's Shutdown).
    void Shutdown() __asm__("fn_7F011FD0");

    static TUnk7F0115C4 *ms_pSingleton __asm__("lbl_80195650");
};

// The main menu (game/Unk7F006B28.cpp, 0x78 bytes).
class AFrontEndMainMenuState : public AFrontEndState {
public:
    AFrontEndMainMenuState(TBOOL a_bUnk) __asm__("fn_7F006CDC");
    virtual ~AFrontEndMainMenuState();

    TUINT8 m_aUnk58[0x78 - 0x58];
};

TDEFINE_CLASS(AFrontEndSplashState, AFrontEndState, 0x10000, 4);

AFrontEndSplashState::AFrontEndSplashState()
    : m_pText(TNULL), m_iStep(0), m_fTimer(0.0f)
{
    // Stored after the string is released: a local.
    void *pInputMap = TUnk801956AC::ms_pSingleton->GetInputMap(TPString8::Create(TUnk80196050::GetTPString8Pool(), "SplashStateMap"));
    m_pInputMap = pInputMap;
}

AFrontEndSplashState::~AFrontEndSplashState()
{
}

TBOOL AFrontEndSplashState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_iStep == 2 && a_iCommand == 7) {
        if (ASoundManager::IsSingletonCreated() == TTRUE)
            ASoundManager::ms_pSingleton->Unk7F03CBE8(5);

        Unk7F008D84();
    }

    return TTRUE;
}

TBOOL AFrontEndSplashState::Unk5(const TInputInterface::InputEvent *a_pInputEvent)
{
    return AFrontEndState::Unk5(a_pInputEvent);
}

void AFrontEndSplashState::Unk4(const TInputInterface::InputEvent *a_pInputEvent)
{
    if (a_pInputEvent->m_eEventType == TInputInterface::EVENT_TYPE_GONE_DOWN && m_iStep == 1 &&
        AMoviePlayer::ms_pSingleton->IsMoviePlaying() == TTRUE)
        AMoviePlayer::ms_pSingleton->StopMovie();
}

void AFrontEndSplashState::OnInsertion()
{
    AFrontEndState::OnInsertion();

    TUnk801956C0 *pFont = TUnk801956C0::ms_pSingleton;
    TUnk80196100::ms_pSingleton->GetString(m_wszText, 0x40, 0x40B);

    m_pText = new TUnk7F214FF0();
    m_pText->SetText(pFont, m_wszText, pFont->GetWidth(m_wszText, 1.0f), 0.0f, 1.0f, 1.25f);
    m_pText->SetEnabled(TTRUE);
    m_pText->Unk11();
    m_pText->m_uiFlags &= ~1;
}

void AFrontEndSplashState::OnRemoval()
{
    AFrontEndState::OnRemoval();

    TUnk7F214FF0 *pText = m_pText;

    if (pText) {
        pText->RemoveFromParent();
        delete m_pText;
        m_pText = TNULL;
    }

    m_oPicture.Unk7F038488();
    m_oPicture.RemoveFromParent();
    AMoviePlayer::ms_pSingleton->StopMovie();
}

TBOOL AFrontEndSplashState::OnUpdate(TFLOAT a_fDeltaTime)
{
    m_pText->Unk13(a_fDeltaTime);

    switch (m_iStep) {
    case 0:
        AMoviePlayer::ms_pSingleton->PlayMovie("Intro_NTSC", 0, ASoundManager::ms_pSingleton->Unk7F03D688(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame")));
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
        m_oPicture.Unk7F038488();
        m_oPicture.RemoveFromParent();
        break;
    }

    return AFrontEndState::OnUpdate(a_fDeltaTime);
}

void AFrontEndSplashState::Unk7F008D84()
{
    TUnk7F0115C4::ms_pSingleton->Shutdown();
    TUnk7F0115C4::ms_pSingleton->PushState(new AFrontEndMainMenuState(TFALSE));
}

void AFrontEndSplashState::OnActivate()
{
    AFrontEndState::OnActivate();

    m_pText->RemoveFromParent();
    // The parent is read before the stores: a local.
    TUnkGUIElement *pParent = TUnk801956D8::ms_pSingleton->m_pUnkCC;
    m_pText->m_iUnk30 = m_pText->m_iUnk2C = 7;
    pParent->AddChildTail(m_pText);
}

void AFrontEndSplashState::OnDeactivate()
{
    AFrontEndState::OnDeactivate();

    m_pText->RemoveFromParent();
    AMoviePlayer::ms_pSingleton->StopMovie();
}
