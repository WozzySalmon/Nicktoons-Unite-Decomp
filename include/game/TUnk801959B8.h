#ifndef GAME_TUNK801959B8_H
#define GAME_TUNK801959B8_H

#include "game/AHudElement.h"
#include "game/TUnkGUIElement.h"
#include "toshi/PPropertyReader.h"

class TUnk7F2AECAC;
class TUnk7F2AE5C0;
class TUnk7F20E260;

// The counter-HUD object that the pointer at 0x801959B8 (0x60 of the state
// in lbl_80195958) points to. Its functions
// are named after their addresses; ATriggerCounter's slot 43 calls them.
class TUnk801959B8 : public AHudElement {
public:
    TUnk801959B8();
    virtual ~TUnk801959B8();

    virtual TBOOL OnAttach();
    virtual void OnDetach();
    virtual TBOOL Show();
    virtual void Hide();
    virtual void Update(TFLOAT a_fDeltaTime);

    void Unk7F01AA38(TINT a_iValue);
    void Unk7F01AEE8();
    void Unk7F01A8DC(TINT a_iValue);
    void Unk7F01AB14(TINT a_iValue);
    void Unk7F01AB70(TFLOAT a_fDeltaTime);
    void Unk7F01AD98(void *a_pText);
    void Unk7F01B090();
    void Unk7F01B0E8(TFLOAT &a_rfX, TFLOAT &a_rfY);

    TINT m_iUnk18;                     // 0x18
    TUnk7F2AE5C0 *m_pUnk1C;           // 0x1C
    TUnk7F2AE5C0 *m_pUnk20;           // 0x20
    TUnk7F20E260 *m_pUnk24;           // 0x24
    TUnkGUIElement *m_pUnk28;          // 0x28
    TUnkGUIElement *m_pUnk2C;          // 0x2C
    TUINT8 m_aUnk30[0x4];              // 0x30
    TINT m_iUnk34;                     // 0x34
    TUnk7F2AECAC *m_pUnk38;            // 0x38
    TUINT8 m_aUnk3C[0x8];              // 0x3C
    TFLOAT m_fUnk44;                   // 0x44
    TFLOAT m_fUnk48;                   // 0x48
    TUINT8 m_aUnk4C[0x8];              // 0x4C
    TINT m_iUnk54;                     // 0x54
    TUINT8 m_aUnk58[0x4];              // 0x58
    TINT m_iUnk5C;                     // 0x5C
    TFLOAT m_fUnk60;                   // 0x60
    TUINT8 m_aUnk64[0x80];             // 0x64
    TINT m_iUnkE4;                     // 0xE4
    TFLOAT m_fUnkE8;                   // 0xE8
    TFLOAT m_fUnkEC;                   // 0xEC
    TINT m_iUnkF0;                     // 0xF0
};

#endif
