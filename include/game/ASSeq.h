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
// ASSeq.h): a file with one track of instructions per actor, run in parallel
// and synchronised through ASSeqFlag's bits. This version has no UI or
// transform, and the commands are the game's own. Its code is in
// src/game/ASSeq.cpp.
class ASSeq : public TObject {
    TDECLARE_CLASS();

public:
    enum { NUM_TRACKS_TABLE = 13 };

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
    // The common part of every instruction; the fields after it depend on
    // the instruction type, so each handler casts to its own struct.
    struct Instruction {
        TINT m_iType;      // 0x0
        TUINT32 m_uiFlags; // 0x4: bits 1 and 2 raise the flag
        TINT m_iFlagIndex;     // 0x8
        TINT m_iFlag;      // 0xC: a flag, or the command/name argument
    };
    struct WaitInstruction : Instruction {
        TFLOAT m_fDuration; // 0x10
        TUINT8 m_aUnk14[0x3C];
    };
    struct FadeInstruction : Instruction {
        TFLOAT m_fDuration; // 0x10
        TFLOAT m_fUnk;      // 0x14
        TUINT8 m_aUnk18[0x38];
    };
    struct VoiceInstruction : Instruction {
        TINT m_iSound;      // 0x10
        TINT m_iSoundType;  // 0x14
        TINT m_iEnabled;      // 0x18
        TINT m_iShowsText;      // 0x1C
        const TCHAR *m_szName; // 0x20
    };
    struct MessageInstruction {
        TINT m_iType;       // 0x0
        TUINT32 m_uiFlags;  // 0x4
        TINT m_aUnk08;      // 0x8
        const TCHAR *m_szName; // 0xC
        TFLOAT m_fTime;     // 0x10
        TUINT8 m_aUnk14[0x3C];
    };
    // Event 4 for the actors: an animation, played a_iLoops times (-1:
    // until stopped).
    struct AnimationInstruction {
        TINT m_iType;       // 0x0
        TUINT32 m_uiFlags;  // 0x4
        TINT m_aUnk08;      // 0x8
        TINT m_iUnk0C;      // 0xC
        const TCHAR *m_szName; // 0x10
        TINT m_iLoops;      // 0x14
    };
    // Events 0 (place the actor) and 2 (walk it there) for the actors: a
    // position in the file's axes and, for 0, a yaw in degrees.
    struct PlaceInstruction {
        TINT m_iType;       // 0x0
        TUINT32 m_uiFlags;  // 0x4
        TINT m_aUnk08;      // 0x8
        TFLOAT m_fX;        // 0xC
        TFLOAT m_fY;        // 0x10
        TFLOAT m_fZ;        // 0x14
        TFLOAT m_fYaw;      // 0x18
    };
    // Event 2 as ANTCharEntity's slot 5 reads it: the position, then a
    // word at 0x18 tested against 1 (passed to AActorComponent's slot 11).
    struct WalkInstruction {
        TINT m_iType;       // 0x0
        TUINT32 m_uiFlags;  // 0x4
        TINT m_aUnk08;      // 0x8
        TFLOAT m_fX;        // 0xC
        TFLOAT m_fY;        // 0x10
        TFLOAT m_fZ;        // 0x14
        TINT m_iStopAtTarget;      // 0x18
    };
    // Event 1 for the actors: a turn by an angle in degrees over a time.
    struct TurnInstruction {
        TINT m_iType;       // 0x0
        TUINT32 m_uiFlags;  // 0x4
        TINT m_aUnk08;      // 0x8
        TFLOAT m_fAngle;    // 0xC
        TFLOAT m_fTime;     // 0x10
    };
    struct CommandInstruction {
        TINT m_iType;       // 0x0
        TUINT32 m_uiFlags;  // 0x4
        TINT m_aUnk08;      // 0x8
        const TCHAR *m_szCommand; // 0xC
        const TCHAR *m_szArg1;    // 0x10
        const TCHAR *m_szArg2;    // 0x14
        TUINT8 m_aUnk18[0x34];
    };
    struct SubtitleInstruction {
        TINT m_iType;       // 0x0
        TUINT32 m_uiFlags;  // 0x4
        TINT m_aUnk08;      // 0x8
        const TCHAR *m_szName; // 0xC
        TFLOAT m_fTime;     // 0x10
        TINT m_iUnk14;      // 0x14
        TINT m_aCharacters[6];   // 0x18..0x2F
        void *m_apCharacterArgs[6]; // 0x30..0x47
        TINT m_iTimedBySound;      // 0x48
        TINT m_iVoice;      // 0x4C
    };
    struct MiniGameInstruction {
        TINT m_iType;       // 0x0
        TUINT32 m_uiFlags;  // 0x4
        TINT m_aUnk08;      // 0x8
        const TCHAR *m_szCommand; // 0xC
        const TCHAR *m_szClass;   // 0x10
        TUINT8 m_aUnk14[0x3C];
    };
    struct VoiceUpdateInstruction {
        TINT m_iType;       // 0x0
        TUINT32 m_uiFlags;  // 0x4
        TINT m_aUnk08;      // 0x8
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

    // The instruction handlers. The three copies of the actor event and its
    // update are kept under their addresses: they are identical in the game.
    void StartActorInstruction(TINT a_iTrack);
    void Unk7F239360(TINT a_iUnk);
    void StartPlace(TINT a_iTrack);
    void StartWalk(TINT a_iTrack);
    void StartVoice(TINT a_iTrack);
    void ShowMessage(TINT a_iTrack);
    void StartFade(TINT a_iTrack);
    void StartActorFlag(TINT a_iTrack);
    void Unk7F2396B8(TINT a_iUnk);
    void StartCommand(TINT a_iTrack);
    void StartEnd(TINT a_iUnk);
    void ShowSubtitle(TINT a_iTrack);
    TBOOL UpdateActorInstruction(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL UpdateReturnTrue(TINT a_iUnk, TFLOAT a_fDeltaTime);
    TBOOL IsMessageDone(TINT a_iUnk, TFLOAT a_fDeltaTime);
    TBOOL UpdatePlace(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL UpdateWalk(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL UpdateWait(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL IsFadeDone(TINT a_iUnk, TFLOAT a_fDeltaTime);
    TBOOL UpdateVoice(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL SetFlag(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL UpdateMiniGame(TINT a_iTrack, TFLOAT a_fDeltaTime);
    TBOOL UpdateReturnFalse(TINT a_iUnk, TFLOAT a_fDeltaTime);
    TBOOL UpdateSubtitle(TINT a_iTrack, TFLOAT a_fDeltaTime);

    TCHAR *m_szFileName;              // 0x04, TMalloc'd
    TUINT8 *m_pData;                  // 0x08, TMalloc'd
    Script *m_pScript;                // 0x0C
    Instruction **m_ppTracks;         // 0x10, current instruction of each track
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

    static TINT ms_aInstructionSizes[NUM_TRACKS_TABLE]; // 0x800B82D4
    static StartFunction ms_apfnStart[NUM_TRACKS_TABLE]; // 0x800B8308
    static UpdateFunction ms_apfnUpdate[NUM_TRACKS_TABLE]; // 0x800B8370
};

#endif
