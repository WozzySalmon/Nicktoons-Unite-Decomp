#ifndef GAME_AJIMMY_H
#define GAME_AJIMMY_H

#include "game/APlayerEntity.h"

class AWeapon;
class AWeaponQuarterBackGear;
// Jimmy's player entity (0x570 bytes), in game/AJimmy.cpp. Its main vtable is
// _vt.6AJimmy (APlayerEntity's with the overrides in the unit); its TObject
// vtable is _vt.6AJimmy.7TObject. Only the functions other units call are declared.
class AJimmy : public APlayerEntity {
    TDECLARE_CLASS();

public:
    // The quarter-back-smash switch tests an object against this class
    // (fn_7F1580A4); APlayerEntity's own ms_oClass is a different one.

    AJimmy() __asm__("fn_7F095C78"); // not written yet
    virtual ~AJimmy();
    void Unk7F099AB4(TINT a_iUnk) __asm__("fn_7F099AB4");

    void Unk7F098768(); // internal helper (fn_7F098768)

    // Overrides (slot numbers from vtdiff against APlayerEntity).
    virtual void Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut); // slot 33
    virtual TFLOAT Unk7F082CE0(); // slot 36
    virtual void Unk7F079990(TFLOAT a_fDeltaTime); // slot 131
    virtual TFLOAT Unk158(); // slot 158
    virtual void Unk7F0A7654(); // slot 159
    virtual const TCHAR *Unk195(); // slot 195

    TUINT8 m_aUnk540[0x548 - 0x540]; // 0x540..0x547
    // Jimmy's other weapons (the destructor deletes them).
    AWeapon *m_pUnk548;                // 0x548
    AWeapon *m_pUnk54C;                // 0x54C
    AWeapon *m_pUnk550;                // 0x550
    AWeaponQuarterBackGear *m_pUnk554; // 0x554
    TUINT8 m_aUnk558[0x570 - 0x558];   // 0x558..0x56F
};

#endif
