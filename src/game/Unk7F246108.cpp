// Unit 0x7F246108-0x7F2465C0: the disc error screen (TUnk80195F48,
// include/game/TUnk80195F48.h). The Ice and OPCODE collision libraries
// follow it (game/Unk7F2465C0.cpp).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "game/TUnk80195F48.h"
#include "game/Unk7F28E5DC.h"
#include "game/AMoviePlayer.h"
#include "game/ABINKMoviePlayer.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnk80196104.h"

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
struct TUnk800E8564 {
    TUINT16 m_uiUnk00;
    TUINT16 m_uiUnk02;
    TUINT16 m_uiUnk04;
    TUINT16 m_uiHeight;  // 0x6
    TUINT8 m_aUnk08[0x34];
};
extern "C" TUnk800E8564 lbl_800E8564;

// FMOD: FSOUND_Update, FSOUND_IsPlaying, FSOUND_GetPaused and
// FSOUND_SetPaused.
extern "C" void fn_7F2D77C0();
extern "C" TBOOL fn_7F2DA198(TINT a_iChannel);
extern "C" signed char fn_7F2D9B9C(TINT a_iChannel);
extern "C" signed char fn_7F2D9A88(TINT a_iChannel, signed char a_bPause);

// The messages for each row: cover open, no disc, wrong disc, retry and
// fatal error (main.dol's .data, the texts in its .rodata).
extern "C" const TCHAR *lbl_800B6F40[][5];

// Whether each of the 64 sound channels was paused (or not playing) when
// the screen came up.
static signed char s_abChannelPaused[64];

void TUnk80195F48::Unk7F246108()
{
    if (IsSingletonCreated())
        ms_pSingleton->Unk7F2461F0();
}

TUnk80195F48::TUnk80195F48()
{
    new TUnk7F28E5DC(Unk7F246108);
}

TUnk80195F48::~TUnk80195F48()
{
    if (TUnk7F28E5DC::ms_pInstance)
        delete TUnk7F28E5DC::ms_pInstance;
}

void TUnk80195F48::Unk7F2461F0()
{
    if (Unk7F24622C())
        Unk7F24627C();
}

TBOOL TUnk80195F48::Unk7F24622C()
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

void TUnk80195F48::Unk7F24627C()
{
    const TCHAR *szMessage = "Unknown Disc Error.";
    Unk7F24632C();
    Unk7F2463FC();

    do {
        TINT iStatus = fn_800228E8();
        const TCHAR *szStatus = Unk7F246338(iStatus);
        if (szStatus)
            szMessage = szStatus;
        if (iStatus != -1)
            TUnk80196104::ms_pSingleton->Unk7F2AF7D0(1);
        fn_7F2D77C0();
        fn_80041DFC();
        fn_80041AAC(45, (lbl_800E8564.m_uiHeight >> 1) - 36, szMessage);
        fn_80041F0C();
    } while (fn_80022D48() == 0);

    Unk7F2464F8();
}

void TUnk80195F48::Unk7F24632C()
{
    m_iUnk04 = 0;
}

const TCHAR *TUnk80195F48::Unk7F246338(TINT a_iStatus)
{
    switch (a_iStatus) {
        case 5:
            return lbl_800B6F40[m_iUnk04][0];
        case 4:
            return lbl_800B6F40[m_iUnk04][1];
        case 6:
            return lbl_800B6F40[m_iUnk04][2];
        case 11:
            return lbl_800B6F40[m_iUnk04][3];
        case -1:
            return lbl_800B6F40[m_iUnk04][4];
        default:
            return TNULL;
    }
}

void TUnk80195F48::Unk7F2463FC()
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

    if (TUnk7F02FA7C::ms_pSingleton) {
        m_iRumblePaused = (TUnk7F02FA7C::ms_pSingleton->m_iFlags >> 1) & 1;
        TUnk7F02FA7C::ms_pSingleton->Unk7F02FC78(1);
    }
}

void TUnk80195F48::Unk7F2464F8()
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

    if (TUnk7F02FA7C::ms_pSingleton)
        TUnk7F02FA7C::ms_pSingleton->Unk7F02FC78(m_iRumblePaused);
}
