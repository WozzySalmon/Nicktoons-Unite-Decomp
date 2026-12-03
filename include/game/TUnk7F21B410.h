#ifndef GAME_TUNK7F21B410_H
#define GAME_TUNK7F21B410_H

#include "toshi/Defines.h"
#include "game/TUnkGUIElement.h"

// The "LocationIcon" object created by fn_7F21B410 and stored in characters
// at +0x2F0: a picture that follows its owner on the screen (code in
// game/Unk7F21863C.cpp). GCC puts its vtable pointer after the 0x48 bytes
// of the base's data. APatrick and ASandy clear the flag at 0x6C.
class ANTWorldEntity;
class TUnk7F2AE338;
class TUnk7F2AE5C0;

class TUnk7F21B410 : public TUnkGUIElement {
public:
    TUnk7F21B410(ANTWorldEntity *a_pOwner, const TCHAR *a_szName) __asm__("fn_7F21B410");
    virtual ~TUnk7F21B410();
    // Slot 1 (fn_7F21B884): shows or hides the icon and moves it.
    virtual void Tick(TFLOAT a_fDeltaTime) __asm__("fn_7F21B884");
    // Slot 3 (fn_7F21BEB8): draws the children.
    virtual void Render() __asm__("fn_7F21BEB8");

    // Sets the colour of the frame (fn_7F21BED8).
    void Unk7F21BED8(TINT a_iUnk) __asm__("fn_7F21BED8");
    void Unk7F21B710(TFLOAT a_fAngle) __asm__("fn_7F21B710");
    // Shows both pictures and places the icon at the screen's edge (fn_7F21B964).
    void Unk7F21BBC0(TFLOAT a_fDeltaTime) __asm__("fn_7F21BBC0");
    void Unk7F21B964(TFLOAT a_fDeltaTime) __asm__("fn_7F21B964");
    void Unk7F21BC04(TFLOAT a_fDeltaTime) __asm__("fn_7F21BC04");

    TUnk7F2AE338 *m_pFrame;   // 0x4C
    TUnk7F2AE5C0 *m_pIcon;    // 0x50
    TFLOAT m_fUnk54;          // 0x54
    TFLOAT m_fUnk58;          // 0x58
    ANTWorldEntity *m_pOwner; // 0x5C
    TFLOAT m_fUnk60;          // 0x60
    TFLOAT m_fUnk64;          // 0x64
    TFLOAT m_fUnk68;          // 0x68
    TINT m_iUnk6C;            // 0x6C
};

#endif
