#ifndef GAME_ASHIELDDOOMSDAY_H
#define GAME_ASHIELDDOOMSDAY_H

#include "game/AShield.h"
#include "game/ADoomsdayShieldEffect.h"

// The Vlad shield: AShield with three small shield-impact effects at 0x150.
// Its main vtable is lbl_8009EAF0 and its TObject vtable lbl_8009EDB0.
class AShieldDoomsday : public AShield {
    TDECLARE_CLASS();

public:
    AShieldDoomsday(void *a_pUnk);
    virtual ~AShieldDoomsday(); // slot 1

    virtual void Tick(TFLOAT a_fDeltaTime); // slot 11: fn_7F1F30B0
    virtual void SetPosition(const TVector4 &a_rcPosition); // slot 14: fn_7F1F30DC
    virtual void HandleMessage(void *a_pUnk, TINT a_iUnk, TVector4 *a_pUnk2); // slot 33: fn_7F1F2FB8
    virtual void Raise(); // slot 81: fn_7F1F2E4C
    virtual void Lower(); // slot 82: fn_7F1F2F8C


    // Stand-in for an inline member removed by the original linker: only its
    // -1.0f constant, after the two functions' 1.0f constants, remains.
    TSTRIPPED TFLOAT UnkStrippedMinusOne();
};

// The shield's pooled name, passed to AShield's constructor.
extern TPString8 g_strFxVladshield __asm__("g_strFxVladshield");
// The float (0.8f * -1.25f) added to an effect's height by slot 33.
extern const TFLOAT g_fShieldHeight __asm__("_20APropShieldGenerator.ms_fShieldHeight");
extern const TFLOAT g_fShieldRaisedOpacity;

#endif
