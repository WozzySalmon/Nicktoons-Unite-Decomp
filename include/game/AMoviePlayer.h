#ifndef GAME_AMOVIEPLAYER_H
#define GAME_AMOVIEPLAYER_H

#include "toshi/Defines.h"

// The movie player (game/Unk7F051598.cpp, which has "Data/Movies/%s.bik"):
// its slots are OpenBarnyard's AMoviePlayer's, but it isn't a TTask. Its
// vtable pointer comes after its first 0x20 bytes (a TGenericEmitter at
// 0x4). AFrontEndSplashState.cpp, AFrontEndMovieState.cpp and
// AFrontEndPreLevelMovieState.cpp still declare their own copies.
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

#endif
