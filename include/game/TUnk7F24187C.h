#ifndef GAME_TUNK7F24187C_H
#define GAME_TUNK7F24187C_H

#include "game/GCSaveLoadState.h"

// The ten memory-card jobs (GCSaveLoadStates), each in its own file before
// game/GCSaveLoadState.cpp (0x7F24187C-0x7F2443F8). The names are the
// addresses of their constructors. A job's Unk27 runs one step and returns
// the job to run next: itself, a new job (after deleting itself) or TNULL.

// The first job of every operation (0x7C bytes): it checks the card in slot
// A and mounts it, then starts the job for SaveLoadSKU's mode.
class TUnk7F24187C : public GCSaveLoadState {
public:
    TUnk7F24187C();
    virtual ~TUnk7F24187C();
    virtual GCSaveLoadState *Unk27(TFLOAT a_fDeltaTime);
    // Runs the steps until the card is mounted or checked.
    virtual void Unk28();

    TINT m_iStep; // 0x78: 4 when the reset button was pressed
};

// 0x78 bytes.
class TUnk7F24214C : public GCSaveLoadState {
public:
    TUnk7F24214C() __asm__("fn_7F24214C");
};

// 0x80 bytes.
class TUnk7F242B9C : public GCSaveLoadState {
public:
    TUnk7F242B9C(TINT a_iUnk) __asm__("fn_7F242B9C");

    TINT m_iStep;  // 0x78
    TINT m_iUnk7C; // 0x7C
};

// 0x80 bytes.
class TUnk7F24359C : public GCSaveLoadState {
public:
    TUnk7F24359C(TINT a_iUnk) __asm__("fn_7F24359C");

    TINT m_iUnk78;   // 0x78
    TFLOAT m_fUnk7C; // 0x7C
};

// A message job (0x84 bytes): shows the locale text a_iText.
class TUnk7F243808 : public GCSaveLoadState {
public:
    TUnk7F243808(TINT a_iText, TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F243808");

    TINT m_iUnk78; // 0x78
    TINT m_iUnk7C; // 0x7C
    TINT m_iUnk80; // 0x80
};

#endif
