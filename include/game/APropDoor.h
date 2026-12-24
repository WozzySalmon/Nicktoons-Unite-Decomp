#ifndef GAME_APROPDOOR_H
#define GAME_APROPDOOR_H

#include "game/AWorldPropAnimated.h"

class TUnk7F022F6C;

// A door (0x1A0 bytes). Its unit is game/APropDoor.cpp. Its main vtable is
// lbl_8007A940: the slots below are the ones whose function differs from
// AWorldPropAnimated's (tools/vtdecl.py); slot 43 is pure. lbl_8007A920 is
// its table for ATriggerUtil (the destructor and slot 34's function).
class APropDoor : public AWorldPropAnimated {
    TDECLARE_CLASS();

public:
    APropDoor();
    virtual ~APropDoor(); // slot 1

    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime); // slot 11
    virtual void Unk7F083FF4(const TMatrix44 &a_rcTransform); // slot 12
    virtual void Unk7F084118(const TVector4 &a_rcPosition); // slot 14
    virtual void Unk7F0828CC(class AEntityParams *a_pProperties); // slot 34
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2) = 0; // slot 43: pure in APropDoor
    virtual void Unk7F082B04(const TVector4 &a_rcColour); // slot 66

    void Unk7F13F93C();
    void Unk7F13F9B4();
    void Unk7F13FA20();
    void Unk7F13FA54(const TPString8 &a_rName); // fn_7F1404B4 passes a pooled string
    void Unk7F13FB1C();
    void Unk7F13FE44();
    TFLOAT UnkStripped1() TSTRIPPED;
    TFLOAT UnkStripped2() TSTRIPPED;

    TINT m_iUnk170;                         // 0x170: the trigger's state in APropDoorTrigger
    TINT m_iUnk174;                         // 0x174
    TINT m_iUnk178;                         // 0x178
    TUINT8 m_aUnk17C[4];                    // 0x17C..0x17F
    TFLOAT m_fUnk180;                       // 0x180: the time left to close
    TINT m_iUnk184;                         // 0x184: the close timer is running
    TBOOL m_bUnk188;                        // 0x188: read by "StayOpen"
    TUnk7F022F6C *m_pUnk18C;                // 0x18C: the "open" named animation
    TUnk7F022F6C *m_pUnk190;                // 0x190: the "close" named animation
    class TUnk7F02496C *m_pUnk194;          // 0x194: the animation being played
    TUINT8 m_aUnk198[0x1A0 - 0x198];        // 0x198..0x19F
};

#endif
