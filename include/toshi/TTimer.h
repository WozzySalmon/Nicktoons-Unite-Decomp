#ifndef TOSHI_TTIMER_H
#define TOSHI_TTIMER_H

#include "toshi/TTask.h"
#include "toshi/TEvent.h"

// A task that counts time and sends events through its emitter (0x40
// bytes). Not in the other Toshi games: only the class name is known (its
// TClass); the member names are made up from the code. The code is in
// src/toshi/TTimer.cpp.
class TTimer : public TTask {
    TDECLARE_CLASS();

public:
    // What OnUpdate sends: the mode, a count, a time to wait for and the
    // time so far.
    struct Event {
        Event(TINT a_eMode, TINT a_iCount, TFLOAT a_fTarget, TFLOAT a_fTime)
        {
            m_eMode = a_eMode;
            m_iCount = a_iCount;
            m_fTarget = a_fTarget;
            m_fTime = a_fTime;
        }

        TINT m_eMode;      // 0x0
        TINT m_iCount;     // 0x4
        TFLOAT m_fTarget;  // 0x8
        TFLOAT m_fTime;    // 0xC
    };

    TTimer();
    virtual ~TTimer();
    virtual TBOOL OnUpdate(TFLOAT a_fDeltaTime);
    virtual void OnDestroy();

    // Left out of the game by the linker (nothing calls them); only their
    // constants are left. Guessed from OnUpdate's modes.
    void StartEveryUpdate();
    void StartCount(TINT a_iCount);
    void StartTime(TFLOAT a_fTime);
    void StartEveryUpdate2();

    // Stops the timer and sets its time to 0. The name is unknown.
    void Unk7F296DD0() __asm__("fn_7F296DD0");

    TGenericEmitter m_oEmitter; // 0x20
    TINT m_eMode;               // 0x2C: 0 stopped, 1 every update, 2 after a count, 3 after a time, 4 every update
    TINT m_iMaxCount;           // 0x30
    TINT m_iCount;              // 0x34
    TFLOAT m_fTargetTime;       // 0x38
    TFLOAT m_fTime;             // 0x3C
};

#endif
