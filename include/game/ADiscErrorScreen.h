#ifndef GAME_ADISCERRORSCREEN_H
#define GAME_ADISCERRORSCREEN_H

#include "toshi/TSingleton.h"

// The disc error screen (0x18 bytes, code in game/ADiscErrorScreen.cpp).
// AApplication makes it; its constructor registers CheckCallback as the
// callback of a TLoadingCallback. When the drive reports an error it pauses the
// sound channels, the movie and the rumble, shows the message for the drive's
// status until the drive is ready again, and resumes them.
class ADiscErrorScreen : public TSingleton<ADiscErrorScreen> {
public:
    ADiscErrorScreen();
    ~ADiscErrorScreen();

    // The callback: checks the disc if the screen exists.
    static void CheckCallback();

    // Shows the screen if the drive reports an error.
    void Check();
    // Whether the drive's status is an error (fatal, no disc, cover open,
    // wrong disc or retry).
    TBOOL IsError();
    // Shows the message until the drive is ready again.
    void Show();
    void ResetLanguage();
    // The message for a drive status (TNULL for the others).
    const TCHAR *GetMessage(TINT a_iStatus);
    // Pauses the sound channels, the movie and the rumble.
    void PauseEverything();
    // Resumes them.
    void ResumeEverything();

    TINT m_iMessageRow;          // 0x04: the message table's row
    TINT m_iUnk08;          // 0x08
    TINT m_iRumblePaused;   // 0x0C: whether the rumble was paused before
    TBOOL m_bMoviePlaying;  // 0x10: whether a movie was playing
    TUINT32 m_uiMovieFrame; // 0x14: the movie's frame then
};

#endif
