#ifndef GAME_ASOUNDMANAGER_H
#define GAME_ASOUNDMANAGER_H

#include "toshi/TTask.h"
#include "toshi/T2DList.h"
#include "toshi/T2SortedList.h"
#include "toshi/THPTimer.h"
#include "toshi/TEvent.h"
#include "toshi/TPString8.h"
#include "toshi/T2Map.h"
#include "toshi/TBitArray.h"
#include "toshi/TVector3.h"
#include "toshi/TVector4.h"
#include "toshi/T2DynamicVector.h"
#include "toshi/T2ObjectPool.h"
#include "toshi/TSingleton.h"
#include "toshi/T2GlobalAllocator.h"

// Four words the sound functions pass by value (fn_7F03CC28, fn_7F03CC8C):
// the first is unused, the other three go to the sound's extra fields.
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

// Twelve ints and how many are used (0x34 bytes). Its functions are copies
// at the end of game/Unk7F037D6C.cpp.
struct TSoundIntArray {
    // An index into the array and the array (T2Vector's iterator).
    struct Iterator {
        // A copy constructor of its own: Begin's result is built in the
        // variable, End's in a temporary (fn_7F040A14).
        Iterator() {}
        Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pArray(a_rOther.m_pArray) {}
        TINT &operator*() { return m_pArray->m_aItems[m_iIndex]; }
        Iterator &operator++()
        {
            m_iIndex++;
            return *this;
        }
        TBOOL operator!=(const Iterator &a_rOther) const
        {
            return m_iIndex != a_rOther.m_iIndex || m_pArray != a_rOther.m_pArray;
        }

        TINT m_iIndex;            // 0x0
        TSoundIntArray *m_pArray; // 0x4
    };

    TSoundIntArray() : m_iCount(0) {}
    TINT Size() const __asm__("fn_7F041D38");
    TBOOL IsEmpty() const __asm__("fn_7F042174");
    Iterator Begin() __asm__("fn_7F042184");
    Iterator End() __asm__("fn_7F042198");
    // Zeroes the used items and empties the array.
    void Clear() __asm__("fn_7F0421AC");
    void PushBack(const TINT &a_rValue) __asm__("fn_7F041CE0");
    TSoundIntArray &operator=(const TSoundIntArray &a_rOther) __asm__("fn_7F041C58");
    // T2Vector's operator[]: through a pointer to the items.
    TINT &operator[](TINT a_iIndex)
    {
        TINT *pItems = m_aItems;
        return pItems[a_iIndex];
    }

    TINT m_iCount;       // 0x0
    TINT m_aItems[12];   // 0x4
};

// A sound's tracks: up to twelve, each an int and its own int array.
struct TSoundTrackArray {
    struct Track {
        Track() : m_iUnk0(-1) {}

        TINT m_iUnk0;
        TSoundIntArray m_oUnk4;
    };

    TSoundTrackArray() : m_iCount(0) {}
    TSoundTrackArray &operator=(const TSoundTrackArray &a_rOther) __asm__("fn_7F041E20");

    TINT m_iCount;       // 0x0
    Track m_aTracks[12]; // 0x4
};

class ASoundBank;

// One sample of a sound: a bank and the sample's index in it (0x30 bytes,
// OpenBarnyard's ASound::Sample).
struct ASoundSample {
    ASoundBank *m_pBank;    // 0x0
    TINT m_iIndex;          // 0x4
    TFLOAT m_fVolume;       // 0x8
    TFLOAT m_fMinVolume;    // 0xC: the volume is scaled by a random
    TFLOAT m_fMaxVolume;    // 0x10: multiplier between these
    TFLOAT m_fUnk14;        // 0x14: scales the bank's frequency (fPitch)
    TFLOAT m_fMinPitch;     // 0x18
    TFLOAT m_fMaxPitch;     // 0x1C
    TINT m_iFrequency;      // 0x20
    TFLOAT m_fStart;        // 0x24: the delay before it plays
    TFLOAT m_fVarDelay;     // 0x28: up to this much more, at random
    TINT m_iWeight;         // 0x2C: its chance to be picked in its track
};

