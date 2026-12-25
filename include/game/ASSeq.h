#ifndef GAME_ASSEQ_H
#define GAME_ASSEQ_H

#include "toshi/TObject.h"
#include "toshi/TString8.h"
#include "toshi/TVector3.h"
#include "game/ASSeqFlag.h"

class ASSeqController;
class ANTWorldEntity;
class ASSeqFade;

// A scripted sequence (0x60 bytes), as in OpenBarnyard's ASSeq (Source/Units/
// ASSeq.h): a file with one track of commands per actor, run in parallel
// and synchronised through ASSeqFlag's bits. This version has no UI or
// transform. Its code is in
// src/game/ASSeq.cpp.
class ASSeq : public TObject {
    TDECLARE_CLASS();

public:
    // The commands of a script, in the file's numbering. The names of the
    // commands, of their flags and of most of their fields are Blue Tongue's
    // own: The Polar Express (PC, 2004) has the same command stream and a debug
    // function that prints it (0x4506E0 in PolarExpress.exe). That game has no
    // SetFlag and no Subtitle.
    enum CommandType {
        COMMAND_SPAWN,
        COMMAND_ROTATE,
        COMMAND_GOTO,
        COMMAND_WAITFOREVENT,
        COMMAND_PLAYANIM,
        COMMAND_PLAYSOUND,
        COMMAND_DISPLAYTEXT,
        COMMAND_FADE, // "FadeIn" and "FadeOut"
        COMMAND_SETACTORFLAG,
        COMMAND_SETFLAG,
        COMMAND_CUSTOM,
        COMMAND_SUBTITLE,
        COMMAND_END,
        NUM_COMMANDS
    };
    enum CommandFlag {
        COMMANDFLAG_NOWAIT = 1,
        COMMANDFLAG_EVENTALERT_BEG = 2, // raise the event when it begins
        COMMANDFLAG_EVENTALERT_END = 4, // raise the event when it ends
        COMMANDFLAG_INACTIVE = 8
    };
    // The actor isn't put back where it was after the sequence.
    enum ActorFlag { ACTOR_FLAG_NORESTOREPOS = 0 };

