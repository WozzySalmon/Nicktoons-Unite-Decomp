// Unit 0x7F0077A0-0x7F007F68 (was game/AFrontEndMovieState.cpp): AFrontEndMovieState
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
#include "game/T2GUIElement.h"
#include "game/AMoviePlayer.h"
#include "game/ASoundManager.h"
#include "game/AGameStateController.h"

// The classes AFrontEndMovieState uses, with only what it uses.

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

// The pictures and movies, in the order they are shown. One array: six
// separate pointers would be in .sdata.
static const TCHAR *s_apszNames[6] __asm__("s_apszNames") = {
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
    void *pInputMap = AInputMapManagerView::ms_pSingleton->GetInputMap(TPString8::Create(TStringPools::GetTPString8Pool(), "SplashStateMap"));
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
        ARenderer::ms_pSingleton->m_bUnk50 = TFALSE;
        AMoviePlayer::ms_pSingleton->PlayMovie(s_apszNames[1], 0, ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame")));
        break;
    case 1:
        if (!m_bSkip && AMoviePlayer::ms_pSingleton->IsMoviePlaying())
            break;

        if (AMoviePlayer::ms_pSingleton->IsMoviePlaying())
            AMoviePlayer::ms_pSingleton->StopMovie();

        m_iStep = 2;
        m_bSkip = TFALSE;
        AMoviePlayer::ms_pSingleton->PlayMovie(s_apszNames[2], 0, ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame")));
        break;
    case 2:
        if (!m_bSkip && AMoviePlayer::ms_pSingleton->IsMoviePlaying())
            break;

        if (AMoviePlayer::ms_pSingleton->IsMoviePlaying())
            AMoviePlayer::ms_pSingleton->StopMovie();

        m_iStep = 3;
        m_bSkip = TFALSE;
        m_fTimer = 5.0f;
        m_pPicture->DestroyPictures();
        m_pPicture->SetTexture(s_apszNames[3]);
        m_pPicture->m_uiFlags |= 1;
        ARenderer::ms_pSingleton->m_bUnk50 = TTRUE;
        break;
    case 3:
        m_fTimer -= a_fDeltaTime;
        if (!m_bSkip && m_fTimer > 0.0f)
            break;

        m_bSkip = TFALSE;
        m_fTimer = 5.0f;
        m_pPicture->DestroyPictures();
        m_iStep = 4;
        m_pPicture->SetTexture(s_apszNames[4]);
        break;
    case 4:
        m_fTimer -= a_fDeltaTime;
        if (!m_bSkip && m_fTimer > 0.0f)
            break;

        m_bSkip = TFALSE;
        m_fTimer = 5.0f;
        m_pPicture->DestroyPictures();
        m_iStep = 5;
        m_pPicture->SetTexture(s_apszNames[5]);
        break;
    case 5:
        m_fTimer -= a_fDeltaTime;
        if (!m_bSkip && m_fTimer > 0.0f)
            break;

        m_bSkip = TFALSE;
        AGameStateController::ms_pSingleton->Shutdown();
        AGameStateController::ms_pSingleton->PushState(new AFrontEndSplashState());
        return TTRUE;
    }

    return TTRUE;
}

void AFrontEndMovieState::OnActivate()
{
    AFrontEndState::OnActivate();

    T2GUIElement *pRoot = g_pT2GUI->m_pRootElement;
    m_pPicture = new AGUIBackdrop();
    pRoot->AddChildHead(m_pPicture);
    m_pPicture->SetTexture(s_apszNames[0]);

    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_pPicture->SetDimensions(fWidth, fHeight);
}

void AFrontEndMovieState::OnDeactivate()
{
    AFrontEndState::OnDeactivate();

    ARenderer::ms_pSingleton->m_bUnk50 = TTRUE;
    AMoviePlayer::ms_pSingleton->StopMovie();

    AGUIBackdrop *pPicture = m_pPicture;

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
