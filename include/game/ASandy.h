#ifndef GAME_ASANDY_H
#define GAME_ASANDY_H

#include "game/AFriendEntity.h"
#include "game/AHudElement.h"
#include "game/TUnk7F21B410.h"

// Placeholder for ASandy (0x310 bytes), whose unit is still the original's
// code. The TClass identifies the escort's owner; the function below is
// the owner's check for whether it is available for the escort.
class ASandy : public AFriendEntity {
public:
    static TClass ms_oClass;

    // Reads the character at +0xD0.
    TBOOL Unk7F0A95A0() __asm__("fn_7F0A95A0");

    ASandy(const TCHAR *a_szName) __asm__("fn_7F0A889C");
    virtual ~ASandy();

    virtual void Unk6(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3) __asm__("fn_7F0A96BC"); // slot 6
    virtual void Unk7F082B5C(TFLOAT a_fDeltaTime) __asm__("fn_7F0A8DD8"); // slot 11
    virtual void Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2) __asm__("fn_7F0A95CC"); // slot 43

    virtual TBOOL Unk145() __asm__("fn_7F0A9954"); // slot 145: returns TFALSE/TTRUE in r3
    virtual TBOOL Unk7F0A946C() __asm__("fn_7F0A946C"); // slot 150
    virtual void Unk7F0A9800() __asm__("fn_7F0A9800"); // slot 151
    virtual const TCHAR *Unk7F0A99A4() __asm__("fn_7F0A99A4"); // slot 152

    TUnk7F21B410 *m_pUnk2F0;     // 0x2F0
    TUINT8 m_aUnk2F4[0x14];       // 0x2F4..0x307
    TINT m_iUnk308;               // 0x308
    TUINT8 m_aUnk30C[0x4];        // 0x30C..0x30F
};

#endif
