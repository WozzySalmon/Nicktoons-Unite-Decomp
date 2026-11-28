// Unit 0x7F007F68-0x7F00879C (was game/Unk7F007F68.cpp):
// AFrontEndPreLevelMovieState (include/game/AFrontEndPreLevelMovieState.h).

#include <new>
// Nothing here uses it, but the original's .rodata has its strings after
// "bad_alloc" (TRenderName.h's "" and "[ERROR]" message, then the two HAL
// names), so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "game/AFrontEndPreLevelMovieState.h"

// The classes AFrontEndPreLevelMovieState uses, named after their
// constructors or their instance pointers, with only what it uses.

// A GUI element (OpenBarnyard's T2GUIElement): its vtable pointer comes
// after its first 0x48 bytes.
class TUnkGUIElement {
public:
    // Takes the element out of its parent's list.
    void Unk7F2AC218() __asm__("fn_7F2AC218");
    void AddChild(TUnkGUIElement *a_pChild) __asm__("fn_7F2AC310");

    TUINT8 m_aUnk00[0x8];
    TUnkGUIElement *m_pParent; // 0x8
    TUINT8 m_aUnk0C[0x3C];

    virtual ~TUnkGUIElement();
    virtual void Unk1(TFLOAT a_fUnk);
    virtual void Unk2();
    virtual void Unk3();
    virtual void Unk4();
    virtual void GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight);
    virtual void SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight);
};

// The plasma background (0x64 bytes, game/Unk7F202744.cpp): a material
// library and three of its materials.
class TUnk7F2029D8 : public TUnkGUIElement {
public:
    TUnk7F2029D8(const TCHAR *a_szMatLib, const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive) __asm__("fn_7F2029D8");

    TUINT8 m_aUnk4C[0x18];
};

// Kept in lbl_80196140 (as in AApplication.cpp): the root GUI element is at 0x4.
class TUnk7F2BA68C {
public:
    void *m_pUnk00;
    TUnkGUIElement *m_pRootElement; // 0x4
};
extern TUnk7F2BA68C *lbl_80196140;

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
    // Removes the states (AApplication.h's Shutdown).
    void Shutdown() __asm__("fn_7F011FD0");

    static TUnk7F0115C4 *ms_pSingleton __asm__("lbl_80195650");
};

// g_oTheApp (AApplication, include/game/AApplication.h), with only its
// state controller: one call here goes through it instead of the
// controller's instance pointer.
class TUnkApp {
public:
    TUINT8 m_aUnk00[0x58];
    TUnk7F0115C4 *m_pStateController; // 0x58
};
extern TUnkApp g_oTheApp;

// The main menu (game/Unk7F006B28.cpp, 0x78 bytes).
class AFrontEndMainMenuState : public AFrontEndState {
public:
    AFrontEndMainMenuState(TBOOL a_bUnk) __asm__("fn_7F006CDC");
    virtual ~AFrontEndMainMenuState();

    TUINT8 m_aUnk58[0x78 - 0x58];
};

// The save state (game/Unk7F1D7108.cpp, 0x6C bytes).
class AGoddardSaveState : public AGameState {
public:
    AGoddardSaveState() __asm__("fn_7F1D72D8");
    virtual ~AGoddardSaveState();

    TUINT8 m_aUnk58[0x6C - 0x58];
};

