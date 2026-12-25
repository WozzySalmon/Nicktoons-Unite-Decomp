#ifndef GAME_ADOODLEBOBPOOL_H
#define GAME_ADOODLEBOBPOOL_H

#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TStack.h"
#include "game/ADoodleLure.h"

// The stack of spare DoodleBob state objects (0x70 bytes), a singleton the
// projectile and weapon share (TSingleton's constructor sets the pointer
// before the vtable, its destructor clears it after the body). Its vtable
// pointer is at 0x6C; slot 1 is the deleting destructor (ADoodleBobPool::~ADoodleBobPool).
// The stack of spare objects at manager + 8 (24 entries; the unit holds
// its Push and Pop).
typedef TStack<ADoodleLure *, 24> TUnk7F12AD64List;

class ADoodleBobPool : public TSingleton<ADoodleBobPool> {
public:
    TUINT32 m_uiUnk04;      // 0x4 (the empty TSingleton base takes 0x0..0x3)
    TUnk7F12AD64List m_oList; // 0x8..0x67: the stack's top and 24 entries

    ADoodleBobPool();
    virtual ~ADoodleBobPool(); // the deleting destructor

    void CreateDoodles();
    void DestroyDoodles();
    ADoodleLure *TakeDoodle();
    void ReturnDoodle(ADoodleLure *a_pObj);

};

#endif
