#ifndef GAME_TUNK80195960_H
#define GAME_TUNK80195960_H

#include "game/ANTWorldEntityAnimated.h"
#include "game/TUnk7F06FAC0.h"
#include "toshi/TPString8.h"
#include "toshi/TVector2.h"

class TUnk7F01F518;
class ACamera;
class AAnimatableObject;

// The camera controller whose pointer is at lbl_80195960 (ASBL1SandyEscortState
// calls it the state controller). It is an animated world entity: its
// constructor (fn_7F06FB78) starts with ANTWorldEntityAnimated's, and its code
// is in game/Unk7F06FAC0.cpp. It follows the players with the game camera
// (m_pUnk164) in one of five modes (m_iUnk160). Functions keep their
// addresses' names.
class TUnk80195960 : public ANTWorldEntityAnimated {
public:
    TINT Unk7F073118(const TPString8 &a_rName) __asm__("fn_7F073118");
    TFLOAT Unk7F0736D4(const TPString8 &a_rName) __asm__("fn_7F0736D4");
    TBOOL Unk7F073500(const TPString8 &a_rName) __asm__("fn_7F073500");
    void Unk7F070FF4(TINT a_iUnk) __asm__("fn_7F070FF4");
    void Unk7F071F60(TINT a_iValue, TFLOAT a_f1, TFLOAT a_f2) __asm__("fn_7F071F60");
    void Unk7F071614(const class TVector2 &a_rAxes) __asm__("fn_7F071614");
    void Unk7F2AC424(TFLOAT a_fDeltaTime) __asm__("fn_7F2AC424");
    // The address of m_vUnk1A0.
    const TVector4 *Unk7F0729A4() __asm__("fn_7F0729A4");
    TFLOAT Unk7F07293C() __asm__("fn_7F07293C");

    // Not called outside the unit.
    void Unk7F070878() __asm__("fn_7F070878");
    void Unk7F070F60(ACamera *a_pCamera) __asm__("fn_7F070F60");
    void Unk7F0710C4(TINT a_iUnk) __asm__("fn_7F0710C4");
    void Unk7F0710F4(TFLOAT a_fValue) __asm__("fn_7F0710F4");
    void Unk7F07123C(TFLOAT a_fValue) __asm__("fn_7F07123C");
    void Unk7F071384(TFLOAT a_fValue) __asm__("fn_7F071384");
    void Unk7F0714CC(TFLOAT a_fValue) __asm__("fn_7F0714CC");
    void Unk7F071634(TFLOAT a_fValue) __asm__("fn_7F071634");
    void Unk7F071664(TFLOAT a_fValue) __asm__("fn_7F071664");
    TFLOAT Unk7F07300C() __asm__("fn_7F07300C");
    TFLOAT Unk7F073074() __asm__("fn_7F073074");
    const TVector4 *Unk7F073004() __asm__("fn_7F073004");
    // Slot 129 of the vtable: the camera's position with w 1.
    TVector4 Unk7F072AA4() __asm__("fn_7F072AA4");
    // Empty slots 130..132 of the vtable.
    void Unk7F071974() __asm__("fn_7F071974");
    void Unk7F07196C() __asm__("fn_7F07196C");
    void Unk7F071970() __asm__("fn_7F071970");
    static TBOOL Unk7F07186C(void *a_pOwner, void *a_pSender, void *a_pData) __asm__("fn_7F07186C");
    TBOOL Unk7F07188C(void *a_pSender, void *a_pData) __asm__("fn_7F07188C");
    void Unk7F0730D4(const TVector4 &a_rcVec) __asm__("fn_7F0730D4");
    void Unk7F073968(TINT a_iDirection, TFLOAT a_fDeltaTime, TFLOAT a_fDistance) __asm__("fn_7F073968");

    TUINT8 m_aUnk150[0x160 - 0x150];
    TINT m_iUnk160; // 0x160: the mode (0 to 4)
    TUnk7F01F518 *m_pUnk164; // 0x164: the camera (ACamera)
    TINT m_iUnk168; // 0x168
    TINT m_iUnk16C; // 0x16C
    TINT m_iUnk170; // 0x170
    TINT m_iUnk174; // 0x174
    TINT m_iUnk178; // 0x178: APropPlayerTeleport sets this when it teleports
    TUINT8 m_aUnk17C[0x190 - 0x17C]; // 0x17C..0x18F
    TVector4 m_vUnk190; // 0x190
    TVector4 m_vUnk1A0; // 0x1A0: the position ADeathZone measures respawn points from (fn_7F15EED4)
    TVector2 m_vUnk1B0; // 0x1B0
    TINT m_iUnk1B8; // 0x1B8
    ANTWorldEntity *m_pUnk1BC; // 0x1BC
    TUINT8 m_aUnk1C0[0x1E0 - 0x1C0];
    TUnk7F06FAC0 m_aUnk1E0[10]; // 0x1E0: shakes
    TINT m_iUnk3C0; // 0x3C0: how many of m_aUnk1E0 are in use
    TUINT8 m_aUnk3C4[0x3F0 - 0x3C4];
    TVector4 m_aUnk3F0[8]; // 0x3F0
    TINT m_iUnk470; // 0x470: how many of m_aUnk3F0 are in use
    TUINT8 m_aUnk474[0x514 - 0x474];
    TINT m_iUnk514; // 0x514
    TINT m_iUnk518; // 0x518
    AAnimatableObject *m_pUnk51C; // 0x51C
    TINT m_iUnk520; // 0x520
    TFLOAT m_fUnk524; // 0x524
    TUINT8 m_aUnk528[0x54C - 0x528];
    TFLOAT m_fUnk54C; // 0x54C
    TUINT8 m_aUnk550[0x560 - 0x550];

    static TUnk80195960 *ms_pSingleton __asm__("lbl_80195960");
};

#endif
