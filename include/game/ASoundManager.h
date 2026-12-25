#ifndef GAME_ASOUNDMANAGER_H
#define GAME_ASOUNDMANAGER_H

#include "toshi/TTask.h"
#include "toshi/T2DList.h"
#include "toshi/T2SortedList.h"
#include "toshi/THPTimer.h"
#include "toshi/TEvent.h"
#include "toshi/TPString8.h"
#include "toshi/T2Map.h"
#include "toshi/T2Array.h"
#include "toshi/TBitArray.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2Vector.h"
#include "toshi/T2DataVector.h"
#include "toshi/T2ObjectPool.h"
#include "toshi/TSingleton.h"
#include "toshi/T2GlobalAllocator.h"

// Four words the sound functions pass by value (ASoundManager::PlayCueEx,
// ASoundManager::PlayCueEx): the first is unused, the other three go to the sound's extra fields.
struct TSoundExtra {
    TSoundExtra() : m_i0(0), m_i1(-1), m_i2(-2), m_i3(-1) {}

    // The music plays set the words through these (direct stores give the
    // original's copy a different order).
    void SetUnk3(TINT a_iUnk) { m_i3 = a_iUnk; }
    void SetUnk1(TINT a_iUnk) { m_i1 = a_iUnk; }
    void SetUnk2(TINT a_iUnk) { m_i2 = a_iUnk; }

    TINT m_i0;
    TINT m_i1;
    TINT m_i2;
    TINT m_i3;
};

// Twelve ints and how many are used (0x34 bytes): T2Vector<TINT, 12>. Its
// out-of-line functions are template copies at the end of
// game/AGUIAnimatedPicture.cpp.
typedef T2Vector<TINT, 12> TSoundIntArray;

// One of a sound's tracks (0x38 bytes): its play mode (-1: none; 1-3: its
// samples in turn, 4-6: at random) and the samples it has played.
struct ASoundTrack {
    ASoundTrack() : m_iPlaylistType(-1) {}

    TINT m_iPlaylistType;           // 0x0
    TSoundIntArray m_oSamples; // 0x4
};

// A sound's tracks: up to twelve.
typedef T2Vector<ASoundTrack, 12> TSoundTrackArray;

class ASoundBank;

// One sample of a sound: a bank and the sample's index in it (0x30 bytes,
// OpenBarnyard's ASound::Sample).
struct ASoundSample {
    // The pitch range is left as it is; the volume range is set in the
    // body (the sound parser, ASoundManager::LoadSoundBank, stores the maximum last but one).
    ASoundSample()
        : m_pBank(TNULL), m_iIndex(-1), m_fVolume(1.0f), m_fPitch(1.0f), m_iFrequency(44100), m_fStart(0.0f),
          m_fVarDelay(0.0f), m_iWeight(50)
    {
        m_fMinVolume = m_fMaxVolume = 0.0f;
    }

    ASoundBank *m_pBank;    // 0x0
    TINT m_iIndex;          // 0x4
    TFLOAT m_fVolume;       // 0x8
    TFLOAT m_fMinVolume;    // 0xC: the volume is scaled by a random
    TFLOAT m_fMaxVolume;    // 0x10: multiplier between these
    TFLOAT m_fPitch;        // 0x14: scales the bank's frequency ("pitches")
    TFLOAT m_fMinPitch;     // 0x18
    TFLOAT m_fMaxPitch;     // 0x1C
    TINT m_iFrequency;      // 0x20
    TFLOAT m_fStart;        // 0x24: the delay before it plays
    TFLOAT m_fVarDelay;     // 0x28: up to this much more, at random
    TINT m_iWeight;         // 0x2C: its chance to be picked in its track
};

// A sound's samples: a dynamic vector without the virtual destructor (0x14
// bytes). Its Clear is the instance in AApplication's range (T2DataVector<ASoundSample>::Clear).
typedef T2DataVector<ASoundSample> ASoundSampleVector;

