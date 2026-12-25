#ifndef GAME_AAIJUMPTRAJECTORY_H
#define GAME_AAIJUMPTRAJECTORY_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

// A 0x40-byte trajectory/planner helper whose unit (game/AAIJumpTrajectory.cpp) is
// still the original's code. The functions here are the ones the crocker
// projectiles call; the class keeps their addresses as names.
class AAIJumpTrajectory {
public:
    AAIJumpTrajectory();
    // Sets up and then plans the flight (fn_7F1ACCA8).
    AAIJumpTrajectory(TVector4 &a_rOut, const TVector4 &a_rStart, const TVector4 &a_rEnd, TFLOAT a_fValue);
    ~AAIJumpTrajectory(); // fn_7F1ACD68

    // Advances the time and tells whether the flight is still going.
    TBOOL Update(TFLOAT a_fDeltaTime);
    void GetPosition(TVector4 &a_rOut, TFLOAT a_fValue);
    // Plans the flight (OpenToshi's AAIJumpTrajectory::Create).
    void Create(TVector4 &a_rOut, const TVector4 &a_rStart, const TVector4 &a_rEnd, TFLOAT a_fValue);

    // Whether the time is past the end (Update's result negated, as
    // AProjectileCrockerToyBlast tests it after its ray cast).
    TBOOL IsFinished() const { return m_fTime > m_fDuration; }
    // OpenToshi's AAIJumpTrajectory::GetTime and GetTotalTime.
    TFLOAT GetTime() const { return m_fTime; }
    TFLOAT GetTotalTime() const { return m_fDuration; }
    // 0x38 scales the time step (Update: time += step * 0x38), as
    // OpenToshi's m_fTimeScale. AMiniFleabot sets it through the planner.
    void SetTimeScale(TFLOAT a_fTimeScale) { m_fTimeScale = a_fTimeScale; }

    // OpenToshi's.
    TBOOL IsActive() const { return m_iActive; }
    // Ends the flight without the test below (AMiniFleabot's landing; the
    // name is a guess).
    void Cancel() { m_iActive = 0; }
    // Ends the flight (AGndMotorComponent's walk).
    void Stop()
    {
        if (m_iActive != 0)
            m_iActive = 0;
    }

    TVector4 m_vHalfGravity; // 0x00
    TVector4 m_vStartVelocity; // 0x10
    TVector4 m_vStart; // 0x20
    TFLOAT m_fTime;   // 0x30
    TFLOAT m_fDuration;   // 0x34
    TFLOAT m_fTimeScale;   // 0x38
    TINT m_iActive;     // 0x3C
};

#endif
