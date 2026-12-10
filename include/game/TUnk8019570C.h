#ifndef GAME_TUNK8019570C_H
#define GAME_TUNK8019570C_H

#include "toshi/T2DynamicVector.h"
#include "game/TUnkSingletonBase.h"

class TUnk80196050;

// A sound the preloader keeps: the sound bank (as the sound manager
// returns it) and 1 when it is a wave bank, 0 when it is a sound bank.
struct TUnk8019570CEntry {
    TUnk8019570CEntry() {}
    TUnk8019570CEntry(void *a_pBank, TINT a_iFlag) : m_pBank(a_pBank), m_iFlag(a_iFlag) {}
    // Two entries are equal when they hold the same bank.
    TBOOL operator==(const TUnk8019570CEntry &a_rOther) const { return m_pBank == a_rOther.m_pBank; }

    void *m_pBank; // 0x0
    TINT m_iFlag;  // 0x4
};

// The sound loader at lbl_8019570C (0x38 bytes): it loads the sound banks
// a level asks for and remembers them, so that they can be freed together.
// The code is in game/Unk7F037D6C.cpp.
class TUnk8019570C : public TUnkSingletonBaseD<TUnk8019570C> {
public:
    typedef T2DynamicVector<TUnk8019570CEntry> Vector;

    TUnk8019570C();
    virtual ~TUnk8019570C();

    static TUnk8019570C *ms_pSingleton __asm__("lbl_8019570C");

    // Remembers a bank (once).
    void Unk7F039960(void *a_pBank, TINT a_iFlag);
    void Unk7F0399F0(void *a_pBank);
    // Load the named banks and remember them in the first / second list.
    void Unk7F0397A4(const TCHAR **a_ppNames, TINT a_iCount);
    void Unk7F039884(const TCHAR **a_ppNames, TINT a_iCount);
    // Unload the banks of the first / second list (and empty it for 1).
    void Unk7F039A84(TINT a_iClear);
    void Unk7F039B20(TINT a_iClear);
    // A stand-in for a function the original linker removed: it used the
    // vector's Size before the other vector functions, so the Size
    // instance comes right after Clear (it returned the first list's size).
    TINT UnkStripped() TSTRIPPED;

    Vector m_oUnk4;  // 0x4: loaded for a level
    Vector m_oUnk1C; // 0x1C
};

#endif