// A sound definition (0x348 bytes, 0x2B3 of them in the manager): its node
// links it into the list of the group it belongs to.
extern AMemoryPoolAllocator g_aPoolAllocators[3] __asm__("g_aPoolAllocators");

struct ASoundDef {
    ASoundDef()
        : m_uiFlags(0), m_iGroup(0), m_ui8Priority(0xFF), m_fMinDistance(1.0f), m_oSamples(&g_aPoolAllocators[1], 0, 1)
    {
        m_oTrackBits.Create(12, 0);
    }
    // The destructor is the implicit one: GCC calls it (0x7F0422EC) where
    // the manager's destructor loops over the array, instead of inlining it.

    T2GenericDList::Node m_oNode;   // 0x0
    TUINT32 m_uiFlags;              // 0x8 (4: positional, 8: has a length, 0x10: ...)
    TPString8 m_strName;            // 0xC
    TINT m_iGroup;                  // 0x10, the index of its group (0x1C bytes each)
    TUINT8 m_ui8Priority;           // 0x14: the channel's FMOD priority (up to 128)
    TUINT8 m_aUnk15[3];             // 0x15
    TFLOAT m_fMinDistance;          // 0x18: a positional sound's FMOD minimum distance
    ASoundSampleVector m_oSamples;  // 0x1C
    TSoundIntArray m_oTrackSizes;        // 0x30
    TSoundTrackArray m_oTracks;     // 0x64
    TBitArray m_oTrackBits;            // 0x308: a bit per track
    TSoundIntArray m_oLoops;       // 0x314
};

// The manager's 0x2B3 sound definitions. Its constructor is out of line in
// the original (ASoundDefArray::ASoundDefArray: one loop with the definitions' constructor
// inline), while the destructor's loop is inline in the manager's.
struct ASoundDefArray {
    ASoundDef m_aSounds[0x2B3];
};

// A list of values, whose nodes come from an allocator (a template: its
// functions are among the unit's template copies). The name is ours; the
// sound manager's list of sound indices (0xC-byte nodes) is the only one.
template <class T>
struct T2ValueDList {
    T2ValueDList(T2Allocator *a_pAllocator) : m_pAllocator(a_pAllocator) {}

    void Push(const T &a_rValue);
    // Gives every node back to the allocator.
    void Clear();

    T2GenericDList::Node m_oRoot; // 0x0
    T2Allocator *m_pAllocator;    // 0x8

    // A node: 0xC bytes.
    struct Node : public T2GenericDList::Node {
        Node() {}
        Node(T a_Value) : m_Value(a_Value) {}
        T m_Value; // 0x8
    };
};

template <class T>
void T2ValueDList<T>::Clear()
{
    T2GenericDList::Node *pNode;
    while ((pNode = m_oRoot.m_pNext) != &m_oRoot) {
        pNode->Remove();
        m_pAllocator->Free(pNode);
    }
}

template <class T>
void T2ValueDList<T>::Push(const T &a_rValue)
{
    Node *pNode = m_pAllocator->template New<Node, T>(a_rValue);
    pNode->InsertBefore(&m_oRoot);
}

typedef T2ValueDList<TINT> TSoundIndexList;

struct ASoundVoice;

// A group of sounds (the volume of "InGame" or "Music"): 0x1C bytes.
struct ASoundGroup {
    // The volume at 0x10 is left as it is (OpenBarnyard's Category).
    ASoundGroup() : m_iPausesWithGame(1), m_iUnk4(1), m_iUnk8(0), m_fVolume(1.0f) {}

    TINT m_iPausesWithGame;                   // 0x0
    TINT m_iUnk4;                   // 0x4
    TINT m_iUnk8;                   // 0x8
    TFLOAT m_fVolume;               // 0xC
    TFLOAT m_fSavedVolume;                // 0x10
    T2DList<ASoundVoice> m_oVoices; // 0x14, its playing voices
};

// A function a voice calls when its sound ends, with the voice's handle and
// m_pData (0x10 bytes, from the manager's pool at 0x6C).
struct ASoundCallback : public T2DList<ASoundCallback>::Node {
    ASoundCallback() : m_pfnCallback(TNULL), m_pData(TNULL) {}