// A dialog state (0x88 bytes, in game/Unk7F014118.cpp): a text number, where
// to write the answer, and two numbers.
class TUnk7F0147DC : public AGameState {
public:
    TUnk7F0147DC(TINT a_iText, TINT *a_pAnswer, TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F0147DC");
    virtual ~TUnk7F0147DC();

    TUINT8 m_aUnk58[0x88 - 0x58];
};

// Returns a level's 0x50-byte entry in a table (ANickToonsWorldState's unit).
const void *Unk7F06D3C0(TINT a_iLevel) __asm__("fn_7F06D3C0");
// Loads that level (AGameLoader's unit).
void Unk7F00FD48(const void *a_pLevel) __asm__("fn_7F00FD48");

const TINT AFrontEndPreLevelMovieState::ms_aiLevels[4] = { 14, 4, 17, 18 };

static const TCHAR *s_apszMovies0[3] __asm__("lbl_800B6F78") = { "L0_CS1", "Intro", "L0_CS3" };
static const TCHAR *s_apszMovies1[1] __asm__("lbl_80195640") = { "L5_CS1" };
static const TCHAR *s_apszMovies2[1] __asm__("lbl_80195644") = { "L12_CS1" };
static const TCHAR *s_apszMovies3[1] __asm__("lbl_80195648") = { "L14_CS2" };

const AFrontEndPreLevelMovieState::LevelMovies AFrontEndPreLevelMovieState::ms_aLevelMovies[4] = {
    { s_apszMovies0, 3 },
    { s_apszMovies1, 1 },
    { s_apszMovies2, 1 },
    { s_apszMovies3, 1 },
};

TDEFINE_CLASS(AFrontEndPreLevelMovieState, AFrontEndState, 0x10000, 4);

AFrontEndPreLevelMovieState::AFrontEndPreLevelMovieState(TBOOL a_bAskFirst)
{
    m_iLevel = -1;
    m_iMovie = 0;
    m_bSkip = TFALSE;
    if (a_bAskFirst)
        m_bAskFirst = TTRUE;
    else
        m_bAskFirst = TFALSE;
    m_pBackground = TNULL;
    // Stored after the string is released: a local.
    void *pInputMap = TUnk801956AC::ms_pSingleton->GetInputMap(TPString8::Create(TUnk80196050::GetTPString8Pool(), "SplashStateMap"));
    m_pInputMap = pInputMap;
}

AFrontEndPreLevelMovieState::~AFrontEndPreLevelMovieState()
{
}

void AFrontEndPreLevelMovieState::SetLevel(TINT a_iLevel)
{
    for (TINT i = 0; i < 4; i++) {
        if (ms_aiLevels[i] == a_iLevel) {
            m_iLevel = i;
            break;
        }
    }

    m_iMovie = 0;
}

TBOOL AFrontEndPreLevelMovieState::HasMoreMovies()
{
    return m_iMovie < ms_aLevelMovies[m_iLevel].m_iNumMovies;
}

TBOOL AFrontEndPreLevelMovieState::OnUpdate(TFLOAT a_fDeltaTime)
{
    AFrontEndState::OnUpdate(a_fDeltaTime);

    TBOOL bAskFirst = m_bAskFirst;

    if (bAskFirst == TFALSE) {
        if (m_bSkip || !AMoviePlayer::ms_pSingleton->IsMoviePlaying()) {
            if (AMoviePlayer::ms_pSingleton->IsMoviePlaying())
                AMoviePlayer::ms_pSingleton->StopMovie();

            if (HasMoreMovies()) {
                m_bSkip = TFALSE;
                PlayMovie(m_iMovie++);
            } else {
                TUnk7F055728::ms_pSingleton->m_bUnk50 = TTRUE;

                if (m_iLevel == 3) {
                    TUnk7F0115C4::ms_pSingleton->Shutdown();
                    TUnk7F0115C4::ms_pSingleton->PushState(new AFrontEndMainMenuState(TTRUE));
                } else {
                    Unk7F00FD48(Unk7F06D3C0(ms_aiLevels[m_iLevel]));
                }
            }
        }
    } else {
        TINT iAnswer = m_iAnswer;

        if (iAnswer == 0) {
            AGoddardSaveState *pSaveState = new AGoddardSaveState();
            g_oTheApp.m_pStateController->PushState(pSaveState);
            m_bAskFirst = TFALSE;
        } else if (iAnswer == 1) {
            PlayMovie(m_iMovie++);
            m_bAskFirst = TFALSE;

            TUnk7F2029D8 *pBackground = m_pBackground;

            if (pBackground) {
                pBackground->Unk7F2AC218();
                pBackground->m_pParent = TNULL;
                delete m_pBackground;
                m_pBackground = TNULL;
            }
        }
    }

    return TTRUE;
}

void AFrontEndPreLevelMovieState::PlayMovie(TINT a_iIndex)
{
    TUnk7F055728::ms_pSingleton->m_bUnk50 = TFALSE;

    const TCHAR *szRegion = "_NTSC";
    TString8 strName;
    strName.Format("%s%s", ms_aLevelMovies[m_iLevel].m_apszMovies[a_iIndex], szRegion);
    AMoviePlayer::ms_pSingleton->PlayMovie(strName.m_pBuffer, 0, ASoundManager::ms_pSingleton->Unk7F03D688(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame")));
}

void AFrontEndPreLevelMovieState::OnActivate()
{
    AFrontEndState::OnActivate();

    if (m_bAskFirst == TFALSE) {
        PlayMovie(m_iMovie++);
        return;
    }

    AddChildState(new TUnk7F0147DC(0x125, &m_iAnswer, 2, 0));

    TUnkGUIElement *pRoot = lbl_80196140->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);

    m_pBackground = new TUnk7F2029D8("data/matlibs/gui_plasma.ttl", "GradientBg", "PlasmaCloud", "PlasmaCloudAdditive");
    m_pBackground->SetDimensions(fWidth, fHeight);
    pRoot->AddChild(m_pBackground);
    m_pBackground->Unk1(0.0f);
}

void AFrontEndPreLevelMovieState::OnDeactivate()
{
    m_iMovie = 0;
    AMoviePlayer::ms_pSingleton->StopMovie();
    AFrontEndState::OnDeactivate();
}

void AFrontEndPreLevelMovieState::OnRemoval()
{
    TUnk7F2029D8 *pBackground = m_pBackground;

    if (pBackground) {
        pBackground->Unk7F2AC218();
        pBackground->m_pParent = TNULL;
        delete m_pBackground;
        m_pBackground = TNULL;
    }

    AFrontEndState::OnRemoval();
}

TBOOL AFrontEndPreLevelMovieState::ProcessCommand(TINT a_iCommand, const void *a_pInputEvent)
{
    if (m_bAskFirst == TTRUE)
        return AFrontEndState::ProcessCommand(a_iCommand, a_pInputEvent);

    if (a_iCommand == 7)
        m_bSkip = TTRUE;

    return TTRUE;
}
