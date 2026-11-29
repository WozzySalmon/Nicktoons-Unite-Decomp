#ifndef GAME_ASHIELDDOOMSDAY_H
#define GAME_ASHIELDDOOMSDAY_H

#include "game/AShield.h"
#include "game/TUnk7F1F31EC.h"

// The Vlad shield: AShield with three small shield-impact effects at 0x150.
// Its main vtable is lbl_8009EAF0 and its TObject vtable lbl_8009EDB0.
class AShieldDoomsday : public AShield {
    TDECLARE_CLASS();

public:
    AShieldDoomsday(void *a_pUnk);
    virtual ~AShieldDoomsday(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11: fn_7F1F30B0
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14: fn_7F1F30DC
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pUnk2); // slot 33: fn_7F1F2FB8
    virtual void Unk7F1ECAC4(); // slot 81: fn_7F1F2E4C
    virtual void Unk7F1ECBF8(); // slot 82: fn_7F1F2F8C


    // Stand-in for an inline member removed by the original linker: only its
    // -1.0f constant, after the two functions' 1.0f constants, remains.
    TSTRIPPED TFLOAT UnkStrippedMinusOne();
};

// The shield's pooled name, passed to AShield's constructor.
extern TPString8 lbl_80197030 __asm__("lbl_80197030");
// The float (0.8f * -1.25f) added to an effect's height by slot 33.
extern const TFLOAT lbl_80198384;
extern const TFLOAT lbl_80198398;

#endif
