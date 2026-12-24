#ifndef GAME_ASHIELDTURNINGEFFECT_H
#define GAME_ASHIELDTURNINGEFFECT_H

#include "toshi/Defines.h"
#include "toshi/TRef.h"
#include "toshi/TVector4.h"
#include "game/AModelInstance.h"

// One of the three 0x10-byte objects a shield keeps at 0x180. The class is
// named after AShieldTurningEffect::Start, a member function (it reads the object's fields
// before it writes any, so it is not a constructor); the unit that owns these
// functions is game/AShieldTurningEffect.cpp (no class registration). AShieldTurningEffect::Start
// does not read its vector argument, but all three callers pass one.
class AShieldTurningEffect {
public:
    AShieldTurningEffect();
    void Start(const TVector4 &a_rcVec);
    void Stop();
    void SetPosition(const TVector4 &a_rcVec);
    ~AShieldTurningEffect(); // fn_7F1EE5F0
    void SetPhase(TINT a_iUnk);
    void Update(TFLOAT a_fUnk);

    // The glow's ring model.
    TRef<AModelInstance> m_refModel; // 0x0
    TUINT m_uiAxisPair;                  // 0x4: which of the three axis pairs (0 to 2)
    TINT m_iSecondOfPair;                    // 0x8: which of the pair (0 or 1)
    TFLOAT m_fTurnTime;                  // 0xC: the time into the turn

    // A function the linker removed; its empty string is left in .rodata
    // before the direction table (defined in game/AShieldTurningEffect.cpp).
    static TSTRIPPED const TCHAR *UnkStripped();
    // The six axis directions the glow is turned to (+X -X, -Y +Y, +Z -Z).
    static const TFLOAT ms_aafDirections[3][2][4];

private:
    // fn_7F1EE820: turns the model to the next direction of the pair.
    void TurnToNextDirection();
    // fn_7F1EE8F8: the model's transparency from the time.
    TFLOAT GetOpacity();
};

#endif
