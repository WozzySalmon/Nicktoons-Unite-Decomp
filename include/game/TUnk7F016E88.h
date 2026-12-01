#ifndef GAME_TUNK7F016E88_H
#define GAME_TUNK7F016E88_H

#include "game/ALetterBoxHudElement.h"
#include "toshi/Defines.h"
#include "game/TUnk7F20DA24.h"

// The class built by fn_7F016E88 (unit game/Unk7F016E88.cpp). It has
// AHudElement's first five slots and twelve more; only what this unit
// inherits and the members its children use are declared here.
class TUnk7F016E88 : public AHudElement {
public:
    TUnk7F016E88(void *a_pUnk) __asm__("fn_7F016E88");
    virtual ~TUnk7F016E88();
    void Unk7F018998(TUnk24 a_oRecord) __asm__("fn_7F018998");

    virtual TBOOL OnAttach() __asm__("fn_7F016F84");                   // slot 6
    virtual void OnDetach() __asm__("fn_7F017338");                    // slot 7
    virtual TBOOL Show() __asm__("fn_7F0173F8");                       // slot 8
    virtual void Hide() __asm__("fn_7F017418");                        // slot 9
    virtual void Update(TFLOAT a_fDeltaTime) __asm__("fn_7F0175A8");   // slot 10
    virtual void Unk7F017438(TINT a_iUnk) __asm__("fn_7F017438");      // slot 12
    virtual void *Unk7F019BCC() __asm__("fn_7F019BCC");                      // slot 13
    virtual void Unk14() __asm__("fn_7F0177E0");                       // slot 14
    virtual void Unk15() __asm__("fn_7F016F5C");                       // slot 15
    virtual void Unk16() __asm__("fn_7F016F70");                       // slot 16
    virtual void Unk17() __asm__("fn_7F017868");                       // slot 17

    TUINT8 m_aUnk18[0x8];  // 0x18..0x1F
    TUnk7F20DA24 *m_pUnk20; // 0x20: ASandy sets its colours and offset
    TUINT8 m_aUnk24[0x84]; // 0x24..0xA7
    TUnk24 m_oUnkA8;       // 0xA8: the record copied by the boss walk-bars
};


#endif