    void (*m_pfnCallback)(void *, TINT, void *); // 0x8
    void *m_pData;                               // 0xC
};

// One sample a voice plays: its FMOD channel (-1: none) and the sample
// (0x10 bytes).
struct ASoundVoicePart : public T2DList<ASoundVoicePart>::Node {
    // OpenBarnyard's ChannelRef defaults.
    ASoundVoicePart()
        : m_iChannel(-1), m_pSample(TNULL), m_iFlags(0), m_fVolume(1.0f), m_iFrequency(44100)
    {
    }

    TINT m_iChannel;         // 0x8
    ASoundSample *m_pSample; // 0xC
    TINT m_iFlags;           // 0x10
    TFLOAT m_fVolume;        // 0x14: kept until the channel starts
    TINT m_iFrequency;       // 0x18: the same
};

// A streamed voice part waiting for its stream to start (0x14 bytes, from
// the manager's pool at 0x3C; OpenBarnyard's StreamRef).
struct ASoundStream : public T2DList<ASoundStream>::Node {
    ASoundStream() : m_pPart(TNULL), m_pVoice(TNULL), m_iUnk10(-1) {}

    ASoundVoicePart *m_pPart;    // 0x8
    struct ASoundVoice *m_pVoice; // 0xC
    TINT m_iUnk10;               // 0x10
};

// A timed change to a voice (0x30 bytes, from the manager's pool at 0x24):
// m_iType 2 fades out, 3 changes the volume, 4 the pitch, 6 the position;
// it ends at m_fEndTime.
struct ASoundCommand : public T2DList<ASoundCommand>::Node {
    ASoundCommand();
    ~ASoundCommand();

    TINT m_iType;                // 0x8
    TFLOAT m_fEndTime;           // 0xC
    TINT m_iUnk10;               // 0x10
    struct ASoundVoice *m_pVoice; // 0x14
    ASoundSample *m_pSample;     // 0x18
    ASoundVoicePart *m_pPart;    // 0x1C
    TVector3 m_vValue;           // 0x20: the new volume or pitch (x), or position
    TINT m_iUnk2C;               // 0x2C
};

// Orders a voice's commands by start time (OpenBarnyard's
// SoundEventSortResults).
struct ASoundCommandSortResults {
    TINT operator()(const ASoundCommand &a_rcA, const ASoundCommand &a_rcB) const
    {
        TFLOAT fA = a_rcA.m_fEndTime;
        TFLOAT fB = a_rcB.m_fEndTime;
        if (fA > fB)
            return 1;
        if (fA < fB)
            return -1;
        return 0;
    }
};

typedef T2SortedList<ASoundCommand, T2DList<ASoundCommand>, ASoundCommandSortResults> ASoundCommandList;

// A voice's timed commands (0xC bytes): the list is allocated from the sound
// memory block; the node links the voice into the manager's list of voices
// with commands, sorted by their first command's end time. The constructor
// is in game/AGUIAnimatedPicture.cpp.
struct ASoundVoiceBuffer : public T2DList<ASoundVoiceBuffer>::Node {
    inline ASoundVoiceBuffer();
    ~ASoundVoiceBuffer()
    {
        if (m_pCommands)
            delete m_pCommands;
    }

    ASoundCommandList *m_pCommands;         // 0x8
};

// A playing voice (0x360 bytes, 128 of them in the manager).
// Orders the voices with commands by their first command's start time, a
// voice with commands before one without (OpenBarnyard's
// SoundEventListSortResults).
struct ASoundVoiceBufferSortResults {
    TINT operator()(const ASoundVoiceBuffer &a_rcA, const ASoundVoiceBuffer &a_rcB) const
    {
        if ((TINT)a_rcA.m_pCommands->Size() > 0) {
            if ((TINT)a_rcB.m_pCommands->Size() > 0) {
                ASoundCommand *pA = a_rcA.m_pCommands->Begin();
                ASoundCommand *pB = a_rcB.m_pCommands->Begin();
                if (pA->m_fEndTime > pB->m_fEndTime)
                    return 1;
                if (pA->m_fEndTime < pB->m_fEndTime)
                    return -1;
                return 0;
            }
            return 1;
        }
        if ((TINT)a_rcB.m_pCommands->Size() > 0)
            return -1;
        return 0;
    }
};

