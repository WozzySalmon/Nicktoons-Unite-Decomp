#ifndef GAME_AMUSICMANAGER_H
#define GAME_AMUSICMANAGER_H

#include "toshi/Defines.h"
#include "toshi/T2SList.h"
#include "game/TStaticSingleton.h"

class AMusicManager;
class AMusicCommand;

// A music command in the manager's queue (a node of its singly linked
// lists): the next node at 0x0, the manager at 0x4 and the vtable at 0x8.
// Fades and plays run one after the other; Update returns TTRUE when the
// command is done.
class AMusicCommand : public T2GenericSList::Node {
public:
    virtual ~AMusicCommand() {}
    // Called when the command becomes the current one.
    virtual void Start() = 0;
    virtual TBOOL Update(TFLOAT a_fDeltaTime) = 0;
    // 0: play, 1: fade out and stop, 2: fade out and pause, 3: resume
    // with a fade in, 4: play a streamed track.
    virtual TINT GetType() = 0;
    virtual TINT GetTrack() { return -1; }

    AMusicManager *m_pManager; // 0x4
};

// Six ints at 0x2C of the manager (the extra values for the sound
// manager's music calls).
struct AMusicPosition {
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

// The manager at g_pMusicManagerView (0x48 bytes): it plays one music track at a
// time through the sound manager and runs a queue of fade commands.
class AMusicManager : public TStaticSingletonCleared<AMusicManager> {
public:
    AMusicManager();
    ~AMusicManager();

    void FadeOut(TFLOAT a_fUnk);
    // The first argument is the music id AMusicTrigger stores at +0xC.
    void Play(TINT a_iUnk, TFLOAT a_fUnk1, TFLOAT a_fUnk2);
    void Update(TFLOAT a_fDeltaTime);
    void SetPausedOverTime(TINT a_iUnk, TFLOAT a_fUnk);
    TINT IsPaused();
    void HoldCommands(TINT a_iUnk);
    // TTRUE when the track a_iTrack is the one playing (the front-end
    // screens test 0x2A, their music, before starting it).
    TBOOL IsTrackPlaying(TINT a_iTrack);
    // Stops the music.
    void Stop();
    // Stand-ins for two functions the original linker removed (their
    // constants are still in .rodata): UnkStripped0 queues a streamed
    // track (a AMusicStreamCommand) with a fade in of a_fDuration, and
    // UnkStripped1 queues one with a 30 second fade. They give the unit
    // the stream command's vtable and functions, a 0.0f before "Music"
    // and a 30.0f after it.
    void UnkStripped0(TINT a_iTrack, TINT a_iUnk10, TINT a_iUnk1C, TFLOAT a_fDuration) TSTRIPPED;
    void UnkStripped1(TINT a_iTrack, TINT a_iUnk10, TINT a_iUnk1C) TSTRIPPED;

    // Queues a command (on the second list while the queue is held).
    void QueueCommand(AMusicCommand *a_pCommand);
    // Deletes every queued command and the current one.
    void DeleteCommands();
    // Stops the sound.
    void StopTrack();
    // Starts track a_iTrack.
    void StartTrack(TINT a_iTrack);
    // The "Music" group's volume (the manager isn't used).
    TFLOAT GetMusicVolume();
    // Sets the sound's volume to a_fVolume times the group's.
    void SetTrackVolume(TFLOAT a_fVolume);
    // Same as IsPlaying (nothing uses the result).
    void CheckPlaying();
    // TTRUE while a sound is playing.
    TBOOL IsPlaying();
    void SetPaused(TINT a_iPause);
    void PlayStreamed(TINT a_iTrack, TINT a_iUnk1, TINT a_iUnk2);

    // TTRUE while the list at 0x24 holds something or 0x1C is set; the
    // front end updates the manager until it is not.
    TBOOL IsBusy() const { return !m_oCommands.IsEmpty() || m_pCommand != TNULL; }

    static AMusicManager *ms_pSingleton __asm__("_13AMusicManager.ms_pSingleton");
    // As TSingleton<T>'s (ASSeqState::OnUpdate tests it against TTRUE).
    static TBOOL IsSingletonCreated() { return ms_pSingleton != TNULL; }

    TINT m_iVoice;                   // 0x4, the sound
    TINT m_iTrack;                   // 0x8, the track
    TINT m_iNextTrack;
    TFLOAT m_fGapTime;
    TFLOAT m_fMaxGap;
    TINT m_iState;                  // 0x18, 0: nothing, 1: playing, 2: waiting, 3: paused
    AMusicCommand *m_pCommand;  // 0x1C, the current command
    TINT m_iHeld;                  // 0x20, 1 while the queue is held
    T2SList<AMusicCommand> m_oCommands; // 0x24
    T2SList<AMusicCommand> m_oHeldCommands; // 0x28, commands queued while held
    AMusicPosition m_oUnk2C;    // 0x2C
    TINT m_iPlaysNext;                  // 0x44
};

#endif