    // The file header and the script, right after it (both as in
    // OpenBarnyard; the offsets in the header are relative to the script).
    struct FileHeader {
        TINT m_iStringRelocsOffset; // 0x0
        TINT m_iStringRelocsSize;   // 0x4
        TINT m_iStringsOffset;      // 0x8
        TINT m_iPointerRelocsOffset;// 0xC
        TINT m_iPointerRelocsSize;  // 0x10
        TINT m_iPointersOffset;     // 0x14
    };
    struct Script {
        const TCHAR *m_szName;   // 0x0
        TINT m_iUnk04;           // 0x4
        TINT m_iNumTracks;       // 0x8
        TINT *m_apTrackActors;   // 0xC
        TUINT32 *m_aTrackOffsets;// 0x10
    };
    // The common part of every command; the fields after it depend on
    // the type, so each handler casts to its own struct.
    struct Command {
        TINT m_iType;            // 0x0: CommandType
        TUINT32 m_uiFlags;       // 0x4: CommandFlag
        TINT m_iGenerateEventID; // 0x8: the event the two EVENTALERT flags raise
        TINT m_iFlag;            // 0xC: the first argument
    };
    // m_iFlag is the event's "id"; 0 waits for the duration instead.
    struct WaitForEventCommand : Command {
        TFLOAT m_fDuration; // 0x10
        TUINT8 m_aUnk14[0x3C];
    };
    // m_iFlag is 0 for FadeIn and 1 for FadeOut.
    struct FadeCommand : Command {
        TFLOAT m_fDuration; // 0x10
        TFLOAT m_fUnk;      // 0x14: new in this game
        TUINT8 m_aUnk18[0x38];
    };
    struct PlaySoundCommand : Command {
        TINT m_iSoundID;        // 0x10
        TINT m_iSoundType;      // 0x14
        TINT m_iEnabled;        // 0x18: from here on new in this game
        TINT m_iShowsText;      // 0x1C
        const TCHAR *m_szTextID; // 0x20
    };
    struct DisplayTextCommand {
        TINT m_iType;            // 0x0
        TUINT32 m_uiFlags;       // 0x4
        TINT m_iGenerateEventID; // 0x8
        const TCHAR *m_szTextID; // 0xC: a number in The Polar Express
        TFLOAT m_fDuration;      // 0x10
        TINT m_iDisplayID;       // 0x14
        TUINT8 m_aUnk18[0x38];
    };
    // An animation, played m_iLoop times (-1: until stopped).
    struct PlayAnimCommand {
        TINT m_iType;            // 0x0
        TUINT32 m_uiFlags;       // 0x4
        TINT m_iGenerateEventID; // 0x8
        TINT m_iID;              // 0xC
        const TCHAR *m_szAnimName; // 0x10
        TINT m_iLoop;            // 0x14
        TINT m_iRootNode;        // 0x18
    };
    // Places the actor: a position in the file's axes and a direction in
    // degrees.
    struct SpawnCommand {
        TINT m_iType;            // 0x0
        TUINT32 m_uiFlags;       // 0x4
        TINT m_iGenerateEventID; // 0x8
        TFLOAT m_fX;             // 0xC
        TFLOAT m_fY;             // 0x10
        TFLOAT m_fZ;             // 0x14
        TFLOAT m_fDir;           // 0x18
    };
    // Sends the actor to a position, walking or running.
    struct GotoCommand {
        TINT m_iType;            // 0x0
        TUINT32 m_uiFlags;       // 0x4
        TINT m_iGenerateEventID; // 0x8
        TFLOAT m_fX;             // 0xC
        TFLOAT m_fY;             // 0x10
        TFLOAT m_fZ;             // 0x14
        TINT m_iWalk;            // 0x18
    };
    // Turns the actor by an angle in degrees over a time.
    struct RotateCommand {
        TINT m_iType;            // 0x0
        TUINT32 m_uiFlags;       // 0x4
        TINT m_iGenerateEventID; // 0x8
        TFLOAT m_fRotY;          // 0xC
        TFLOAT m_fDuration;      // 0x10
    };
    // A command by name, with up to three arguments.
    struct CustomCommand {
        TINT m_iType;            // 0x0
        TUINT32 m_uiFlags;       // 0x4
        TINT m_iGenerateEventID; // 0x8
        const TCHAR *m_szCommand; // 0xC
        const TCHAR *m_szData1;  // 0x10
        const TCHAR *m_szData2;  // 0x14
        const TCHAR *m_szData3;  // 0x18
        TUINT8 m_aUnk1C[0x30];
    };
    struct SubtitleCommand {
        TINT m_iType;       // 0x0
        TUINT32 m_uiFlags;  // 0x4
        TINT m_iGenerateEventID; // 0x8
        const TCHAR *m_szName; // 0xC
        TFLOAT m_fTime;     // 0x10
        TINT m_iUnk14;      // 0x14
        TINT m_aCharacters[6];   // 0x18..0x2F
        void *m_apCharacterArgs[6]; // 0x30..0x47
        TINT m_iTimedBySound;      // 0x48
        TINT m_iVoice;      // 0x4C
    };
    struct MiniGameCommand {
        TINT m_iType;       // 0x0
        TUINT32 m_uiFlags;  // 0x4
        TINT m_iGenerateEventID; // 0x8
        const TCHAR *m_szCommand; // 0xC
        const TCHAR *m_szData1;   // 0x10: the state class to create
        TUINT8 m_aUnk14[0x3C];
    };
    struct PlaySoundUpdateCommand {
        TINT m_iType;       // 0x0
        TUINT32 m_uiFlags;  // 0x4
        TINT m_iGenerateEventID; // 0x8
        TINT m_iFlag;       // 0xC
        TINT m_aUnk10;      // 0x10
        TINT m_iSoundType;  // 0x14
        TINT m_iUnk18;      // 0x18
        TINT m_iShowsText;      // 0x1C
        TUINT8 m_aUnk20[0x28]; // 0x20..0x47
        TINT m_iTimedBySound;      // 0x48
    };