// The manager's list of voices with commands (OpenBarnyard's
// m_QueuedSortedEventLists).
typedef T2SortedList<ASoundVoiceBuffer, T2DList<ASoundVoiceBuffer>, ASoundVoiceBufferSortResults> ASoundVoiceBufferList;

struct ASoundVoice : public T2DList<ASoundVoice>::Node {
    ASoundVoice();
    ~ASoundVoice();
    // Stops the voice: calls its end callbacks, releases its samples and
    // gives its commands, callbacks and parts back to the manager's pools.
    void Reset();

    // 0x0: the node in its group's list of voices
    TINT m_iInUse;                 // 0x8, 1 while the voice is in use
    TINT m_iFadedOut;                 // 0xC
    TINT m_iFadingOut;                // 0x10
    TFLOAT m_fStartTime;              // 0x14, the start time
    ASoundDef *m_pSound;          // 0x18
    TFLOAT m_fPausedTime;              // 0x1C
    TINT m_iStreamPosition;                // 0x20: a stream's position, kept while paused
    TUINT8 m_aUnk24[0xC];         // 0x24
    TVector4 m_vPosition;         // 0x30
    TFLOAT m_fVolume;             // 0x40
    TFLOAT m_fPitch;              // 0x44
    TINT m_iNumPlaying;                // 0x48
    T2DList<ASoundVoicePart> m_oParts; // 0x4C, the samples it plays
    ASoundVoiceBuffer m_oBuffer;   // 0x54
    T2DList<ASoundCallback> m_aCallbacks[2]; // 0x60
    TSoundIntArray m_oLoops;      // 0x70: the sound's 0x314
    TSoundTrackArray m_oTracks;   // 0xA4: the sound's tracks
    TINT m_iNextStream;               // 0x348
    TINT m_iSample;               // 0x34C
    TINT m_iStream;               // 0x350
    TUINT8 m_aUnk354[0xC];        // 0x354
};

// The sound manager (game/AGUIAnimatedPicture.cpp), a task of 0xAAF5C bytes. Its
// layout is only partly known: the 0x2B3 sound definitions (0x348 bytes
// each) start at 0xB4, the 128 playing voices (0x360 bytes each) at
// 0x8DC50.
// The manager's 128 voices. A struct of their own: the manager's
// destructor finds the array's end from its start, as for the sounds.
struct ASoundVoiceArray {
    ASoundVoice m_aVoices[128];
};

// Where the listener is (OpenBarnyard's CameraData, 0x40 bytes).
struct ASoundCameraData {
    ASoundCameraData()
        : m_vPosition(TVector4::VEC_ZERO), m_vVelocity(TVector4::VEC_ZERO), m_vForward(TVector4::VEC_POSZ),
          m_vUp(TVector4::VEC_NEGY)
    {
    }

    TVector4 m_vPosition __attribute__((aligned(16))); // 0x0: the original's TVector4 is 16-aligned
    TVector4 m_vVelocity;                              // 0x10
    TVector4 m_vForward;                               // 0x20
    TVector4 m_vUp;                                    // 0x30
};

class ASoundManager : public TTask, public TSingleton<ASoundManager> {
    TDECLARE_CLASS();

public:
    typedef T2Map<TPString8, TINT, TPString8::Comparator> NameMap;
    // A command handler (OpenBarnyard's SoundEventManager::EventHandler).
    typedef void (ASoundManager::*CommandHandler)(ASoundCommand *a_pCommand);

    // The command types (OpenBarnyard's SOUNDEVENT; 5 and 7 have no handler).
    enum {
        COMMAND_PlaySound = 0,
        COMMAND_PlayStream = 1,
        COMMAND_Stop = 2,
        COMMAND_Volume = 3,
        COMMAND_Frequency = 4,
        COMMAND_Position = 6,
        COMMAND_NUMOF = 8
    };

