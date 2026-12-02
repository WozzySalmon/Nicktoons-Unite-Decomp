#ifndef GAME_TUNK7F062634_H
#define GAME_TUNK7F062634_H

#include "toshi/TStack.h"

// A 0x50-byte block of the global pool (lbl_80125800, 0x400 blocks).
struct TUnk7F062634Block {
    TINT m_iUnk00;           // 0x0
    TUINT8 m_aUnk04[0x4C];
};

typedef TStack<TUnk7F062634Block *, 0x400> TUnk7F062634Pool;

// An owner of blocks (0x208 bytes): it takes them from the pool and gives
// them back, at most 0x80 at a time.
class TUnk7F062758 {
public:
    TUnk7F062758(TINT a_iUnk00) __asm__("fn_7F062758");
    ~TUnk7F062758();

    TUnk7F062634Block *Unk7F0627AC(TINT a_iValue) __asm__("fn_7F0627AC");
    // Gives every block back to the pool.
    TStack<TUnk7F062634Block *, 0x80> *Unk7F06283C() __asm__("fn_7F06283C");
    TStack<TUnk7F062634Block *, 0x80> *Unk7F062898() __asm__("fn_7F062898");

    TINT m_iUnk00;                              // 0x0
    TStack<TUnk7F062634Block *, 0x80> m_oFree;  // 0x4
};

// Five owners and the five that are in use (0x30 bytes).
class TUnk7F0628F4 {
public:
    TUnk7F0628F4() __asm__("fn_7F0628F4");
    ~TUnk7F0628F4();

    TUnk7F062758 *Unk7F0629E0(TINT a_iUnk) __asm__("fn_7F0629E0");
    void Unk7F062A68(TUnk7F062758 *a_pOwner) __asm__("fn_7F062A68");
    TStack<TUnk7F062758 *, 5> *Unk7F062AB0() __asm__("fn_7F062AB0");
    TStack<TUnk7F062758 *, 5> *Unk7F062B1C() __asm__("fn_7F062B1C");

    TStack<TUnk7F062758 *, 5> m_oFree;   // 0x0
    TStack<TUnk7F062758 *, 5> m_oInUse;  // 0x18
};

#endif
