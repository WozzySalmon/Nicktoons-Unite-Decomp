#ifndef GAME_GCCHECKCARDSTATE_H
#define GAME_GCCHECKCARDSTATE_H

#include "game/GCSaveLoadState.h"

// The ten memory-card jobs (GCSaveLoadStates), each in its own file before
// game/GCSaveLoadState.cpp (0x7F24187C-0x7F2443F8). The names are the
// addresses of their constructors. A job's Unk27 runs one step and returns
// the job to run next: itself, a new job (after deleting itself) or TNULL.

// The first job of every operation (0x7C bytes): it checks the card in slot
// A and mounts it, then starts the job for SaveLoadSKU's mode.
class GCCheckCardState : public GCSaveLoadState {
public:
    GCCheckCardState();
    virtual ~GCCheckCardState();
    virtual GCSaveLoadState *RunStep(TFLOAT a_fDeltaTime);
    // Runs the steps until the card is mounted or checked.
    virtual void Cancel();

    TINT m_iStep; // 0x78: 4 when the reset button was pressed
};

// Opens the save file to find out whether it exists, and reads the free
// space on the card (0x78 bytes); then starts the job for SaveLoadSKU's
// mode.
class GCFindFileState : public GCSaveLoadState {
public:
    GCFindFileState();
    virtual ~GCFindFileState();
    virtual GCSaveLoadState *RunStep(TFLOAT a_fDeltaTime);
};

// Asks whether to delete the save file (when it can't be read) and deletes
// it (0x7C bytes). It clears the three save slots first.
class GCDeleteFileState : public GCSaveLoadState {
public:
    GCDeleteFileState();
    virtual ~GCDeleteFileState();
    virtual GCSaveLoadState *RunStep(TFLOAT a_fDeltaTime);
    // Runs the delete to its end.
    virtual void Cancel();

    // Starts step a_iStep: 1 asks, 2 deletes, 3 says it failed.
    void SetStep(TINT a_iStep);

    TINT m_iStep; // 0x78: 4 when the reset button was pressed
};

// Asks whether to format the card (when it is broken or from another
// region) and formats it (0x80 bytes). GCCheckCardState passes 1 as a_iUnk in
// modes 2 to 4.
class GCFormatCardState : public GCSaveLoadState {
public:
    GCFormatCardState(TINT a_iUnk);
    virtual ~GCFormatCardState();
    virtual GCSaveLoadState *RunStep(TFLOAT a_fDeltaTime);
    // Runs the format to its end.
    virtual void Cancel();

    // Starts step a_iStep: 1 asks, 2 asks again, 3 formats, 4 says it
    // failed.
    void SetStep(TINT a_iStep);

    TINT m_iStep;  // 0x78: 5 when the reset button was pressed
    TINT m_iUnk7C; // 0x7C: 1: the result of a "no" is -3, else -7
};

// The end of an operation (0x80 bytes): with a_bSucceeded it shows a
// message for 1.5 seconds, otherwise it asks whether to retry (and, in
// mode 2, whether to go on without saving).
class GCFinishedState : public GCSaveLoadState {
public:
    GCFinishedState(TBOOL a_bSucceeded);
    // Dead-stripped; see game/Unk7F24359C.cpp.
    TSTRIPPED GCFinishedState();
    virtual ~GCFinishedState();
    virtual GCSaveLoadState *RunStep(TFLOAT a_fDeltaTime);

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

// A memory-card file's status (Nintendo's CARDStat, 0x6C bytes).
struct TUnk7F24187CStat {
    TCHAR m_szFileName[32];    // 0x00
    TUINT m_uiLength;          // 0x20
    TUINT m_uiTime;            // 0x24
    TCHAR m_acGameName[4];     // 0x28
    TCHAR m_acCompany[2];      // 0x2C
    TUINT8 m_uiBannerFormat;   // 0x2E: bits 0-1 the banner's format, bit 2 the icon's animation
    TUINT8 m_uiPad2F;          // 0x2F
    TUINT m_uiIconAddr;        // 0x30
    TUINT16 m_uiIconFormat;    // 0x34: 2 bits per icon frame
    TUINT16 m_uiIconSpeed;     // 0x36: 2 bits per icon frame
    TUINT m_uiCommentAddr;     // 0x38
    TUINT m_uiOffsets[12];     // 0x3C
};

// Loads the save file (0x94 bytes): checks that it belongs to this game,
// reads it into the save data and checks it.
class GCLoadFileState : public GCSaveLoadState {
public:
    GCLoadFileState();
    virtual ~GCLoadFileState();
    virtual GCSaveLoadState *RunStep(TFLOAT a_fDeltaTime);
    // Runs the read to its end.
    virtual void Cancel();

