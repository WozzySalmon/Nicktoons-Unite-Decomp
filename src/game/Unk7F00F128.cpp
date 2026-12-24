// Unit 0x7F00F128-0x7F00F598: TUnk7F00F128, the main menu's movies screen
// (include/game/TUnk7F00B270.h).
#include <new>
// Nothing here uses these, but the .rodata after "bad_alloc" has
// TRenderName.h's "" and "[ERROR]" text, then a 4-byte L"" (GCC's wchar_t,
// from TUnk7F20EFA4.h's inline constructors), then TTextureFactory.h's two
// HAL class names, in that order.
#include "toshi/TRenderName.h"
#include "game/TUnk7F20EFA4.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/TUnk7F00B270.h"
#include "game/AApplication.h"
#include "game/AFrontEndMainMenuState.h"
#include "game/AGoddardSlotSelect.h"
#include "game/AMoviePlayer.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F2AF1E8.h"
#include "toshi/T2Locale.h"

// The movies, by entry number (entry 0, "xsave", isn't on this screen).
static const TCHAR *s_apszMovies[5] = { "xsave", "tak", "byard", "sb_lcp", "nickp1" };

TUnk7F00F128::TUnk7F00F128(AFrontEndMainMenuState *a_pState)
    : TUnk7F00B270(a_pState, 4)
{
    m_iUnk08 = 3;
}

void MovieChosenCallback(void *a_pData);

void TUnk7F00F128::Open()
{
    // pScale is declared first and set just before the call: initialised
    // at its declaration, GCC schedules its address one place earlier.
    TFLOAT af[6];
    TFLOAT *pScale;

    for (TINT i = 1; i <= 4; i++) {
        m_aEntries[i].m_pScreen = this;
        m_aEntries[i].m_iIndex = i;
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(0x110 + i), MovieChosenCallback, &m_aEntries[i], 0, -1.0f, -1.0f)
            ->SetEnabled(TTRUE);
    }

    m_pMenu->LayOut(-1, 0.0f, 0.0f, -1.0f, 50.0f);

    TFLOAT fScale = 0.82f;
    TFLOAT *pTransform = (TFLOAT *)&m_pMenu->m_pUnkC->m_oTransform;
    Unk7F2AF1E8((TVector4 *)af);
    af[0] = fScale;
    af[1] = 0.0f;
    af[2] = 0.0f;
    af[3] = fScale;
    af[4] = 0.0f;
    af[5] = 0.0f;
    pScale = af;
    Unk7F2AF228(pTransform, pScale);

    TUnk7F00B270::Open();
}

TUnk7F00F128::~TUnk7F00F128()
{
}

void TUnk7F00F128::Close()
{
}

void TUnk7F00F128::Update(TFLOAT a_fDeltaTime)
{
    if (m_pMenu->Update(a_fDeltaTime) == 2)
        m_iUnk08 = 0;

    switch (m_iUnk08) {
    case 0:
        if (AMoviePlayer::ms_pSingleton->IsMoviePlaying())
            AMoviePlayer::ms_pSingleton->StopMovie();
        SwitchTo(new TUnk7F00ACE8(m_pState));
        break;
    case 1: {
        SetMenuMusic(0);
        ARenderer::ms_pSingleton->m_bUnk50 = TFALSE;
        const TCHAR *szRegion = "_NTSC";
        TString8 strName;
        strName.Format("%s%s", s_apszMovies[m_iMovie], szRegion);
        AMoviePlayer::ms_pSingleton->PlayMovie(strName.m_pBuffer, 0, ASoundManager::ms_pSingleton->GetCategoryVolume(TPString8::Create(TUnk80196050::GetTPString8Pool(), "InGame")));
        m_iUnk08 = 2;
        break;
    }
    case 2:
        if (!AMoviePlayer::ms_pSingleton->IsMoviePlaying()) {
            ARenderer::ms_pSingleton->m_bUnk50 = TTRUE;
            m_iUnk08 = 3;
            SetMenuMusic(1);
        }
        break;
    }
}

void TUnk7F00F128::OnDeactivate()
{
}

void TUnk7F00F128::OnActivate()
{
}

TBOOL TUnk7F00F128::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    switch (m_iUnk08) {
    case 3:
        return m_pMenu->ProcessCommand(a_iCommand, a_pEvent);
    case 2:
        if (a_pEvent->m_eEventType != TInputInterface::EVENT_TYPE_GONE_DOWN)
            return TFALSE;
        switch (a_iCommand) {
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            return TFALSE;
        }
        AMoviePlayer::ms_pSingleton->StopMovie();
        return TTRUE;
    }

    return TFALSE;
}

// The entries' callback: a_pData is one of the screen's m_aEntries.
void MovieChosenCallback(void *a_pData)
{
    TUnk7F00B270::Entry *pEntry = static_cast<TUnk7F00B270::Entry *>(a_pData);
    pEntry->m_pScreen->m_iUnk08 = 1;
    static_cast<TUnk7F00F128 *>(pEntry->m_pScreen)->m_iMovie = pEntry->m_iIndex;
}