    // OpenBarnyard's SoundEventManager: a handler for each command type.
    struct CommandHandlers {
        // Inline, in game/AGUIAnimatedPicture.cpp (it clears the table with memset).
        CommandHandlers();
        void Set(TINT a_iType, CommandHandler a_fnHandler) { m_aHandlers[a_iType] = a_fnHandler; }
        void Execute(TINT a_iType, ASoundManager *a_pManager, ASoundCommand *a_pCommand)
        {
            CommandHandler fnHandler = m_aHandlers[a_iType];
            (a_pManager->*fnHandler)(a_pCommand);
        }

        CommandHandler m_aHandlers[COMMAND_NUMOF]; // 0x0
    };

    ASoundManager();
    virtual ~ASoundManager();
    virtual TBOOL Reset();
    virtual TBOOL OnCreate();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnDestroy();
    virtual void OnChildDied(TClass *a_pClass, TTask *a_pDeletedTask);
    virtual void OnDeactivate();
    // Slot 15, after TTask's: calls PauseAllCues with the opposite.
    virtual void SetPlaying(TBOOL a_bUnk);

    // The listener's callback (TKernelInterface's event).
    static TBOOL OnSystemPause(void *a_pCaller, void *a_pOwner, void *a_pData);
    // 1 pauses the channels of every voice whose group pauses (counted, so
    // pauses nest); 0 undoes one pause and, at the last, restarts the
    // channels that were not paused on their own.
    void PauseAllCues(TINT a_bPause);

    // The update, as the pause screens call it.
    // TSTRIPPED: inlined everywhere; the original has no copy of its own.
    void Update(TFLOAT a_fDeltaTime) TSTRIPPED;