    TINT m_iStep;             // 0x78: 3 when the reset button was pressed
    TUnk7F24187CFile m_oFile; // 0x7C
    TBOOL m_bWrongGame;       // 0x90: the file is another game's
};

// A question job whose constructor no code calls (it was dead-stripped, so
// the class keeps the address of its destructor). While the card stays
// unmounted it waits for an answer: 1 goes on to GCSaveFileState(1), 2 ends
// with -7; once the card is back it starts again (GCCheckCardState).
class GCCardRemovedState : public GCSaveLoadState {
public:
    TSTRIPPED GCCardRemovedState();
    virtual ~GCCardRemovedState();
    virtual GCSaveLoadState *RunStep(TFLOAT a_fDeltaTime);
};

// Saves (0x108 bytes): opens the save file (a_bUnk with a file there) or
// creates it, writes the save data, closes it and sets its icon and
// comment; then GCSaveFinishedState shows the result.
class GCSaveFileState : public GCSaveLoadState {
public:
    GCSaveFileState(TINT a_iUnk);
    virtual ~GCSaveFileState();
    virtual GCSaveLoadState *RunStep(TFLOAT a_fDeltaTime);
    // Runs the save to its end.
    virtual void Cancel();

    // Starts step a_iStep: 1 opens, 2 creates, 3 writes, 4 closes, 5 sets
    // the status, 6 ends.
    void SetStep(TINT a_iStep);

    TINT m_iStep;             // 0x78: 7 when the reset button was pressed
    TINT m_iFileNo;           // 0x7C
    TUnk7F24187CFile m_oFile; // 0x80
    TUnk7F24187CStat m_oStat; // 0x94
    TINT m_iUnk100;           // 0x100: a_iUnk
    TFLOAT m_fTime;           // 0x104: the time since the save began
};

// The end of a save (0x80 bytes): with a_bSucceeded it shows a message
// (another one when a save file was there and a_iUnk is set) for 1.5
// seconds, otherwise it asks whether to retry.
class GCSaveFinishedState : public GCSaveLoadState {
public:
    GCSaveFinishedState(TBOOL a_bSucceeded, TINT a_iUnk);
    virtual ~GCSaveFinishedState();
    virtual GCSaveLoadState *RunStep(TFLOAT a_fDeltaTime);

    TBOOL m_bSucceeded; // 0x78
    TFLOAT m_fTime;     // 0x7C: the time the message has shown
};

// A message job (0x84 bytes): shows the locale text a_iText with a menu of
// two or three answers. The first ends the operation (result 1, or -7 with
// a_iUnk2 or a_iUnk3); the second retries (with a_iUnk3: ends with 0); the
// third quits the game with a_bCanQuit (to the console's menu), or with
// a_iUnk3 unmounts the card and retries.
class GCMessageState : public GCSaveLoadState {
public:
    GCMessageState(TINT a_iText, TBOOL a_bCanQuit, TINT a_iUnk2, TINT a_iUnk3);
    virtual ~GCMessageState();
    virtual GCSaveLoadState *RunStep(TFLOAT a_fDeltaTime);

    TINT m_iUnk78;     // 0x78: a_iUnk2
    TBOOL m_bCanQuit;  // 0x7C
    TINT m_iUnk80;     // 0x80: a_iUnk3
};

#endif
