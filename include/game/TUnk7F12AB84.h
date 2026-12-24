#ifndef GAME_TUNK7F12AB84_H
#define GAME_TUNK7F12AB84_H

#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TStack.h"
#include "game/TUnk7F129738.h"

// The stack of spare DoodleBob state objects (0x70 bytes), a singleton the
// projectile and weapon share (TSingleton's constructor sets the pointer
// before the vtable, its destructor clears it after the body). Its vtable
// pointer is at 0x6C; slot 1 is the deleting destructor (fn_7F12ABCC).
// The stack of spare objects at manager + 8 (24 entries; the unit holds
// its Push and Pop).
typedef TStack<TUnk7F129738 *, 24> TUnk7F12AD64List;

class TUnk7F12AB84 : public TSingleton<TUnk7F12AB84> {
public:
    TUINT32 m_uiUnk04;      // 0x4 (the empty TSingleton base takes 0x0..0x3)
    TUnk7F12AD64List m_oList; // 0x8..0x67: the stack's top and 24 entries

    TUnk7F12AB84();
    virtual ~TUnk7F12AB84(); // the deleting destructor (fn_7F12ABCC)

    void CreateDoodles();
    void DestroyDoodles();
    TUnk7F129738 *TakeDoodle();
    void ReturnDoodle(TUnk7F129738 *a_pObj);

};

#endif
