#ifndef GAME_AVIDEOHUDELEMENT_H
#define GAME_AVIDEOHUDELEMENT_H

#include "toshi/T2DList.h"
#include "toshi/TObject.h"
#include "toshi/TVector4.h"

// 0x50 bytes: a list node at 0x4 (like AHudElement), a word at 0xC that
// Unk05/Unk06 set, two vectors and a word at 0x40. The virtual functions
// after the destructor keep their vtable slots' names: no Toshi decomp has
// this class and none of its functions is called by name anywhere in the
// game. The code is in src/game/AVideoHudElement.cpp.
class AVideoHudElement : public TObject, public T2GenericDList::Node {
    TDECLARE_CLASS();

public:
    AVideoHudElement();
    virtual ~AVideoHudElement();

    virtual TBOOL Unk03() __asm__("fn_7F015ABC");
    virtual void Unk04() __asm__("fn_7F015AC4");
    virtual void Unk05() __asm__("fn_7F015AC8");
    virtual void Unk06() __asm__("fn_7F015AD4");
    virtual void Unk07() __asm__("fn_7F015AE0");
    virtual void Unk08() __asm__("fn_7F015AE4");

    TUINT32 m_uiUnk0C;      // 0xC
    TUINT32 m_uiUnk10;      // 0x10
    TUINT8 m_aUnk14[0xC];   // 0x14
    TVector4 m_vec20;       // 0x20
    TVector4 m_vec30;       // 0x30
    TUINT8 m_aUnk40[0x10];  // 0x40
};

#endif