    TINT FindSound(const TPString8 &a_rName);
    // Returns the sound handle, or -1 (AFxTorch stores the result).
    TINT PlayCue3D(TINT a_iSound, const TVector3 &a_rcPosition, TFLOAT a_fVolume);
    // Plays sound a_iSound at a_rcPosition, unless the camera is further away
    // than a_fDistanceSq (squared; -1: always). Returns the voice, or -1.
    TINT PlayCue3DEx(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fUnk1, TINT a_iUnk, TFLOAT a_fUnk2, TFLOAT a_fDistanceSq);
    void StopCue(TINT a_iSound);
    // The air blaster changes a playing sound's pitch and reads its step.
    // Plays a sound at a position with an explicit volume (AActor's slot 11).
    void SetCuePosition(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fTime);
    ASoundCommand *CreateSoundEvent(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, ASoundSample *a_pSample,
                               const TVector3 &a_rcPosition, ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2);
    void SetCuePitch(TINT a_iSound, TFLOAT a_fVolume);
    void SetCueVolume(TINT a_iSound, TFLOAT a_fVolume);
    TFLOAT GetCuePitch(TINT a_iId);
    // Fades voice a_iVoice out over a_fDuration seconds with volume commands
    // (a_fRate of them a second), then stops it when a_bStop is TTRUE.
    // OpenBarnyard's FadeOutCue does it with a fade object instead.
    void FadeOutCue(TINT a_iVoice, TFLOAT a_fDuration, TBOOL a_bStop, TFLOAT a_fRate);
    TINT PlayMusicLooped(TINT a_iSound);
    // Play music (the three differ in the extra words they pass to ASoundManager::PlayCueEx).
    TINT PlayMusic(TINT a_iSound);
    TINT PlayCueWithOptions(TINT a_iSound, TINT a_i1, TINT a_i2);
    void SetMasterVolume(TINT a_iUnk);
    // Stores a_bOn; when it is 0, sets every one of the 128 sounds' volume
    // (the main menu's first screen calls it with 0).
    void SetMuted(TBOOL a_bOn);
    // TTRUE while voice a_iVoice is paused, has commands waiting or one of
    // its channels plays (a stream's channel counts until it has started).
    // OpenBarnyard's IsCuePlaying.
    TBOOL IsCuePlaying(TINT a_iVoice);
    ASoundVoice *GetVoice(TINT a_iVoice) TSTRIPPED;
    // Pauses (1) or unpauses voice a_iVoice; unpausing moves its start time
    // on by the time it was paused and puts it back in the command list.
    void PauseCue(TINT a_iVoice, TINT a_bPause);
    // Plays front-end sound a_iSound (1: can't, 7: page turn in the level picker).
    TINT PlayCue(TINT a_iSound);
    // The volume of a group of sounds ("InGame": what the movies play at).
    TFLOAT GetCategoryVolume(const TPString8 &a_rName);
    // Sets a group's volume (by name, adding the group if it is new; or by
    // index) over a_fTime seconds, and reapplies it to the group's voices.
    void SetCategoryVolume(const TPString8 &a_rName, TFLOAT a_fVolume, TFLOAT a_fTime);
    void SetCategoryVolume(TINT a_iGroup, TFLOAT a_fVolume, TFLOAT a_fTime);
    // The sound's length in seconds: its first sample's with flag 8, else
    // the sum of its samples' (0 for -1).
    TFLOAT GetSoundLength(TINT a_iSound);
    // Frees one of the 32 sounds made at run time (0x293 to 0x2B2): stops
    // its voice (a_iVoice, -1: none), gives its index back and clears its
    // samples.
    void FreeRuntimeSound(TINT a_iSound, TINT a_iVoice);
    // Stops every voice that is playing, releasing its samples.
    void StopAllCues();
    TINT IsCueActive(TINT a_iSound);
    // Called by the sound loader for a bank whose sounds did not load.
    // Reads the sound definitions from the TRB file a_szFile, then adds the
    // "Voice" group; TFALSE when the file does not load.
    TBOOL Load(const TCHAR *a_szFile);
    void LoadSoundBank(class TTRB *a_pTRB);
    // Sets the frequency of every sample from a_pBank: the bank's frequency
    // times the sample's scale at 0x14.
    void UpdateSampleFrequencies(class ASoundBank *a_pBank);
    // Sets the function that is called with a playing sound's handle and a_pData
    // when the sound ends.
    void SetCueCallback(TINT a_iSound, TINT a_iFlag, void (*a_pCallback)(void *, TINT, void *), void *a_pData);
    TINT IsCuePaused(TINT a_iSound);
    // Adds/removes a named sound category (called with "InGame" and
    // "Music" by the weapon-upgrade state).
    // Pauses (1) or unpauses (0) the voices of the group named a_rName.
    void PauseCategory(const TPString8 &a_rName, TINT a_bPause);

    // Plays front-end sound a_iSound with a volume and a pitch.
    // Starts sound a_iSound on a free voice (a_i0 1: also notes the time at
    // 0x1C); returns the voice, or -1.
    TINT PlayCueEx(TINT a_iSound, TFLOAT a_fVolume, TINT a_i0, TFLOAT a_fPitch, TINT a_i1, TINT a_i2, TINT a_i3);
    // A free voice after the last one handed out, or -1.
    TINT GetFreeCue();
    // Updates the timer and returns the seconds since the last Reset.
    TFLOAT GetDelta();
    // Queues the samples a_iStart..a_iEnd - 1 of track a_iTrack on a_pVoice
    // (OpenBarnyard's CreatePlaySoundEvent): flag 8 picks one of them, else
    // each plays (flag 0x10: streamed, 0x80: picked by weight). a_fDelay
    // (-1: none) delays them.
    void CreatePlaySoundEvent(ASoundVoice *a_pVoice, TINT a_iTrack, TINT a_iStart, TINT a_iEnd, TUINT32 a_uiFlags, TFLOAT a_fDelay,
                     TINT a_iUnk);
    // The next sample of a track that plays its samples in turn (modes 1-3)
    // or at random (4-6), remembered in the track's history.
    TINT PickNextSample(ASoundDef *a_pSound, TINT a_iTrack, TUINT32 a_uiFlags, ASoundTrack *a_pTrack,
                     TINT a_iStart, TINT a_iEnd);
    // Queues sample a_iSample of a_pVoice's sound.
    void QueueSample(ASoundVoice *a_pVoice, TINT a_iSample, TINT a_iTrack, TINT a_iStart, TINT a_iEnd, TUINT32 a_uiFlags,
                     TFLOAT a_fDelay, TINT a_iUnk);
    // The index of a_pSound's sample with the same name as sample a_iIndex
    // of its first sample's bank, or -1.
    TINT FindSample(ASoundDef *a_pSound, TINT a_iIndex);
    // Sets the music mode.
    void SetSpeakerMode(TINT a_iMode);
    void ShutdownFMOD();
    TBOOL InitialiseFMOD();