// A sound's samples: a dynamic vector without the virtual destructor (0x14
// bytes). Its Size and Clear are template copies whose element type's name
// is unknown (fn_7F041D04 in this unit, fn_7F0061BC in AApplication).
class ASoundSampleVector : public T2GenericDynamicVector {
public:
    // T2DynamicVector's iterator.
    class Iterator {
    public:
        Iterator() {}
        Iterator(const Iterator &a_rOther) : m_iIndex(a_rOther.m_iIndex), m_pVector(a_rOther.m_pVector) {}

        ASoundSample *operator->() { return &((ASoundSample *)m_pVector->m_poElements)[m_iIndex]; }
        TBOOL operator!=(const Iterator &a_rOther) const
        {
            return m_iIndex != a_rOther.m_iIndex || m_pVector != a_rOther.m_pVector;
        }
        Iterator &operator++()
        {
            m_iIndex++;
            return *this;
        }

        TINT m_iIndex;                 // 0x0
        ASoundSampleVector *m_pVector; // 0x4
    };

    ASoundSampleVector(T2Allocator *a_pAllocator, TINT a_iInitialSize, TINT a_iGrowSize)
        : T2GenericDynamicVector(a_pAllocator, a_iInitialSize, a_iGrowSize, sizeof(ASoundSample))
    {
    }
    // An empty vector on the same allocator, then a copy of the elements.
    ASoundSampleVector(const ASoundSampleVector &a_rOther) : T2GenericDynamicVector(a_rOther.m_pAllocator, 0, 0, 0)
    {
        *this = a_rOther;
    }
    // Clear, then Copy.
    ASoundSampleVector &operator=(const ASoundSampleVector &a_rOther) __asm__("fn_7F0421E8");
    Iterator Begin() __asm__("fn_7F042228");
    Iterator End() __asm__("fn_7F04223C");
    ~ASoundSampleVector()
    {
        Clear();
        if (m_pAllocator != TNULL)
            Reallocate(0, sizeof(ASoundSample));
        else
            m_poElements = TNULL;
    }

    TINT Size() const __asm__("fn_7F041D04");
    void Clear() __asm__("fn_7F0061BC");
    // Drops the samples past a_iCapacity and reallocates to that capacity.
    void Unk7F041788(TINT a_iCapacity) __asm__("fn_7F041788");
    ASoundSample &operator[](TINT a_iIndex) { return ((ASoundSample *)m_poElements)[a_iIndex]; }
    // T2DynamicVector's offset-first access.
    ASoundSample &At(TINT a_iIndex) { return *(ASoundSample *)(a_iIndex * sizeof(ASoundSample) + (TUINT)m_poElements); }
};

// A sound definition (0x348 bytes, 0x2B3 of them in the manager): its node
// links it into the list of the group it belongs to.
extern TUnk800AEA30 g_aPoolAllocators[3] __asm__("lbl_800E86DC");

struct ASoundDef {
    ASoundDef()
        : m_uiFlags(0), m_iGroup(0), m_ui8Priority(0xFF), m_fMinDistance(1.0f), m_oSamples(&g_aPoolAllocators[1], 0, 1)
    {
        m_oUnk308.Create(12, 0);
    }
    // Out of line (fn_7F0422EC), so the array's destructor loop is inline
    // in the manager's.
    ~ASoundDef();