    typedef void (ASSeq::*StartFunction)(TINT);
    typedef TBOOL (ASSeq::*UpdateFunction)(TINT, TFLOAT);

    ASSeq();
    ASSeq(ASSeqController *a_pController);
    virtual ~ASSeq();

    static TINT GetCommand(const TCHAR *a_szName);

    TBOOL Load(const TCHAR *a_szFileName, const void *a_pData, TUINT a_uiSize);
    TBOOL RelocateStrings();
    TBOOL RelocatePointers();
    void ResetTracks();
    void DeactivateActors();
    TBOOL ActivateActors();
    TINT TakeActor(TINT a_iActor);
    void Unk7F239244(TINT a_iUnk);
    const TCHAR *GetName() const;
    void OnFinished();

    TBOOL Start();
    void Stop(TBOOL a_bUnk);
    void Update(TFLOAT a_fDeltaTime);

    // The commands' handlers: how each starts, and its update (TTRUE when done).
    void StartActorCommand(TINT a_iTrack);
    void StartWaitForEvent(TINT a_iUnk);
    void StartSpawn(TINT a_iTrack);
    void StartGoto(TINT a_iTrack);
    void StartPlaySound(TINT a_iTrack);
    void StartDisplayText(TINT a_iTrack);
    void StartFade(TINT a_iTrack);
    void StartSetActorFlag(TINT a_iTrack);
    void StartSetFlag(TINT a_iUnk);
    void StartCustom(TINT a_iTrack);
    void StartEnd(TINT a_iUnk);
    void StartSubtitle(TINT a_iTrack);
    TBOOL UpdateActorCommand(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL UpdateSetActorFlag(TINT a_iUnk, TFLOAT a_fDeltaTime);
    TBOOL UpdateDisplayText(TINT a_iUnk, TFLOAT a_fDeltaTime);
    TBOOL UpdateSpawn(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL UpdateGoto(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL UpdateWaitForEvent(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL UpdateFade(TINT a_iUnk, TFLOAT a_fDeltaTime);
    TBOOL UpdatePlaySound(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL SetFlag(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL UpdateCustom(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL UpdateEnd(TINT a_iUnk, TFLOAT a_fDeltaTime);
    TBOOL UpdateSubtitle(TINT a_iTrack, TFLOAT a_fDeltaTime);

    TCHAR *m_szFileName;              // 0x04, TMalloc'd
    TUINT8 *m_pData;                  // 0x08, TMalloc'd
    Script *m_pScript;                // 0x0C
    Command **m_ppTracks;         // 0x10, current command of each track
    Script *m_pScriptHeader;          // 0x14
    TBOOL m_bPlaying;                 // 0x18
    ASSeqFlag m_oFlags;               // 0x1C
    TINT m_iNumFinishedTracks;        // 0x28
    TFLOAT *m_pTrackTimes;            // 0x2C
    ASSeqController *m_pController;   // 0x30
    TBOOL m_bStarted;                 // 0x34
    TINT m_iUnk38;                    // 0x38
    TBOOL m_bWasPlayed;                   // 0x3C
    TFLOAT m_fPlayTime;                  // 0x40
    void *m_pUnk44;                   // 0x44
    TBOOL m_bEndsLevel;                   // 0x48
    TBOOL m_bStopping;                   // 0x4C, waiting for the fade after Stop
    void (*m_pFinishedCallback)(ASSeq *, void *); // 0x50
    void *m_pOnFinishedUserData;      // 0x54
    TINT m_iSound;                    // 0x58, -1 when none
    TFLOAT m_fSoundTime;                  // 0x5C

    static TINT ms_aCommandSizes[NUM_COMMANDS]; // 0x800B82D4
    static StartFunction ms_apfnStart[NUM_COMMANDS]; // 0x800B8308
    static UpdateFunction ms_apfnUpdate[NUM_COMMANDS]; // 0x800B8370
};

#endif
