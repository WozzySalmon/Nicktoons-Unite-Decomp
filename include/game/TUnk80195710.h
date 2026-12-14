#ifndef GAME_TUNK80195710_H
#define GAME_TUNK80195710_H

#include "toshi/Defines.h"
#include "toshi/T2SList.h"
#include "game/TUnkSingletonBase.h"

class TUnk80195710;
class TUnk80195710Command;

// A music command in the manager's queue (a node of its singly linked
// lists): the next node at 0x0, the manager at 0x4 and the vtable at 0x8.
// Fades and plays run one after the other; Update returns TTRUE when the
// command is done.
class TUnk80195710Command : public T2GenericSList::Node {
public:
    virtual ~TUnk80195710Command() {}
    // Called when the command becomes the current one.
    virtual void Start() = 0;
    virtual TBOOL Update(TFLOAT a_fDeltaTime) = 0;
    // 0: play, 1: fade out and stop, 2: fade out and pause, 3: resume
    // with a fade in, 4: play a streamed track.
    virtual TINT GetType() = 0;
    virtual TINT GetTrack() { return -1; }

    TUnk80195710 *m_pManager; // 0x4
};

// Six ints at 0x2C of the manager (the extra values for the sound
// manager's music calls).
struct TUnk80195710Params {
    void Reset()
    {
        m_iUnk0 = -1;
        m_iUnk4 = -1;
        m_iUnk8 = -2;
        m_iUnkC = -1;
        m_iUnk10 = -1;
        m_iUnk14 = 1;
    }
    TINT m_iUnk0;
    TINT m_iUnk4;
    TINT m_iUnk8;
    TINT m_iUnkC;
    TINT m_iUnk10;
    TINT m_iUnk14;
};

// The manager at lbl_80195710 (0x48 bytes): it plays one music track at a
// time through the sound manager and runs a queue of fade commands.
class TUnk80195710 : public TUnkSingletonBaseD<TUnk80195710> {
public:
    TUnk80195710() __asm__("fn_7F039DC4");
    ~TUnk80195710();

    void Unk7F03A2AC(TFLOAT a_fUnk);
    // The first argument is the music id AMusicTrigger stores at +0xC.
    void Unk7F03A21C(TINT a_iUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2);
    void Update(TFLOAT a_fDeltaTime);
    void Unk7F03A324(TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F03A324");
    TINT Unk7F03A3F4();
    void Unk7F03A078(TINT a_iUnk);
    // TTRUE when the track a_iTrack is the one playing (the front-end
    // screens test 0x2A, their music, before starting it).
    TBOOL Unk7F03A6AC(TINT a_iTrack);
    // Stops the music.
    void Unk7F03A780();
    // Stand-ins for two functions the original linker removed (their
    // constants are still in .rodata): UnkStripped0 queues a streamed
    // track (a TUnk80195710Stream) with a fade in of a_fDuration, and
    // UnkStripped1 queues one with a 30 second fade. They give the unit
    // the stream command's vtable and functions, a 0.0f before "Music"
    // and a 30.0f after it.
    void UnkStripped0(TINT a_iTrack, TINT a_iUnk10, TINT a_iUnk1C, TFLOAT a_fDuration) TSTRIPPED;
    void UnkStripped1(TINT a_iTrack, TINT a_iUnk10, TINT a_iUnk1C) TSTRIPPED;

    // Queues a command (on the second list while the queue is held).
    void Unk7F03A0F8(TUnk80195710Command *a_pCommand);
    // Deletes every queued command and the current one.
    void Unk7F03A134();
    // Stops the sound.
    void Unk7F03A444();
    // Starts track a_iTrack.
    void Unk7F03A490(TINT a_iTrack);
    // The "Music" group's volume (the manager isn't used).
    TFLOAT Unk7F03A4D8();
    // Sets the sound's volume to a_fVolume times the group's.
    void Unk7F03A568(TFLOAT a_fVolume);
    // Same as Unk7F03A5E8 (nothing uses the result).
    void Unk7F03A5C8();
    // TTRUE while a sound is playing.
    TBOOL Unk7F03A5E8();
    void Unk7F03A600(TINT a_iPause);
    void Unk7F03A65C(TINT a_iTrack, TINT a_iUnk1, TINT a_iUnk2);

    // TTRUE while the list at 0x24 holds something or 0x1C is set; the
    // front end updates the manager until it is not.
    TBOOL IsBusy() const { return !m_oUnk24.IsEmpty() || m_pUnk1C != TNULL; }

    static TUnk80195710 *ms_pSingleton __asm__("lbl_80195710");
    // As TSingleton<T>'s (ASSeqState::OnUpdate tests it against TTRUE).
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }

    TINT m_iUnk4;                   // 0x4, the sound
    TINT m_iUnk8;                   // 0x8, the track
    TINT m_iUnkC;
    TFLOAT m_fUnk10;
    TFLOAT m_fUnk14;
    TINT m_iUnk18;                  // 0x18, 0: nothing, 1: playing, 2: waiting, 3: paused
    TUnk80195710Command *m_pUnk1C;  // 0x1C, the current command
    TINT m_iUnk20;                  // 0x20, 1 while the queue is held
    T2SList<TUnk80195710Command> m_oUnk24; // 0x24
    T2SList<TUnk80195710Command> m_oUnk28; // 0x28, commands queued while held
    TUnk80195710Params m_oUnk2C;    // 0x2C
    TINT m_iUnk44;                  // 0x44
};

#endif
