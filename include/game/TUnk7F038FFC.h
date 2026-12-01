#ifndef GAME_TUNK7F038FFC_H
#define GAME_TUNK7F038FFC_H

#include "toshi/Defines.h"

// GCC 2.95 puts the vtable pointer after all of a class's own data, so a
// vtable at 0x1C in a 0x30-byte object means a base class with 0x1C bytes.
// The two classes are copied unchanged from src/game/AApplication.cpp; the
// extra virtual declarations are the slots other units call through it.
class TUnk7F038FFCBase { // vtable at 0x1C
public:
    TINT m_unk00[7];
    virtual ~TUnk7F038FFCBase();
    virtual void Unk01();
    virtual void Unk02();
    virtual TINT Unk03(const TCHAR *a_szName);
    virtual void Unk04();
    virtual void Unk05(TINT a_iUnk);
};
class TUnk7F038FFC : public TUnk7F038FFCBase { // 0x30 bytes
public:
    TUnk7F038FFC(TINT a_iUnk) __asm__("fn_7F038FFC");
    TINT m_unk20[4];
};

#endif
