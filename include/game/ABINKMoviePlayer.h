#ifndef GAME_ABINKMOVIEPLAYER_H
#define GAME_ABINKMOVIEPLAYER_H

#include "game/AMoviePlayer.h"
#include "toshi/TVector2.h"

class TViewport;
class TTextureResourceHAL;
class ASpriteMaterial;

// The parts of RAD's BINK structure that the player reads.
struct BINK {
    TUINT32 Width;               // 0x0
    TUINT32 Height;              // 0x4
    TUINT32 Frames;              // 0x8
    TUINT8 m_aUnkC[0xF0 - 0xC];  // 0xC
    TINT NumTracks;              // 0xF0
    TUINT8 m_aUnkF4[0x25C - 0xF4]; // 0xF4
    TUINT32 *TrackIDs;           // 0x25C
};
typedef BINK *HBINK;

// OpenBarnyard's ABINKMoviePlayer (0x180 bytes): it decodes each frame into a
// 1024x512 texture and draws the 640x448 part of it over the screen with the
// sprite shader, in a viewport of its own. AApplication creates it
// (ABINKMoviePlayer::Create). The code is in src/game/ABINKMoviePlayer.cpp.
class ABINKMoviePlayer : public AMoviePlayer {
public:
    // The quad the movie is drawn with.
    struct Rect {
        TTextureResourceHAL *pTexture;     // 0x0
        ASpriteMaterial *pMaterial; // 0x4
        TVector2 Pos1;              // 0x8
        TVector2 Pos2;              // 0x10
        TVector2 UV1;               // 0x18
        TVector2 UV2;               // 0x20
    };

    static AMoviePlayer *Create();

    ABINKMoviePlayer();
    virtual ~ABINKMoviePlayer();

    virtual TBOOL PlayMovie(const TCHAR *a_szName, PLAYFLAGS a_eFlags, TFLOAT a_fVolume); // slot 1
    virtual void StopMovie();                                                         // slot 2
    virtual void PauseMovie(TBOOL a_bPause);                                          // slot 3
    virtual void Mute(TBOOL a_bMute);                                                 // slot 4
    virtual TBOOL IsMoviePlaying() { return m_bIsPlaying; }                           // slot 5
    virtual TBOOL IsMoviePaused() { return m_bIsPaused; }                             // slot 6
    virtual void Render(TFLOAT a_fDeltaTime);                                         // slot 10
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);                                      // slot 11
    virtual TBOOL OnCreate();                                                         // slot 12
    virtual void OnDestroy();                                                         // slot 13
    // Writes the movie's file name ("Data/Movies/NAME.bik") to a_pFileName.
    virtual void GetMovieFileName(void *a_pFileName);                                             // slot 16
    virtual TBOOL IsLooping() { return m_bLoop; }                                     // slot 18

    TBOOL BeginRender(TViewport *a_pViewport);
    TBOOL EndRender(TViewport *a_pViewport);
    TBOOL DrawMovie(TViewport *a_pViewport);
    TBOOL CreateSurfaces();
    void DestroySurfaces();
    // Starts the movie again at frame a_uiFrame.
    void GoToFrame(TUINT32 a_uiFrame);
    void SoundOff();
    void SoundOn();
    void CloseMovie();
    TBOOL DecodeFrame();
    void SetVolume(TFLOAT a_fVolume);

    TBOOL m_bIsPlaying;            // 0x24
    TBOOL m_bIsPaused;             // 0x28
    TBOOL m_bLoop;                 // 0x2C
    TCHAR m_szMovieName[0x100];    // 0x30
    HBINK m_hBink;                 // 0x130
    TUINT32 m_iFrame;              // 0x134
    PLAYFLAGS m_eFlags;            // 0x138
    TFLOAT m_fVolume;              // 0x13C
    TTextureResourceHAL *m_pTexture;      // 0x140
    ASpriteMaterial *m_pMaterial;  // 0x144
    Rect m_oRect;                  // 0x148
    TINT m_iVolume;                // 0x170
    TViewport *m_pViewport;        // 0x174
    // The allocation functions given to Bink's AX sound system.
    void *m_apSoundFuncs[2];       // 0x178
};

#endif