    T2GenericDList::Node m_oNode;   // 0x0
    TUINT32 m_uiFlags;              // 0x8 (4: positional, 8: has a length, 0x10: ...)
    TPString8 m_strName;            // 0xC
    TINT m_iGroup;                  // 0x10, the index of its group (0x1C bytes each)
    TUINT8 m_ui8Priority;           // 0x14: the channel's FMOD priority (up to 128)
    TUINT8 m_aUnk15[3];             // 0x15
    TFLOAT m_fMinDistance;          // 0x18: a positional sound's FMOD minimum distance
    ASoundSampleVector m_oSamples;  // 0x1C
    TSoundIntArray m_oUnk30;        // 0x30
    TSoundTrackArray m_oTracks;     // 0x64
    TBitArray m_oUnk308;            // 0x308: a bit per track
    TSoundIntArray m_oUnk314;       // 0x314
};

// The manager's 0x2B3 sound definitions. Its constructor is out of line in
// the original (fn_7F042390: one loop with the definitions' constructor
// inline), while the destructor's loop is inline in the manager's.
struct ASoundDefArray {
    ASoundDef m_aSounds[0x2B3];
};

// A list of sound indices (a node holds an int: 0xC bytes), whose nodes come
// from the pool behind it. Its functions are template copies in this unit.
struct TSoundIndexList {
    TSoundIndexList(T2Allocator *a_pAllocator) : m_pAllocator(a_pAllocator) {}

    void Push(const TINT &a_riIndex) __asm__("fn_7F0417F4");
    // Gives every node back to a_pPool.
    void Clear() __asm__("fn_7F041524");

    T2GenericDList::Node m_oRoot; // 0x0
    T2Allocator *m_pAllocator;    // 0x8

    // A node: 0xC bytes.
    struct Node : public T2GenericDList::Node {
        TINT m_iIndex; // 0x8
    };
};

struct ASoundVoice;

// A group of sounds (the volume of "InGame" or "Music"): 0x1C bytes.
struct ASoundGroup {
    // The volume at 0x10 is left as it is (OpenBarnyard's Category).
    ASoundGroup() : m_iUnk0(1), m_iUnk4(1), m_iUnk8(0), m_fVolume(1.0f) {}

    TINT m_iUnk0;                   // 0x0
    TINT m_iUnk4;                   // 0x4
    TINT m_iUnk8;                   // 0x8
    TFLOAT m_fVolume;               // 0xC
    TFLOAT m_fUnk10;                // 0x10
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
        : m_iChannel(-1), m_pSample(TNULL), m_iUnk10(0), m_fVolume(1.0f), m_iFrequency(44100)
    {
    }

    TINT m_iChannel;         // 0x8
    ASoundSample *m_pSample; // 0xC
    TINT m_iUnk10;           // 0x10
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
        if (!(fA >= fB))
            return -1;
        return 0;
    }
};

typedef T2SortedList<ASoundCommand, T2DList<ASoundCommand>, ASoundCommandSortResults> ASoundCommandList;

// A voice's timed commands (0xC bytes): the list is allocated from the sound
// memory block; the node links the voice into the manager's list of voices
// with commands, sorted by their first command's end time. The constructor
// is in game/Unk7F037D6C.cpp.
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
                if (!(pA->m_fEndTime >= pB->m_fEndTime))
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
    void Unk7F03FFC8();

    // 0x0: the node in its group's list of voices
    TINT m_iUnk8;                 // 0x8, 1 while the voice is in use
    TINT m_iUnkC;                 // 0xC
    TINT m_iUnk10;                // 0x10
    TFLOAT m_fUnk14;              // 0x14, the start time
    ASoundDef *m_pSound;          // 0x18
    TFLOAT m_fUnk1C;              // 0x1C
    TINT m_iUnk20;                // 0x20: a stream's position, kept while paused
    TUINT8 m_aUnk24[0xC];         // 0x24
    TVector4 m_vPosition;         // 0x30
    TFLOAT m_fVolume;             // 0x40
    TFLOAT m_fPitch;              // 0x44
    TINT m_iUnk48;                // 0x48
    T2DList<ASoundVoicePart> m_oParts; // 0x4C, the samples it plays
    ASoundVoiceBuffer m_oUnk54;   // 0x54
    T2DList<ASoundCallback> m_aCallbacks[2]; // 0x60
    TSoundIntArray m_oUnk70;      // 0x70: the sound's 0x314
    TSoundTrackArray m_oTracks;   // 0xA4: the sound's tracks
    TINT m_iUnk348;               // 0x348
    TINT m_iUnk34C;               // 0x34C
    TINT m_iUnk350;               // 0x350
    TUINT8 m_aUnk354[0xC];        // 0x354
};

