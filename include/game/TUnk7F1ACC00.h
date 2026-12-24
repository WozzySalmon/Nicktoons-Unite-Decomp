#ifndef GAME_TUNK7F1ACC00_H
#define GAME_TUNK7F1ACC00_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// A 0x40-byte trajectory/planner helper whose unit (game/Unk7F1ACA78.cpp) is
// still the original's code. The functions here are the ones the crocker
// projectiles call; the class keeps their addresses as names.
class TUnk7F1ACC00 {
public:
    TUnk7F1ACC00();
    // Sets up and then plans the flight (fn_7F1ACCA8).
    TUnk7F1ACC00(TVector4 &a_rOut, const TVector4 &a_rStart, const TVector4 &a_rEnd, TFLOAT a_fValue);
    ~TUnk7F1ACC00(); // fn_7F1ACD68

    // Advances the time and tells whether the flight is still going.
    TBOOL Unk7F1ACF14(TFLOAT a_fDeltaTime);
    void Unk7F1ACF3C(TVector4 &a_rOut, TFLOAT a_fValue);
    // Plans the flight (OpenToshi's AAIJumpTrajectory::Create, which is void).
    // Declared with a return value, though the function sets none: after the
    // call the scheduler treats r3 as written (AGndMotorComponent's
    // fn_7F0B9AEC matches only with it).
    TBOOL Unk7F1ACD90(TVector4 &a_rOut, const TVector4 &a_rStart, const TVector4 &a_rEnd, TFLOAT a_fValue);

    // Whether the time is past the end (Unk7F1ACF14's result negated, as
    // AProjectileCrockerToyBlast tests it after its ray cast).
    TBOOL IsFinished() const { return m_fUnk30 > m_fUnk34; }
    // OpenToshi's AAIJumpTrajectory::GetTime and GetTotalTime.
    TFLOAT GetTime() const { return m_fUnk30; }
    TFLOAT GetTotalTime() const { return m_fUnk34; }
    // 0x38 scales the time step (Unk7F1ACF14: time += step * 0x38), as
    // OpenToshi's m_fTimeScale. AMiniFleabot sets it through the planner.
    void SetTimeScale(TFLOAT a_fTimeScale) { m_fUnk38 = a_fTimeScale; }

    // OpenToshi's.
    TBOOL IsActive() const { return m_iUnk3C; }
    // Ends the flight without the test below (AMiniFleabot's landing; the
    // name is a guess).
    void Cancel() { m_iUnk3C = 0; }
    // Ends the flight (AGndMotorComponent's walk).
    void Stop()
    {
        if (m_iUnk3C != 0)
            m_iUnk3C = 0;
    }

    TVector4 m_vUnk00; // 0x00
    TVector4 m_vUnk10; // 0x10
    TVector4 m_vUnk20; // 0x20
    TFLOAT m_fUnk30;   // 0x30
    TFLOAT m_fUnk34;   // 0x34
    TFLOAT m_fUnk38;   // 0x38
    TINT m_iUnk3C;     // 0x3C
};

#endif
