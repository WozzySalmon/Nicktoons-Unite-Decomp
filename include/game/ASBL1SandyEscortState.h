#ifndef GAME_ASBL1SANDYESCORTSTATE_H
#define GAME_ASBL1SANDYESCORTSTATE_H

#include "game/AMiniGameState.h"
#include "game/TUnk7F0835F0.h"
#include "game/TUnk80195960.h"
#include "toshi/TPString8Static.h"
#include "toshi/TVector4.h"

// The end-of-level callback holder.
class TUnk80195958Inner {
public:
    TUINT8 m_aUnk00[0x8];
    void *m_pUnk08;
};
class TUnk80195958 {
public:
    TUINT8 m_aUnk00[0x58];
    TUnk80195958Inner *m_pUnk58;

    static TUnk80195958 *ms_pSingleton __asm__("lbl_80195958");
};

// The object the controller keeps at +0x164; the function writes its
// vector at +0x40. It has no other known members.
class TUnk7F01F518 {
public:
    void Unk7F01F518(const TVector4 &a_rFrom, const TVector4 &a_rTo) __asm__("fn_7F01F518");

    TUINT8 m_aUnk00[0x40];
    TVector4 m_vecUnk40; // 0x40
};

// The text table (Unk7F2AF660 indexes it).
class TUnk80196100 {
public:
    const TWCHAR *Unk7F2AF660(TINT a_iString) __asm__("fn_7F2AF660");

    static TUnk80196100 *ms_pSingleton __asm__("lbl_80196100");
};

// 0x90 bytes, as in the game. The code is in
// src/game/ASBL1SandyEscortState.cpp.
class ASBL1SandyEscortState : public AMiniGameState {
    TDECLARE_CLASS();

public:
    ASBL1SandyEscortState() __asm__("fn_7F202048");
    virtual ~ASBL1SandyEscortState() {}

    virtual TBOOL Unk27(TFLOAT a_fDeltaTime) __asm__("fn_7F202140");

    // These two inline functions are not called. The original's .rodata
    // keeps their "Sandy" string and their 1.0f/0.0f constants.
    void UnkStripped() TSTRIPPED;
    static void UnkPrint(const TCHAR *a_szName, TFLOAT a_fA, TFLOAT a_fB) TSTRIPPED;

    TUnk7F0835F0 *m_pUnk5C; // 0x5C
    TINT m_iState60;        // 0x60: 3, 0, 1, 2
    TFLOAT m_fUnk64;        // 0x64: 0.5..10
    TFLOAT m_fUnk68;        // 0x68: elapsed time
    TUINT8 m_aUnk6C[4];     // 0x6C: keeps the vectors 16-byte aligned
    TVector4 m_vecUnk70;    // 0x70
    TVector4 m_vecUnk80;    // 0x80
};

inline void ASBL1SandyEscortState::UnkStripped() { UnkPrint("Sandy", 1.0f, 0.0f); }
inline void ASBL1SandyEscortState::UnkPrint(const TCHAR *, TFLOAT, TFLOAT) {}

#endif
