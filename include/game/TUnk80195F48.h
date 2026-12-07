#ifndef GAME_TUNK80195F48_H
#define GAME_TUNK80195F48_H

#include "toshi/TSingleton.h"

// The disc error screen (0x18 bytes, code in game/Unk7F246108.cpp).
// AApplication makes it; its constructor registers Unk7F246108 as the
// callback of a TUnk7F28E5DC. When the drive reports an error it pauses the
// sound channels, the movie and the rumble, shows the message for the drive's
// status until the drive is ready again, and resumes them.
class TUnk80195F48 : public TSingleton<TUnk80195F48> {
public:
    TUnk80195F48();
    ~TUnk80195F48();

    // The callback: checks the disc if the screen exists.
    static void Unk7F246108();

    // Shows the screen if the drive reports an error.
    void Unk7F2461F0();
    // Whether the drive's status is an error (fatal, no disc, cover open,
    // wrong disc or retry).
    TBOOL Unk7F24622C();
    // Shows the message until the drive is ready again.
    void Unk7F24627C();
    void Unk7F24632C();
    // The message for a drive status (TNULL for the others).
    const TCHAR *Unk7F246338(TINT a_iStatus);
    // Pauses the sound channels, the movie and the rumble.
    void Unk7F2463FC();
    // Resumes them.
    void Unk7F2464F8();

    TINT m_iUnk04;          // 0x04: the message table's row
    TINT m_iUnk08;          // 0x08
    TINT m_iRumblePaused;   // 0x0C: whether the rumble was paused before
    TBOOL m_bMoviePlaying;  // 0x10: whether a movie was playing
    TUINT32 m_uiMovieFrame; // 0x14: the movie's frame then
};

#endif
