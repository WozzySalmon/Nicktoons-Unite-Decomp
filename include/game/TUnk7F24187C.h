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

// Opens the save file to find out whether it exists, and reads the free
// space on the card (0x78 bytes); then starts the job for SaveLoadSKU's
// mode.
class TUnk7F24214C : public GCSaveLoadState {
public:
    TUnk7F24214C();
    virtual ~TUnk7F24214C();
    virtual GCSaveLoadState *Unk27(TFLOAT a_fDeltaTime);
};

// Asks whether to delete the save file (when it can't be read) and deletes
// it (0x7C bytes). It clears the three save slots first.
class TUnk7F24272C : public GCSaveLoadState {
public:
    TUnk7F24272C();
    virtual ~TUnk7F24272C();
    virtual GCSaveLoadState *Unk27(TFLOAT a_fDeltaTime);
    // Runs the delete to its end.
    virtual void Unk28();

    // Starts step a_iStep: 1 asks, 2 deletes, 3 says it failed.
    void SetStep(TINT a_iStep);

    TINT m_iStep; // 0x78: 4 when the reset button was pressed
};

// Asks whether to format the card (when it is broken or from another
// region) and formats it (0x80 bytes). TUnk7F24187C passes 1 as a_iUnk in
// modes 2 to 4.
class TUnk7F242B9C : public GCSaveLoadState {
public:
    TUnk7F242B9C(TINT a_iUnk);
    virtual ~TUnk7F242B9C();
    virtual GCSaveLoadState *Unk27(TFLOAT a_fDeltaTime);
    // Runs the format to its end.
    virtual void Unk28();

    // Starts step a_iStep: 1 asks, 2 asks again, 3 formats, 4 says it
    // failed.
    void SetStep(TINT a_iStep);

    TINT m_iStep;  // 0x78: 5 when the reset button was pressed
    TINT m_iUnk7C; // 0x7C: 1: the result of a "no" is -3, else -7
};

// The end of an operation (0x80 bytes): with a_bSucceeded it shows a
// message for 1.5 seconds, otherwise it asks whether to retry (and, in
// mode 2, whether to go on without saving).
class TUnk7F24359C : public GCSaveLoadState {
public:
    TUnk7F24359C(TBOOL a_bSucceeded);
    // Dead-stripped; see game/Unk7F24359C.cpp.
    TSTRIPPED TUnk7F24359C();
    virtual ~TUnk7F24359C();
    virtual GCSaveLoadState *Unk27(TFLOAT a_fDeltaTime);

    TBOOL m_bSucceeded; // 0x78
    TFLOAT m_fTime;     // 0x7C: the time the message has shown
};

// A memory-card file's handle (Nintendo's CARDFileInfo, 0x14 bytes).
struct TUnk7F24187CFile {
    TINT m_iChannel;   // 0x0
    TINT m_iFileNo;    // 0x4
    TINT m_iOffset;    // 0x8
    TINT m_iLength;    // 0xC
    TUINT16 m_uiBlock; // 0x10
};

// Loads the save file (0x94 bytes): checks that it belongs to this game,
// reads it into the save data and checks it.
class TUnk7F243160 : public GCSaveLoadState {
public:
    TUnk7F243160();
    virtual ~TUnk7F243160();
    virtual GCSaveLoadState *Unk27(TFLOAT a_fDeltaTime);
    // Runs the read to its end.
    virtual void Unk28();

    TINT m_iStep;             // 0x78: 3 when the reset button was pressed
    TUnk7F24187CFile m_oFile; // 0x7C
    TBOOL m_bWrongGame;       // 0x90: the file is another game's
};

// A question job whose constructor no code calls (it was dead-stripped, so
// the class keeps the address of its destructor). While the card stays
// unmounted it waits for an answer: 1 goes on to TUnk7F243BF8(1), 2 ends
// with -7; once the card is back it starts again (TUnk7F24187C).
class TUnk7F243AB0 : public GCSaveLoadState {
public:
    TSTRIPPED TUnk7F243AB0();
    virtual ~TUnk7F243AB0();
    virtual GCSaveLoadState *Unk27(TFLOAT a_fDeltaTime);
};

// 0x108 bytes.
class TUnk7F243BF8 : public GCSaveLoadState {
public:
    TUnk7F243BF8(TINT a_iUnk) __asm__("fn_7F243BF8");

    TINT m_iUnk78[0x22]; // 0x78
    TINT m_iUnk100;      // 0x100
    TFLOAT m_fUnk104;    // 0x104
};

// 0x80 bytes.
class TUnk7F2441E0 : public GCSaveLoadState {
public:
    TUnk7F2441E0(TINT a_iUnk1, TINT a_iUnk2) __asm__("fn_7F2441E0");

    TINT m_iUnk78;   // 0x78
    TFLOAT m_fUnk7C; // 0x7C
};

// A message job (0x84 bytes): shows the locale text a_iText with a menu of
// two or three answers. The first ends the operation (result 1, or -7 with
// a_iUnk2 or a_iUnk3); the second retries (with a_iUnk3: ends with 0); the
// third quits the game with a_bCanQuit (to the console's menu), or with
// a_iUnk3 unmounts the card and retries.
class TUnk7F243808 : public GCSaveLoadState {
public:
    TUnk7F243808(TINT a_iText, TBOOL a_bCanQuit, TINT a_iUnk2, TINT a_iUnk3);
    virtual ~TUnk7F243808();
    virtual GCSaveLoadState *Unk27(TFLOAT a_fDeltaTime);

    TINT m_iUnk78;     // 0x78: a_iUnk2
    TBOOL m_bCanQuit;  // 0x7C
    TINT m_iUnk80;     // 0x80: a_iUnk3
};

#endif