    // The music mode (4: menu music?, 2: ...), 0xAAF24 into the manager.
    TINT GetMusicMode() TSTRIPPED;

    TINT PlayCueEx(TINT a_iSound, TSoundExtra a_oExtra);
    TINT PlayCueEx(TINT a_iSound, TINT a_i0, TSoundExtra a_oExtra, TFLOAT a_fVolume, TFLOAT a_fPitch);
    TBOOL IsPaused();
    // Sets sound a_iSound's volume (0 to 1) over a_fTime seconds.
    void SetCueVolume(TINT a_iSound, TFLOAT a_fVolume, TFLOAT a_fTime);
    ASoundCommand *CreateSoundEvent(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, ASoundSample *a_pSample, TFLOAT a_fValue,
                               ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2);
    // Sets the value of each of a_pVoice's commands of type a_iType.
    void SetCommandValues(ASoundVoice *a_pVoice, TINT a_iType, TFLOAT a_fValue);
    // Sets sound a_iSound's pitch over a_fTime seconds.
    void SetCuePitch(TINT a_iSound, TFLOAT a_fPitch, TFLOAT a_fTime);
    // Stops sound a_iSound, fading it out over a_fTime seconds.
    void StopCue(TINT a_iSound, TFLOAT a_fTime);
    // Picks one of a_pSound's samples a_iStart..a_iEnd - 1 (track a_iTrack)
    // at random, each as likely as its weight.
    TINT PickSampleByWeight(ASoundDef *a_pSound, TINT a_iTrack, TINT a_iStart, TINT a_iEnd);
    // Removes a_pVoice's commands of type a_iType.
    void CancelCueEvents(ASoundVoice *a_pVoice, TINT a_iType);
    // Make a command for a voice (ASoundManager::CreateSoundEvent without a value,
    // ASoundManager::CreateSoundEvent with a float, ASoundManager::CreateSoundEvent with a
    // position) and queue it.
    ASoundCommand *CreateSoundEvent(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, ASoundSample *a_pSample,
                               ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2);
    // Adds a_pCommand to a_pVoice's commands in time order and, when the
    // first command changes, re-sorts the voice in the manager's list
    // (OpenBarnyard's AddEventToCue).
    void AddEventToCue(ASoundVoice *a_pVoice, ASoundCommand *a_pCommand);
    // Command handlers: stop the part (ASoundManager::EventHandler_StopAudio, through
    // ASoundManager::StopPart), set its volume, its frequency, its position.
    // Frees a channel: stops every part of the voice whose channel has the
    // lowest FMOD priority (the whole voice when it has no parts) and
    // returns that channel.
    TINT FreeChannel();
    // Command type 0: play a sample on a new part (OpenBarnyard's
    // EventHandler_PlaySound); a track's last sample queues the track's
    // next one.
    void EventHandler_PlayAudio(ASoundCommand *a_pCommand);
    // Starts a stream once FMOD has opened it; 1 when it is done with
    // (started or failed), 0 while it is still opening.
    TINT UpdateStreamCue(ASoundStream *a_pStream, TINT a_iChannel);
    // Command type 1: start a streamed part.
    void EventHandler_PlayStream(ASoundCommand *a_pCommand);
    void EventHandler_StopAudio(ASoundCommand *a_pCommand);
    void StopPart(ASoundVoice *a_pVoice, ASoundVoicePart *a_pPart);
    void EventHandler_Volume(ASoundCommand *a_pCommand);
    void EventHandler_Frequency(ASoundCommand *a_pCommand);
    void EventHandler_Position(ASoundCommand *a_pCommand);

