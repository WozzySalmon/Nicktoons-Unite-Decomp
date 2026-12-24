#ifndef GAME_AMOVIEPLAYER_H
#define GAME_AMOVIEPLAYER_H

#include "toshi/TSingleton.h"
#include "toshi/TEvent.h"

// OpenBarnyard's AMoviePlayer, the base of the Bink movie player
// (include/game/ABINKMoviePlayer.h). Here it isn't a
// TTask: the task-like functions (OnUpdate, OnCreate, OnDestroy and two
// empty ones) are its own virtual functions after Render, and PlayMovie takes a
// volume. The vtable pointer is after the data (0x20). The code is in
// src/game/AMoviePlayer.cpp. AFrontEndSplashState.cpp, AFrontEndMovieState.cpp
// and AFrontEndPreLevelMovieState.cpp still declare their own copies.
class AMoviePlayer : public TSingleton<AMoviePlayer> {
public:
    typedef TUINT32 PLAYFLAGS;

    AMoviePlayer();
    virtual ~AMoviePlayer();

    virtual TBOOL PlayMovie(const TCHAR *a_szName, PLAYFLAGS a_eFlags, TFLOAT a_fVolume) = 0; // slot 1
    virtual void StopMovie() = 0;                                                             // slot 2
    virtual void PauseMovie(TBOOL a_bPause) = 0;                                              // slot 3
    virtual void Mute(TBOOL a_bMute) { m_bIsMuted = a_bMute; }                                // slot 4
    virtual TBOOL IsMoviePlaying() = 0;                                                       // slot 5
    virtual TBOOL IsMoviePaused() = 0;                                                        // slot 6
    virtual TBOOL IsFullScreen() { return m_bIsFullscreen; }                                  // slot 7
    virtual void SetHideMovie(TBOOL a_bHide) { m_bIsHidden = a_bHide; }                       // slot 8
    virtual void SetFullScreen(TBOOL a_bFullscreen) { m_bIsFullscreen = a_bFullscreen; }      // slot 9
    virtual void Render(TFLOAT a_fDeltaTime) = 0;                                             // slot 10
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);                                              // slot 11
    virtual TBOOL OnCreate();                                                                 // slot 12
    virtual void OnDestroy();                                                                 // slot 13
    virtual void OnActivate();                                                                     // slot 14: empty
    virtual void OnDeactivate();                                                                     // slot 15: empty
    virtual void GetMovieFileName(void *a_pUnk) {}                                                        // slot 16
    virtual void Unk2(void *a_pUnk) {}                                                        // slot 17

    // Sends a_bEvent to the emitter's listeners.
    void ThrowEvent(TBOOL a_bEvent);

    TEmitter<AMoviePlayer, TBOOL> m_SomeEmitter; // 0x4
    TBOOL m_bCreated;                            // 0x10
    TBOOL m_bIsFullscreen;                       // 0x14
    TBOOL m_bIsMuted;                            // 0x18
    TBOOL m_bIsHidden;                           // 0x1C
};

#endif
