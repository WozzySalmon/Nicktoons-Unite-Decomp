#ifndef GAME_TUNK7F2220F8_H
#define GAME_TUNK7F2220F8_H

#include "game/TUnk7F221854.h"
#include "game/TUnkBlockTable.h"

class TUnk7F2220F8 : public TUnk7F221854 {
public:
    TUnk7F2220F8();
    virtual ~TUnk7F2220F8();
    virtual void SetCount(TINT a_iCount);   // slot 6
    virtual void Unk7F2220E0(TFLOAT a_fA, TFLOAT a_fB) // slot 8
    {
        m_fUnk68 = a_fA;
        m_fUnk64 = a_fB;
    }
    virtual void Unk12() __asm__("fn_7F223528"); // slot 12: pure in the base
    virtual void Reset();                   // slot 13
    virtual TBOOL Unk14(TFLOAT a_fDeltaTime) __asm__("fn_7F22338C");
    virtual void Unk15() __asm__("fn_7F22403C");

private:
    void AllocatePages() TSTRIPPED;

public:
    TUnkVec4Pages m_oPositions;   // 0x30
    TUnkFloatPages m_oAges;       // 0x40
    TUnkColourPages m_oColours;   // 0x50
    TFLOAT m_fUnk60;              // 0x60
    TFLOAT m_fUnk64;              // 0x64
    TFLOAT m_fUnk68;              // 0x68
    TINT m_iUnk6C;                // 0x6C
};

#endif
