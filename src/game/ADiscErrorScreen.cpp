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
#include "game/initvm.h"
#include "toshi/TGFX_GC.h"
#include "dolphin/dvd.h"

// FMOD: FSOUND_Update, FSOUND_IsPlaying, FSOUND_GetPaused and
// FSOUND_SetPaused.
extern "C" void fn_7F2D77C0();
extern "C" TBOOL fn_7F2DA198(TINT a_iChannel);
extern "C" signed char fn_7F2D9B9C(TINT a_iChannel);
extern "C" signed char fn_7F2D9A88(TINT a_iChannel, signed char a_bPause);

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
    switch (DVDGetDriveStatus()) {
        case DVD_STATE_FATAL_ERROR:
        case DVD_STATE_NO_DISK:
        case DVD_STATE_COVER_OPEN:
        case DVD_STATE_WRONG_DISK:
        case DVD_STATE_RETRY:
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

    const GXRenderModeObj &rcMode = g_oVideoState.m_oMode;
    do {
        TINT iStatus = DVDGetDriveStatus();
        const TCHAR *szStatus = GetMessage(iStatus);
        if (szStatus)
            szMessage = szStatus;
        if (iStatus != DVD_STATE_FATAL_ERROR)
            TResetMonitor::ms_pSingleton->CheckReset(1);
        fn_7F2D77C0();
        TGFXBeforeRender();
        DrawDiscErrorText(45, (rcMode.efbHeight >> 1) - 36, szMessage);
        TGFXDoneRender();
    } while (DVDCheckDisk() == 0);

    ResumeEverything();
}

void ADiscErrorScreen::ResetLanguage()
{
    m_iMessageRow = 0;
}

const TCHAR *ADiscErrorScreen::GetMessage(TINT a_iStatus)
{
    switch (a_iStatus) {
        case DVD_STATE_COVER_OPEN:
            return g_aszDiscMessages[m_iMessageRow][0];
        case DVD_STATE_NO_DISK:
            return g_aszDiscMessages[m_iMessageRow][1];
        case DVD_STATE_WRONG_DISK:
            return g_aszDiscMessages[m_iMessageRow][2];
        case DVD_STATE_RETRY:
            return g_aszDiscMessages[m_iMessageRow][3];
        case DVD_STATE_FATAL_ERROR:
            return g_aszDiscMessages[m_iMessageRow][4];
        default:
            return TNULL;
    }
}

void ADiscErrorScreen::PauseEverything()
{
    TGFXBeginText();
    InitDiscErrorText();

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
    TGFXEndText();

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
