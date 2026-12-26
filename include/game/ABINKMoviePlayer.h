#ifndef GAME_ABINKMOVIEPLAYER_H
#define GAME_ABINKMOVIEPLAYER_H

#include "game/AMoviePlayer.h"
#include "toshi/TVector2.h"

class TViewport;
class TTextureResourceHAL;
class ASpriteMaterial;

// RAD's Bink movie, with the names of Bink 1.5k's bink.h (in OpenJPOG), up to
// the last member that is known. This game's library has the same layout.
struct BINK {
    struct Rect {
        TINT32 Left, Top, Width, Height;
    };

    TUINT32 Width;            // 0x0
    TUINT32 Height;           // 0x4
    TUINT32 Frames;           // 0x8
    TUINT32 FrameNum;         // 0xC: the one to show, from 1
    TUINT32 LastFrameNum;     // 0x10
    TUINT32 FrameRate;        // 0x14: divided by the next one
    TUINT32 FrameRateDiv;     // 0x18
    TUINT32 ReadError;        // 0x1C
    TUINT32 OpenFlags;        // 0x20
    TUINT32 BinkType;         // 0x24
    TUINT32 Size;             // 0x28: of the file
    TUINT32 FrameSize;        // 0x2C
    TUINT32 SndSize;          // 0x30
    Rect FrameRects[8];       // 0x34: what changed in the frame
    TINT32 NumRects;          // 0xB4
    TUINT32 PlaneNum;         // 0xB8: which of the two planes is shown
    void *YPlane[2];          // 0xBC
    void *APlane[2];          // 0xC4
    TUINT32 YWidth;           // 0xCC
    TUINT32 YHeight;          // 0xD0
    TUINT32 UVWidth;          // 0xD4
    TUINT32 UVHeight;         // 0xD8
    void *MaskPlane;          // 0xDC
    TUINT32 MaskPitch;        // 0xE0
    TUINT32 MaskLength;       // 0xE4
    TUINT32 LargestFrameSize; // 0xE8
    TUINT32 InternalFrames;   // 0xEC
    TINT32 NumTracks;         // 0xF0
    TUINT32 Highest1SecRate;  // 0xF4
    TUINT32 Highest1SecFrame; // 0xF8
    TINT32 Paused;            // 0xFC
    TUINT32 BackgroundThread; // 0x100
    void *compframe;          // 0x104
    void *preloadptr;         // 0x108
    TUINT32 *frameoffsets;    // 0x10C
    TUINT8 bio[0x13C];        // 0x110: what reads the file (a BINKIO)
    TUINT8 *ioptr;            // 0x24C
    TUINT32 iosize;           // 0x250
    TUINT32 decompwidth;      // 0x254
    TUINT32 decompheight;     // 0x258
    TINT32 *trackindexes;     // 0x25C: which track each of the playing ones is
    TUINT32 *tracksizes;      // 0x260
    TUINT32 *tracktypes;      // 0x264
    TINT32 *trackIDs;         // 0x268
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
