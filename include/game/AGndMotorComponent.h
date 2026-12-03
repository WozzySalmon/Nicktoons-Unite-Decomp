#ifndef GAME_AGNDMOTORCOMPONENT_H
#define GAME_AGNDMOTORCOMPONENT_H

#include "game/AMotorComponent.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

// The motor component at AActor::m_pMotor, and the component the owner's
// list is searched for. Its constructor is fn_7F0B6684; the class's own code
// and TClass are in game/Unk7F0B6614.cpp. GCC's mangled name of ms_oClass is
// the original's _18AGndMotorComponent.ms_oClass.
class AGndMotorComponent : public AMotorComponent {
public:
    static TClass ms_oClass;

    // Slot 47 in AGndMotorComponent's real vtable (lbl_8005BEE8).
    virtual void Unk7F0BABB4() __asm__("fn_7F0BABB4");
    // Slot 48: stores !a_iUnk at 0x140 (ADanny's state 0x13 turns it on and off).
    virtual void Unk7F0BAC48(TINT a_iUnk) __asm__("fn_7F0BAC48");

    TUINT8 m_aUnk18[0x8C - 0x18]; // 0x18..0x8B
    TObject *m_pUnk8C;            // 0x8C: child checked by APlayerBehaviour
    TUINT8 m_aUnk90[0x16C - 0x90]; // 0x90..0x16B
    TINT m_iUnk16C;               // 0x16C: read by AWeaponQuarterBackGear
    TVector4 m_vUnk170;           // 0x170: read by AWeaponQuarterBackGear
    TUINT8 m_aUnk180[0x190 - 0x180];
};

#endif
