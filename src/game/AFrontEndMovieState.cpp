// Unit 0x7F0077A0-0x7F007F68 (was game/Unk7F0077A0.cpp): AFrontEndMovieState
// (include/game/AFrontEndMovieState.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc" (TRenderName.h's "" and "[ERROR]" message, then the two HAL
// names), so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "game/AFrontEndMovieState.h"

// The classes AFrontEndMovieState uses, named after their constructors or
// their instance pointers, with only what it uses.

// A GUI element (OpenBarnyard's T2GUIElement): its vtable pointer comes
// after its first 0x48 bytes.
class TUnkGUIElement {
public:
    // Takes the element out of its parent's list.
    void Unk7F2AC218() __asm__("fn_7F2AC218");
    void AddChild(TUnkGUIElement *a_pChild) __asm__("fn_7F2AC310");

    TUINT8 m_aUnk00[0x8];
    TUnkGUIElement *m_pParent; // 0x8
    TUINT8 m_aUnk0C[0x34];
    TUINT32 m_uiFlags;         // 0x40: 1 shown
    TUINT32 m_uiUnk44;         // 0x44

    virtual ~TUnkGUIElement();
    virtual void Unk1();
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
};

// A picture (0x68 bytes).
class TUnk7F03800C : public TUnkGUIElement {
public:
    TUnk7F03800C() __asm__("fn_7F03800C");
    void Unk7F038488() __asm__("fn_7F038488");
    // a_szName is a texture name ("bkg_...").
    void SetTexture(const TCHAR *a_szName) __asm__("fn_7F0380A4");

    TUINT8 m_aUnk4C[0x1C];
};

// Kept in lbl_80196140 (as in AApplication.cpp): the root GUI element is at 0x4.
class TUnk7F2BA68C {
public:
    void *m_pUnk00;
    TUnkGUIElement *m_pRootElement; // 0x4
};
extern TUnk7F2BA68C *lbl_80196140;

// The movie player (game/Unk7F051598.cpp, which has "Data/Movies/%s.bik"):
// its slots are OpenBarnyard's AMoviePlayer's, but it isn't a TTask. Its
// vtable pointer comes after its first 0x20 bytes (a TGenericEmitter at 0x4).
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
    // Looks a_rName up in a tree and returns a float of that entry (the
    // volume of a group of sounds?).
    TFLOAT Unk7F03D688(const TPString8 &a_rName) __asm__("fn_7F03D688");

    static ASoundManager *ms_pSingleton __asm__("lbl_80195730");
};

// The render manager (AApplication.h's TUnk7F055728).
class TUnk7F055728 {
public:
    TUINT8 m_aUnk00[0x50];
    TBOOL m_bUnk50; // 0x50: TFALSE while a movie plays

    static TUnk7F055728 *ms_pSingleton __asm__("lbl_80195858");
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
    // AApplication calls it on shutdown (AApplication.h's Shutdown); here it
    // removes the states before the splash state is pushed.
    void Shutdown() __asm__("fn_7F011FD0");

    static TUnk7F0115C4 *ms_pSingleton __asm__("lbl_80195650");
};

// The state that comes next (game/Unk7F00879C.cpp, 0x14C bytes).
class AFrontEndSplashState : public AFrontEndState {
public:
    AFrontEndSplashState() __asm__("fn_7F00880C");
    virtual ~AFrontEndSplashState();

    TUINT8 m_aUnk58[0x14C - 0x58];
};

// The pictures and movies, in the order they are shown. One array: six
// separate pointers would be in .sdata.
static const TCHAR *s_apszNames[6] __asm__("lbl_800B6F60") = {
    "bkg_Legal_NTU_NTSC_ENG",
    "Nick_NTSC",
    "THQ_NTSC",
    "bkg_BTE_Logo_NTSC",
    "bkg_Bink_NTSC",
    "bkg_FMOD_NTSC",
};

TDEFINE_CLASS(AFrontEndMovieState, AFrontEndState, 0x10000, 4);

AFrontEndMovieState::AFrontEndMovieState()
{
    m_pPicture = TNULL;
    m_iStep = 0;
    m_bSkip = TFALSE;
    m_fTimer = 5.0f;
    // Stored after the string is released: a local.
    void *pInputMap = TUnk801956AC::ms_pSingleton->GetInputMap(TPString8::Create(TUnk80196050::GetTPString8Pool(), "SplashStateMap"));
    m_pInputMap = pInputMap;
}

AFrontEndMovieState::~AFrontEndMovieState()
{
}

void AFrontEndMovieState::OnInsertion()
{
    AFrontEndState::OnInsertion();
}

void AFrontEndMovieState::OnRemoval()
{
    AFrontEndState::OnRemoval();
}

void AFrontEndMovieState::Unk26()
{
}

