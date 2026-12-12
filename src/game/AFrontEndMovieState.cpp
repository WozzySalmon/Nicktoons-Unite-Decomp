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
#include "game/AFrontEndSplashState.h"
#include "game/TUnkGUIElement.h"

// The classes AFrontEndMovieState uses, named after their constructors or
// their instance pointers, with only what it uses.

// The movie player (game/Unk7F0516D4.cpp, which has "Data/Movies/%s.bik"):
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

    static AMoviePlayer *ms_pSingleton __asm__("_t10TSingleton1Z12AMoviePlayer.ms_pSingleton");
};

// The sound manager (game/Unk7F037D6C.cpp).
class ASoundManager {
public:
    // Looks a_rName up in a tree and returns a float of that entry (the
    // volume of a group of sounds?).
    TFLOAT Unk7F03D688(const TPString8 &a_rName) __asm__("Unk7F03D688__13ASoundManagerRC9TPString8");

    static ASoundManager *ms_pSingleton __asm__("_t10TSingleton1Z13ASoundManager.ms_pSingleton");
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
    void *GetInputMap(const TPString8 &a_rName) __asm__("FindMap__16AInputMapManagerRC9TPString8");

    static TUnk801956AC *ms_pSingleton __asm__("_t10TSingleton1Z16AInputMapManager.ms_pSingleton");
};

// The game state controller (AApplication.h's TUnk7F0115C4, OpenBarnyard's
// AGameStateController).
class TUnk7F0115C4 {
public:
    void PushState(AGameState *a_pState) __asm__("PushState__12TUnk7F0115C4P10AGameState");
    // AApplication calls it on shutdown (AApplication.h's Shutdown); here it
    // removes the states before the splash state is pushed.
    void Shutdown() __asm__("Shutdown__12TUnk7F0115C4");

    static TUnk7F0115C4 *ms_pSingleton __asm__("_t10TSingleton1Z12TUnk7F0115C4.ms_pSingleton");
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
        if (!(m_fTimer <= 0.0f))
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
    pRoot->AddChildHead(m_pPicture);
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
        pPicture->RemoveFromParent();
        delete m_pPicture;
        m_pPicture = TNULL;
    }
}

TBOOL AFrontEndMovieState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_iStep != 0 && a_iCommand == 7)
        m_bSkip = TTRUE;

    return TTRUE;
}
