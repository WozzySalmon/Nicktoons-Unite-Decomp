#ifndef GAME_AJELLYFISH_H
#define GAME_AJELLYFISH_H

#include "game/APropPlatform.h"
#include "game/AJellyFishSchedule.h"
#include "game/AEntityParams.h"

class ANTWorldEntity;
class TPString8Static;
class TUnk7F129738;

// A jellyfish (0x280 bytes, aligned to 16): a platform prop that swims
// between the entries of a table at 0x230. Its main vtable is
// lbl_800635B0, its TObject vtable lbl_800638D8 and the
// ATriggerUtil one lbl_80063590. The code is in src/game/AJellyFish.cpp.
class AJellyFish : public APropPlatform {
    TDECLARE_CLASS();

public:
    AJellyFish();
    virtual ~AJellyFish(); // slot 1

    // The non-virtual helpers keep their addresses' names.
    void Unk7F0D4058(TINT a_iUnk);
    void Unk7F0D3F80();
    TBOOL Unk7F0D4A00(const class TPString8 &a_rName);
    TINT Unk7F0D4B14();
    void Unk7F0D4D1C(TINT a_iUnk);
    void Unk7F0D505C(TUnk7F129738 *a_pUnk);

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F084810(TINT a_iUnk1, TFLOAT a_fUnk); // slot 25
    virtual void Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3); // slot 32
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual void Unk7F0828CC(class AEntityParams *a_pProperties); // slot 34
    virtual void Unk7F15092C(ANTWorldEntity *a_pEntity); // slot 89
    virtual void Unk7F0D3BCC(); // slot 90
    virtual TObject *Unk7F0D3C04(); // slot 91
    virtual void Unk7F0D3C78(); // slot 92
    virtual void Unk7F0D3D58(); // slot 93
    virtual void Unk7F0D3CE8(); // slot 94
    virtual void Unk7F0D4E44(TUnk7F129738 *a_pUnk); // slot 95
    virtual void Unk7F0D4780(const TVector4 &a_rFrom, const TVector4 &a_rTo, TVector4 &a_rOut); // slot 96
    virtual void Unk7F0D4604(TFLOAT a_fDeltaTime); // slot 97
    virtual void Unk7F0D48F4(TINT a_iUnk); // slot 98
    virtual void Unk7F0D4A50(TFLOAT a_fDeltaTime); // slot 99

    TUnk7F129738 *m_pUnk260;   // 0x260: the DoodleBob state being used, TNULL when none
    TINT m_iUnk264;            // 0x264: the jellyfish's state (0..5)
    TINT m_iUnk268;            // 0x268: the current waypoint, -1 when none
    class APropTramp *m_pTramp; // 0x26C
    TUINT8 m_aUnk270[0x10];     // 0x270..0x27F: alignment padding
};

#endif