// NonMatching (one instruction short): in case 0 the original sets up a new
// zero (li r10) for the m_bSkip and m_bUnk50 stores; here GCC reuses the
// switch value, known to be 0 there (CSE follows the jump into the case).
// The original does reuse it for the string release in the shared tail,
// so it's not a compiler difference: 3.5 to 3.9.3 all give this code, and
// only -fno-cse-follow-jumps gives a fresh zero (but then the switch value
// isn't kept in r31). AWaterMesh::Create (src/game/AWaterShader.cpp) has
// the same problem. Tried: the stores in every order, m_iStep++, the switch
// on a local, `return TTRUE` instead of `break`, an if/else, inline setters
// (SetFlag, SetVisible, a setter for m_bUnk50), bool members and
// true/false.
TBOOL AFrontEndMovieState::OnUpdate(TFLOAT a_fDeltaTime)
{
    AFrontEndState::OnUpdate(a_fDeltaTime);

    switch (m_iStep) {
    case 0:
        m_fTimer -= a_fDeltaTime;
        if (m_fTimer > 0.0f)
            break;

        m_bSkip = TFALSE;
        m_iStep = 1;
        m_pPicture->m_uiFlags &= ~1;
        TUnk7F055728::ms_pSingleton->m_bUnk50 = TFALSE;
        AMoviePlayer::ms_pSingleton->PlayMovie(s_apszNames[1], 0, ASoundManager::ms_pSingleton->Unk7F03D688(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame")));
        break;
    case 1:
        if (!m_bSkip && AMoviePlayer::ms_pSingleton->IsMoviePlaying())
            break;

        if (AMoviePlayer::ms_pSingleton->IsMoviePlaying())
            AMoviePlayer::ms_pSingleton->StopMovie();

        m_iStep = 2;
        m_bSkip = TFALSE;
        AMoviePlayer::ms_pSingleton->PlayMovie(s_apszNames[2], 0, ASoundManager::ms_pSingleton->Unk7F03D688(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame")));
        break;
    case 2:
        if (!m_bSkip && AMoviePlayer::ms_pSingleton->IsMoviePlaying())
            break;

        if (AMoviePlayer::ms_pSingleton->IsMoviePlaying())
            AMoviePlayer::ms_pSingleton->StopMovie();

        m_iStep = 3;
        m_bSkip = TFALSE;
        m_fTimer = 5.0f;
        m_pPicture->Unk7F038488();
        m_pPicture->SetTexture(s_apszNames[3]);
        m_pPicture->m_uiFlags |= 1;
        TUnk7F055728::ms_pSingleton->m_bUnk50 = TTRUE;
        break;
    case 3:
        m_fTimer -= a_fDeltaTime;
        if (!m_bSkip && m_fTimer > 0.0f)
            break;

        m_bSkip = TFALSE;
        m_fTimer = 5.0f;
        m_pPicture->Unk7F038488();
        m_iStep = 4;
        m_pPicture->SetTexture(s_apszNames[4]);
        break;
    case 4:
        m_fTimer -= a_fDeltaTime;
        if (!m_bSkip && m_fTimer > 0.0f)
            break;

        m_bSkip = TFALSE;
        m_fTimer = 5.0f;
        m_pPicture->Unk7F038488();
        m_iStep = 5;
        m_pPicture->SetTexture(s_apszNames[5]);
        break;
    case 5:
        m_fTimer -= a_fDeltaTime;
        if (!m_bSkip && m_fTimer > 0.0f)
            break;

        m_bSkip = TFALSE;
        TUnk7F0115C4::ms_pSingleton->Shutdown();
        TUnk7F0115C4::ms_pSingleton->PushState(new AFrontEndSplashState());
        break;
    }

    return TTRUE;
}

void AFrontEndMovieState::OnActivate()
{
    AFrontEndState::OnActivate();

    TUnkGUIElement *pRoot = lbl_80196140->m_pRootElement;
    m_pPicture = new TUnk7F03800C();
    pRoot->AddChild(m_pPicture);
    m_pPicture->SetTexture(s_apszNames[0]);

    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_pPicture->SetDimensions(fWidth, fHeight);
}

void AFrontEndMovieState::OnDeactivate()
{
    AFrontEndState::OnDeactivate();

    TUnk7F055728::ms_pSingleton->m_bUnk50 = TTRUE;
    AMoviePlayer::ms_pSingleton->StopMovie();

    TUnk7F03800C *pPicture = m_pPicture;

    if (pPicture) {
        pPicture->Unk7F2AC218();
        pPicture->m_pParent = TNULL;
        delete m_pPicture;
        m_pPicture = TNULL;
    }
}

TBOOL AFrontEndMovieState::ProcessCommand(TINT a_iCommand, const void *a_pInputEvent)
{
    if (m_iStep != 0 && a_iCommand == 7)
        m_bSkip = TTRUE;

    return TTRUE;
}
