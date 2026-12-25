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
#include "game/AGameLoader.h"
#include "game/ANTGameState.h"
#include "game/T2GUIElement.h"
#include "game/TLevelEntry.h"
#include "game/AQuestionDialogState.h"

// The classes AFrontEndPreLevelMovieState uses, named after their
// constructors or their instance pointers, with only what it uses.

// The plasma background (0x64 bytes, game/APlasmaBackground.cpp): a material
// library and three of its materials.
class APlasmaBackground : public T2GUIElement {
public:
    APlasmaBackground(const TCHAR *a_szMatLib, const TCHAR *a_szGradient, const TCHAR *a_szCloud, const TCHAR *a_szCloudAdditive);

    TUINT8 m_aUnk4C[0x18];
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
    // Looks a_rName up in a tree and returns a float of that entry (the
    // volume of a group of sounds?).
    TFLOAT GetCategoryVolume(const TPString8 &a_rName) __asm__("GetCategoryVolume__13ASoundManagerRC9TPString8");

    static ASoundManager *ms_pSingleton __asm__("_t10TSingleton1Z13ASoundManager.ms_pSingleton");
};

// The render manager (AApplication.h's ARenderer).
class ARenderer {
public:
    TUINT8 m_aUnk00[0x50];
    TBOOL m_bUnk50; // 0x50: TFALSE while a movie plays

    static ARenderer *ms_pSingleton __asm__("g_pRenderer");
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

// g_oTheApp (AApplication, include/game/AApplication.h), with only its
// state controller: one call here goes through it instead of the
// controller's instance pointer.
class AApplicationView {
public:
    TUINT8 m_aUnk00[0x58];
    AGameStateController *m_pStateController; // 0x58
};
extern AApplicationView g_oTheApp;

// The main menu (game/ATRBLoad.cpp, 0x78 bytes).
class AFrontEndMainMenuState : public AFrontEndState {
public:
    AFrontEndMainMenuState(TBOOL a_bUnk) __asm__("__22AFrontEndMainMenuStatei");
    virtual ~AFrontEndMainMenuState();

    TUINT8 m_aUnk58[0x78 - 0x58];
};

// The save state (game/Unk7F1D7108.cpp, 0x6C bytes).
class AGoddardSaveState : public ANTGameState {
public:
    AGoddardSaveState() __asm__("__17AGoddardSaveState");
    virtual ~AGoddardSaveState();

    TUINT8 m_aUnk58[0x6C - 0x58];
};


// Returns a level's 0x50-byte entry in a table (ANickToonsWorldState's unit).
// Loads that level (AGameLoader's unit).

TDEFINE_CLASS(AFrontEndPreLevelMovieState, AFrontEndState, 0x10000, 4);

const TINT AFrontEndPreLevelMovieState::ms_aiLevels[4] = { 14, 4, 17, 18 };

static const TCHAR *s_apszMovies0[3] __asm__("s_apszMovies0") = { "L0_CS1", "Intro", "L0_CS3" };
static const TCHAR *s_apszMovies1[1] __asm__("s_apszMovies1") = { "L5_CS1" };
static const TCHAR *s_apszMovies2[1] __asm__("s_apszMovies2") = { "L12_CS1" };
static const TCHAR *s_apszMovies3[1] __asm__("s_apszMovies3") = { "L14_CS2" };

const AFrontEndPreLevelMovieState::LevelMovies AFrontEndPreLevelMovieState::ms_aLevelMovies[4] = {
    { s_apszMovies0, 3 },
    { s_apszMovies1, 1 },
    { s_apszMovies2, 1 },
    { s_apszMovies3, 1 },
};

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
    void *pInputMap = AInputMapManagerView::ms_pSingleton->GetInputMap(TPString8::Create(TStringPools::GetTPString8Pool(), "SplashStateMap"));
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
                ARenderer::ms_pSingleton->m_bUnk50 = TTRUE;

                if (m_iLevel == 3) {
                    AGameStateController::ms_pSingleton->Shutdown();
                    AGameStateController::ms_pSingleton->PushState(new AFrontEndMainMenuState(TTRUE));
                } else {
                    AGameLoader::LoadLevel(GetLevelEntry(ms_aiLevels[m_iLevel]));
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

            APlasmaBackground *pBackground = m_pBackground;

            if (pBackground) {
                pBackground->RemoveFromParent();
                delete m_pBackground;
                m_pBackground = TNULL;
            }
        }
    }

    return TTRUE;
}

void AFrontEndPreLevelMovieState::PlayMovie(TINT a_iIndex)
{
    ARenderer::ms_pSingleton->m_bUnk50 = TFALSE;

    const TCHAR *szRegion = "_NTSC";
    TString8 strName;
    strName.Format("%s%s", ms_aLevelMovies[m_iLevel].m_apszMovies[a_iIndex], szRegion);
    AMoviePlayer::ms_pSingleton->PlayMovie(strName.m_pBuffer, 0, ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame")));
}

void AFrontEndPreLevelMovieState::OnActivate()
{
    AFrontEndState::OnActivate();

    if (m_bAskFirst == TFALSE) {
        PlayMovie(m_iMovie++);
        return;
    }

    AddChildState(new AQuestionDialogState(0x125, &m_iAnswer, 2, 0));

    T2GUIElement *pRoot = g_pT2GUI->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);

    m_pBackground = new APlasmaBackground("data/matlibs/gui_plasma.ttl", "GradientBg", "PlasmaCloud", "PlasmaCloudAdditive");
    m_pBackground->SetDimensions(fWidth, fHeight);
    pRoot->AddChildHead(m_pBackground);
    m_pBackground->Tick(0.0f);
}

void AFrontEndPreLevelMovieState::OnDeactivate()
{
    m_iMovie = 0;
    AMoviePlayer::ms_pSingleton->StopMovie();
    AFrontEndState::OnDeactivate();
}

void AFrontEndPreLevelMovieState::OnRemoval()
{
    APlasmaBackground *pBackground = m_pBackground;

    if (pBackground) {
        pBackground->RemoveFromParent();
        delete m_pBackground;
        m_pBackground = TNULL;
    }

    AFrontEndState::OnRemoval();
}

TBOOL AFrontEndPreLevelMovieState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_bAskFirst == TTRUE)
        return AFrontEndState::ProcessCommand(a_iCommand, a_pInputEvent);

    if (a_iCommand == 7)
        m_bSkip = TTRUE;

    return TTRUE;
}
