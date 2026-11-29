#ifndef GAME_TUNK80195D14_H
#define GAME_TUNK80195D14_H

#include "toshi/TInputDeviceController.h"

class APlayerEntity;

// The players and their controllers: the object in lbl_80195D14 (its unit
// is not decompiled yet). Only the members decompiled units use.
class TUnk80195D14 {
public:
    TBOOL Unk7F1C5B08(TInputDevice *a_pDevice) __asm__("fn_7F1C5B08");
    TBOOL Unk7F1C653C(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent) __asm__("fn_7F1C653C");

    TUINT32 m_uiUnk00;
    APlayerEntity *m_apPlayers[4]; // 0x4
    TINT m_aiControllers[4];       // 0x14

    static TUnk80195D14 *ms_pSingleton __asm__("lbl_80195D14");
};

#endif
