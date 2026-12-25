// Unit 0x7F246108-0x7F2465C0: the disc error screen (ADiscErrorScreen,
// include/game/ADiscErrorScreen.h). The Ice and OPCODE collision libraries
// follow it (game/Unk7F2465C0.cpp).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "game/ADiscErrorScreen.h"
#include "game/TLoadingCallback.h"
#include "game/AMoviePlayer.h"
#include "game/ABINKMoviePlayer.h"
#include "game/AVibratorManager.h"
#include "game/TResetMonitor.h"

// Nintendo's DVD library (main.dol): the drive's status, and whether the
// drive is ready again.
extern "C" TINT fn_800228E8();
extern "C" TINT fn_80022D48();

// The C screen functions in main.dol (game/TGFX): set up, start a frame,
// print a text at a position, end the frame, and finish.
extern "C" void fn_80041F58();
extern "C" void fn_80041A44();
extern "C" void fn_80041DFC();
extern "C" void fn_80041AAC(TINT a_iX, TINT a_iY, const TCHAR *a_szText);
extern "C" void fn_80041F0C();
extern "C" void fn_800420C8();

// The video mode (a GXRenderModeObj, 0x3C bytes, so not in small data): the
// frame buffer's height at 0x6.
struct ARenderModeView {
    TUINT16 m_uiUnk00;
    TUINT16 m_uiUnk02;
    TUINT16 m_uiUnk04;
    TUINT16 m_uiHeight;  // 0x6
    TUINT8 m_aUnk08[0x34];
};
extern "C" ARenderModeView g_oRenderMode;

// FMOD: FSOUND_Update, FSOUND_IsPlaying, FSOUND_GetPaused and
// FSOUND_SetPaused.
extern "C" void fn_7F2D77C0();
extern "C" TBOOL fn_7F2DA198(TINT a_iChannel);
extern "C" signed char fn_7F2D9B9C(TINT a_iChannel);
extern "C" signed char fn_7F2D9A88(TINT a_iChannel, signed char a_bPause);

// The messages for each row: cover open, no disc, wrong disc, retry and
// fatal error (main.dol's .data, the texts in its .rodata).
extern "C" const TCHAR *g_apszDiscErrors[][5];

// Whether each of the 64 sound channels was paused (or not playing) when
// the screen came up.
static signed char s_abChannelPaused[64];

void ADiscErrorScreen::CheckCallback()
{
    if (IsSingletonCreated())
        ms_pSingleton->Check();
}

ADiscErrorScreen::ADiscErrorScreen()
{
    new TLoadingCallback(CheckCallback);
}

ADiscErrorScreen::~ADiscErrorScreen()
{
    if (TLoadingCallback::ms_pInstance)
        delete TLoadingCallback::ms_pInstance;
}

void ADiscErrorScreen::Check()
{
    if (IsError())
        Show();
}

TBOOL ADiscErrorScreen::IsError()
{
    switch (fn_800228E8()) {
        case -1:
        case 4:
        case 5:
        case 6:
        case 11:
            return TTRUE;
        default:
            return TFALSE;
    }
}

void ADiscErrorScreen::Show()
{
    const TCHAR *szMessage = "Unknown Disc Error.";
    ResetLanguage();
    PauseEverything();

    do {
        TINT iStatus = fn_800228E8();
        const TCHAR *szStatus = GetMessage(iStatus);
        if (szStatus)
            szMessage = szStatus;
        if (iStatus != -1)
            TResetMonitor::ms_pSingleton->CheckReset(1);
        fn_7F2D77C0();
        fn_80041DFC();
        fn_80041AAC(45, (g_oRenderMode.m_uiHeight >> 1) - 36, szMessage);
        fn_80041F0C();
    } while (fn_80022D48() == 0);

    ResumeEverything();
}

void ADiscErrorScreen::ResetLanguage()
{
    m_iMessageRow = 0;
}

const TCHAR *ADiscErrorScreen::GetMessage(TINT a_iStatus)
{
    switch (a_iStatus) {
        case 5:
            return g_apszDiscErrors[m_iMessageRow][0];
        case 4:
            return g_apszDiscErrors[m_iMessageRow][1];
        case 6:
            return g_apszDiscErrors[m_iMessageRow][2];
        case 11:
            return g_apszDiscErrors[m_iMessageRow][3];
        case -1:
            return g_apszDiscErrors[m_iMessageRow][4];
        default:
            return TNULL;
    }
}

void ADiscErrorScreen::PauseEverything()
{
    fn_80041F58();
    fn_80041A44();

    for (TINT i = 0; i < 64; i++) {
        s_abChannelPaused[i] = 1;
        if (fn_7F2DA198(i)) {
            s_abChannelPaused[i] = fn_7F2D9B9C(i);
            if (!s_abChannelPaused[i])
                fn_7F2D9A88(i, 1);
        }
    }
    fn_7F2D77C0();

    if (AMoviePlayer::IsSingletonCreated()) {
        ((ABINKMoviePlayer *)AMoviePlayer::ms_pSingleton)->SoundOff();
        m_bMoviePlaying = AMoviePlayer::ms_pSingleton->IsMoviePlaying();
        m_uiMovieFrame = ((ABINKMoviePlayer *)AMoviePlayer::ms_pSingleton)->m_iFrame;
    } else {
        m_bMoviePlaying = TFALSE;
    }

    if (AVibratorManager::ms_pSingleton) {
        m_iRumblePaused = (AVibratorManager::ms_pSingleton->m_iFlags >> 1) & 1;
        AVibratorManager::ms_pSingleton->SetPaused(1);
    }
}

void ADiscErrorScreen::ResumeEverything()
{
    fn_800420C8();

    for (TINT i = 0; i < 64; i++) {
        if (!s_abChannelPaused[i])
            fn_7F2D9A88(i, 0);
    }
    fn_7F2D77C0();

    if (AMoviePlayer::IsSingletonCreated()) {
        if (m_bMoviePlaying) {
            AMoviePlayer::ms_pSingleton->StopMovie();
            ((ABINKMoviePlayer *)AMoviePlayer::ms_pSingleton)->GoToFrame(m_uiMovieFrame);
        }
        ((ABINKMoviePlayer *)AMoviePlayer::ms_pSingleton)->SoundOn();
    }

    if (AVibratorManager::ms_pSingleton)
        AVibratorManager::ms_pSingleton->SetPaused(m_iRumblePaused);
}