    // sdata2 constant used by the sequence sound restart; another unit owns it.
    static const TFLOAT ms_fVolume3 __asm__("_13ASoundManager.ms_fVolume3");
    static TINT ms_iPauseCount __asm__("_13ASoundManager.ms_iPauseCount");
    // The "local" file system (OpenBarnyard's ms_pFileSystem).
    static class TFileSystem *ms_pFileSystem __asm__("g_pSoundFileSystem");

    // Load and free the TRB file whose "Main" symbol is
    // AVoiceData::ms_pSingleton.
    void LoadSoundData();
    void UnloadSoundData();

    T2DynamicObjectPool<ASoundCommand> m_oCommandPool; // 0x24
    T2DynamicObjectPool<ASoundStream> m_oStreamPool; // 0x3C
    T2DynamicObjectPool<ASoundVoicePart> m_oPartPool; // 0x54
    // The same type as the part pool (they share a vtable).
    T2DynamicObjectPool<ASoundVoicePart> m_oCallbackPool; // 0x6C
    NameMap m_oNameMap;                 // 0x84, sound name to sound index
    NameMap m_oGroupMap;                // 0x9C, group name to group index
    ASoundDefArray m_oSounds;           // 0xB4
    ASoundCameraData m_oCameraData;     // 0x8DC10
    ASoundVoiceArray m_oVoices;         // 0x8DC50
    T2DList<ASoundStream> m_oStreams;    // 0xA8C50, streams waiting to start
    T2Array<ASoundGroup, 16> m_aGroups; // 0xA8C58
    TSoundIndexList m_oFreeSounds;        // 0xA8E18, the free run-time sounds (0x293 to 0x2B2)
    T2ObjectPool<TSoundIndexList::Node, 0x2B3> m_oFreeSoundsPool; // 0xA8E30, its nodes
    TINT m_iLastVoice;                   // 0xAAEB0, the voice last handed out
    ASoundVoiceBufferList m_oCommandVoices; // 0xAAEB4, by first command's start time
    THPTimer m_oTimer;                  // 0xAAEBC
    TFLOAT m_fTime;                     // 0xAAECC, seconds since the last Reset
    CommandHandlers m_oHandlers;        // 0xAAED0
    TINT m_iMuted;                   // 0xAAF10, what SetMuted stores; 1 plays new channels silent
    TINT m_iUseMinHardwareChannels;                   // 0xAAF14 (1; OpenBarnyard's m_bUseMinHardwareChannels)
    TINT m_iMinHWChannels;                   // 0xAAF18 (32; m_iMinHWChannels)
    TINT m_iNumChannels;                   // 0xAAF1C (32; m_iNumChannels)
    TINT m_iGlobalFrequency;                   // 0xAAF20 (22050; m_iGlobalFrequency)
    TINT m_iMusicMode;                  // 0xAAF24
    TSoundExtra m_oUnkAAF28;            // 0xAAF28
    TGenericListener m_oListener;       // 0xAAF38
    TINT m_iAuxMemorySize;
    TINT m_iAuxMemory;
    TINT m_iSoundBufferSize;
    void *m_pSoundBuffer;                  // 0xAAF58, the sound buffer
};

inline void ASoundManager::Update(TFLOAT a_fDeltaTime) { OnUpdate(a_fDeltaTime); }
inline TINT ASoundManager::GetMusicMode() { return m_iMusicMode; }
inline ASoundVoice *ASoundManager::GetVoice(TINT a_iVoice)
{
    ASoundVoice *pVoices = m_oVoices.m_aVoices;
    return &pVoices[a_iVoice];
}

#endif