// The sound manager (game/Unk7F037D6C.cpp), a task of 0xAAF5C bytes. Its
// layout is only partly known: the 0x2B3 sound definitions (0x348 bytes
// each) start at 0xB4, the 128 playing voices (0x360 bytes each) at
// 0x8DC50. Functions this unit doesn't write yet are the original's code;
// their names are unknown, so they keep their addresses.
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
        // Inline, in game/Unk7F037D6C.cpp (it clears the table with memset).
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
    // Slot 15, after TTask's: calls Unk7F03E1AC with the opposite.
    virtual void Unk15(TBOOL a_bUnk);

    // The listener's callback (TKernelInterface's event).
    static TBOOL Unk7F03B770(void *a_pCaller, void *a_pOwner, void *a_pData);
    // 1 pauses the channels of every voice whose group pauses (counted, so
    // pauses nest); 0 undoes one pause and, at the last, restarts the
    // channels that were not paused on their own.
    void Unk7F03E1AC(TINT a_bPause);

    // The update, as the pause screens call it.
    void Update(TFLOAT a_fDeltaTime) { OnUpdate(a_fDeltaTime); }

    TINT Unk7F03CA00(const TPString8 &a_rName);
    // Returns the sound handle, or -1 (AFxTorch stores the result).
    TINT Unk7F03CE84(TINT a_iSound, const TVector3 &a_rcPosition, TFLOAT a_fVolume);
    // Plays sound a_iSound at a_rcPosition, unless the camera is further away
    // than a_fDistanceSq (squared; -1: always). Returns the voice, or -1.
    TINT Unk7F03CEBC(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fUnk1, TINT a_iUnk, TFLOAT a_fUnk2, TFLOAT a_fDistanceSq);
    void Unk7F03D078(TINT a_iSound);
    // The air blaster changes a playing sound's pitch and reads its step.
    // Plays a sound at a position with an explicit volume (AActor's slot 11).
    void Unk7F03D92C(TINT a_iSound, const TVector4 &a_rcPosition, TFLOAT a_fTime);
    ASoundCommand *Unk7F03E810(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, ASoundSample *a_pSample,
                               const TVector3 &a_rcPosition, ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2);
    void Unk7F03D768(TINT a_iSound, TFLOAT a_fVolume);
    void Unk7F03D2F4(TINT a_iSound, TFLOAT a_fVolume);
    TFLOAT Unk7F03D8EC(TINT a_iId);
    // Fades voice a_iVoice out over a_fDuration seconds with volume commands
    // (a_fRate of them a second), then stops it when a_bStop is TTRUE.
    // OpenBarnyard's FadeOutCue does it with a fade object instead.
    void Unk7F03DA64(TINT a_iVoice, TFLOAT a_fDuration, TBOOL a_bStop, TFLOAT a_fRate);
    TINT Unk7F040FB4(TINT a_iSound);
    // Play music (the three differ in the extra words they pass to fn_7F03CC28).
    TINT Unk7F040F30(TINT a_iSound);
    TINT Unk7F041038(TINT a_iSound, TINT a_i1, TINT a_i2);
    void Unk7F040F0C(TINT a_iUnk);
    // Stores a_bOn; when it is 0, sets every one of the 128 sounds' volume
    // (the main menu's first screen calls it with 0).
    void Unk7F03DCB8(TBOOL a_bOn);
    // TTRUE while voice a_iVoice is paused, has commands waiting or one of
    // its channels plays (a stream's channel counts until it has started).
    // OpenBarnyard's IsCuePlaying.
    TBOOL Unk7F03E4C8(TINT a_iVoice);
    ASoundVoice *GetVoice(TINT a_iVoice)
    {
        ASoundVoice *pVoices = m_oVoices.m_aVoices;
        return &pVoices[a_iVoice];
    }
    // Pauses (1) or unpauses voice a_iVoice; unpausing moves its start time
    // on by the time it was paused and puts it back in the command list.
    void Unk7F03DD14(TINT a_iVoice, TINT a_bPause);
    // Plays front-end sound a_iSound (1: can't, 7: page turn in the level picker).
    TINT Unk7F03CBE8(TINT a_iSound);
    // The volume of a group of sounds ("InGame": what the movies play at).
    TFLOAT Unk7F03D688(const TPString8 &a_rName);
    // Sets a group's volume (by name, adding the group if it is new; or by
    // index) over a_fTime seconds, and reapplies it to the group's voices.
    void Unk7F03D4A4(const TPString8 &a_rName, TFLOAT a_fVolume, TFLOAT a_fTime);
    void Unk7F03D5A8(TINT a_iGroup, TFLOAT a_fVolume, TFLOAT a_fTime);
    // The sound's length in seconds: its first sample's with flag 8, else
    // the sum of its samples' (0 for -1).
    TFLOAT Unk7F03CAC4(TINT a_iSound);
    // Frees one of the 32 sounds made at run time (0x293 to 0x2B2): stops
    // its voice (a_iVoice, -1: none), gives its index back and clears its
    // samples.
    void Unk7F03CB70(TINT a_iSound, TINT a_iVoice);
    // Stops every voice that is playing, releasing its samples.
    void Unk7F03D1EC();
    TINT Unk7F03E3D0(TINT a_iSound);
    // Called by the sound loader for a bank whose sounds did not load.
    // Reads the sound definitions from the TRB file a_szFile, then adds the
    // "Voice" group; TFALSE when the file does not load.
    TBOOL Load(const TCHAR *a_szFile);
    void Unk7F03BD28(class TTRB *a_pTRB) __asm__("fn_7F03BD28");
    // Sets the frequency of every sample from a_pBank: the bank's frequency
    // times the sample's scale at 0x14.
    void Unk7F03E3F4(class ASoundBank *a_pBank);
    // Sets the function that is called with a playing sound's handle and a_pData
    // when the sound ends.
    void Unk7F03CFA8(TINT a_iSound, TINT a_iFlag, void (*a_pCallback)(void *, TINT, void *), void *a_pData);
    TINT Unk7F03E370(TINT a_iSound);
    // Adds/removes a named sound category (called with "InGame" and
    // "Music" by the weapon-upgrade state).
    // Pauses (1) or unpauses (0) the voices of the group named a_rName.
    void Unk7F03E060(const TPString8 &a_rName, TINT a_bPause);

    // Plays front-end sound a_iSound with a volume and a pitch (fn_7F03CCBC).
    // Starts sound a_iSound on a free voice (a_i0 1: also notes the time at
    // 0x1C); returns the voice, or -1.
    TINT Unk7F03CCBC(TINT a_iSound, TFLOAT a_fVolume, TINT a_i0, TFLOAT a_fPitch, TINT a_i1, TINT a_i2, TINT a_i3);
    // A free voice after the last one handed out, or -1.
    TINT Unk7F03F2BC();
    // Updates the timer and returns the seconds since the last Reset.
    TFLOAT Unk7F0412B0();
    // Queues the samples a_iStart..a_iEnd - 1 of track a_iTrack on a_pVoice
    // (OpenBarnyard's CreatePlaySoundEvent): flag 8 picks one of them, else
    // each plays (flag 0x10: streamed, 0x80: picked by weight). a_fDelay
    // (-1: none) delays them.
    void Unk7F0404D4(ASoundVoice *a_pVoice, TINT a_iTrack, TINT a_iStart, TINT a_iEnd, TUINT32 a_uiFlags, TFLOAT a_fDelay,
                     TINT a_iUnk) __asm__("fn_7F0404D4");
    // The next sample of a track that plays its samples in turn (modes 1-3)
    // or at random (4-6), remembered in the track's history.
    TINT Unk7F040A14(ASoundDef *a_pSound, TINT a_iTrack, TUINT32 a_uiFlags, TSoundTrackArray::Track *a_pTrack,
                     TINT a_iStart, TINT a_iEnd) __asm__("fn_7F040A14");
    // Queues sample a_iSample of a_pVoice's sound.
    void Unk7F040BB8(ASoundVoice *a_pVoice, TINT a_iSample, TINT a_iTrack, TINT a_iStart, TINT a_iEnd, TUINT32 a_uiFlags,
                     TFLOAT a_fDelay, TINT a_iUnk) __asm__("fn_7F040BB8");
    // The index of a_pSound's sample with the same name as sample a_iIndex
    // of its first sample's bank, or -1.
    TINT Unk7F0410BC(ASoundDef *a_pSound, TINT a_iIndex) __asm__("fn_7F0410BC");
    // Sets the music mode (fn_7F03FD24).
    void Unk7F03FD24(TINT a_iMode);
    void Unk7F03FD90();
    TBOOL Unk7F03FC54();

    // The music mode (4: menu music?, 2: ...), 0xAAF24 into the manager.
    TINT GetMusicMode() { return m_iMusicMode; }

    TINT Unk7F03CC28(TINT a_iSound, TSoundExtra a_oExtra);
    TINT Unk7F03CC8C(TINT a_iSound, TINT a_i0, TSoundExtra a_oExtra, TFLOAT a_fVolume, TFLOAT a_fPitch);
    TBOOL Unk7F03E3B8();
    // Sets sound a_iSound's volume (0 to 1) over a_fTime seconds.
    void Unk7F03D31C(TINT a_iSound, TFLOAT a_fVolume, TFLOAT a_fTime);
    ASoundCommand *Unk7F03E728(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, ASoundSample *a_pSample, TFLOAT a_fValue,
                               ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2);
    // Sets the value of each of a_pVoice's commands of type a_iType.
    void Unk7F0402B8(ASoundVoice *a_pVoice, TINT a_iType, TFLOAT a_fValue);
    // Sets sound a_iSound's pitch over a_fTime seconds.
    void Unk7F03D790(TINT a_iSound, TFLOAT a_fPitch, TFLOAT a_fTime);
    // Stops sound a_iSound, fading it out over a_fTime seconds.
    void Unk7F03D0A0(TINT a_iSound, TFLOAT a_fTime);
    // Picks one of a_pSound's samples a_iStart..a_iEnd - 1 (track a_iTrack)
    // at random, each as likely as its weight.
    TINT Unk7F040374(ASoundDef *a_pSound, TINT a_iTrack, TINT a_iStart, TINT a_iEnd);
    // Removes a_pVoice's commands of type a_iType.
    void Unk7F0401BC(ASoundVoice *a_pVoice, TINT a_iType);
    // Make a command for a voice (fn_7F03E650 without a value, fn_7F03E728
    // with a float, fn_7F03E810 with a position) and queue it.
    ASoundCommand *Unk7F03E650(TINT a_iType, TFLOAT a_fTime, ASoundVoice *a_pVoice, ASoundSample *a_pSample,
                               ASoundVoicePart *a_pPart, TINT a_iUnk1, TINT a_iUnk2);
    // Adds a_pCommand to a_pVoice's commands in time order and, when the
    // first command changes, re-sorts the voice in the manager's list
    // (OpenBarnyard's AddEventToCue).
    void Unk7F03E904(ASoundVoice *a_pVoice, ASoundCommand *a_pCommand);
    // Command handlers: stop the part (fn_7F03F9C4, through fn_7F03F9EC),
    // set its volume, its frequency, its position.
    // Frees a channel: stops every part of the voice whose channel has the
    // lowest FMOD priority (the whole voice when it has no parts) and
    // returns that channel.
    TINT Unk7F03F0AC();
    // Command type 0: play a sample on a new part (OpenBarnyard's
    // EventHandler_PlaySound); a track's last sample queues the track's
    // next one.
    void Unk7F03F370(ASoundCommand *a_pCommand);
    // Starts a stream once FMOD has opened it; 1 when it is done with
    // (started or failed), 0 while it is still opening.
    TINT Unk7F03EB58(ASoundStream *a_pStream, TINT a_iChannel);
    // Command type 1: start a streamed part.
    void Unk7F03F830(ASoundCommand *a_pCommand);
    void Unk7F03F9C4(ASoundCommand *a_pCommand);
    void Unk7F03F9EC(ASoundVoice *a_pVoice, ASoundVoicePart *a_pPart);
    void Unk7F03FA88(ASoundCommand *a_pCommand);
    void Unk7F03FB84(ASoundCommand *a_pCommand);
    void Unk7F03FC14(ASoundCommand *a_pCommand);

    // sdata2 constant used by the sequence sound restart; another unit owns it.
    static const TFLOAT ms_fVolume3 __asm__("lbl_80197C6C");
    static TINT ms_iUnk80195738 __asm__("lbl_80195738");
    // The "local" file system (OpenBarnyard's ms_pFileSystem).
    static class TFileSystem *ms_pFileSystem __asm__("lbl_80195734");

    // Load and free the TRB file whose "Main" symbol is
    // TUnk80195718::ms_pSingleton.
    void Unk7F04125C();
    void Unk7F041288();
    // Empties a group's voice list (a template copy, T2DList<ASoundVoice>'s).
    static void Unk7F041504(T2DList<ASoundVoice> *a_pList) __asm__("fn_7F041504");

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
    ASoundGroup m_aGroups[16];          // 0xA8C58
    TSoundIndexList m_oUnkA8E18;        // 0xA8E18, the free run-time sounds (0x293 to 0x2B2)
    T2ObjectPool<TSoundIndexList::Node, 0x2B3> m_oUnkA8E18Pool; // 0xA8E30, its nodes
    TINT m_iUnkAAEB0;                   // 0xAAEB0, the voice last handed out
    ASoundVoiceBufferList m_oCommandVoices; // 0xAAEB4, by first command's start time
    THPTimer m_oTimer;                  // 0xAAEBC
    TFLOAT m_fTime;                     // 0xAAECC, seconds since the last Reset
    CommandHandlers m_oHandlers;        // 0xAAED0
    TINT m_iUnkAAF10;                   // 0xAAF10, what Unk7F03DCB8 stores; 1 plays new channels silent
    TINT m_iUnkAAF14;                   // 0xAAF14 (1; OpenBarnyard's m_bUseMinHardwareChannels)
    TINT m_iUnkAAF18;                   // 0xAAF18 (32; m_iMinHWChannels)
    TINT m_iUnkAAF1C;                   // 0xAAF1C (32; m_iNumChannels)
    TINT m_iUnkAAF20;                   // 0xAAF20 (22050; m_iGlobalFrequency)
    TINT m_iMusicMode;                  // 0xAAF24
    TSoundExtra m_oUnkAAF28;            // 0xAAF28
    TGenericListener m_oListener;       // 0xAAF38
    TINT m_iUnkAAF4C;
    TINT m_iUnkAAF50;
    TINT m_iUnkAAF54;
    void *m_pUnkAAF58;                  // 0xAAF58, the sound buffer
};

#endif
