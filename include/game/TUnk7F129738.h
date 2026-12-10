#ifndef GAME_TUNK7F129738_H
#define GAME_TUNK7F129738_H

#include "toshi/Defines.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"
class AAnimatableObject;

class TPString8;
class ANTWorldEntity;
class AProjectileDoodleBob;
class TUnk7F021524;
class TUnk7F022F6C;
class TUnk8019599CInner;
class TUnk7F12AA80;
class TUnk7F12AAF4;
class TUnk7F12AAE0;

// The object the DoodleBob weapon keeps (0x90 bytes): it builds the named
// animations on a model, moves it to the level's end and, once the timer
// expires, searches for nearby enemies and jellyfish and calls their
// reactions. Its vtable pointer is at 0x88; the single virtual function is
// the deleting destructor in other units (fn_7F12999C).
class TUnk7F129738 {
public:
    AProjectileDoodleBob *m_pOwner; // 0x00: the projectile holding this state
    AAnimatableObject *m_pUnk04; // 0x4: the model holder
    TINT m_iUnk08;            // 0x8: activated
    TUnk7F022F6C *m_pUnk0C;   // 0xC: the named animation sets
    TUnk7F022F6C *m_pUnk10;   // 0x10
    TUINT8 m_aUnk14[0xC];     // 0x14..0x1F
    TMatrix44 m_oMatrix20 __attribute__((aligned(16))); // 0x20..0x5F (the original's matrix is 16-aligned, so the class is 0x90 bytes); its translation row is at 0x50
    TUnk8019599CInner *m_pUnk60; // 0x60: the level settings
    TFLOAT m_fUnk64;          // 0x64: time left before the enemies are gathered
    TFLOAT m_fUnk68;          // 0x68: time since the last gathering
    TINT m_iUnk6C;            // 0x6C
    TINT m_iUnk70;            // 0x70
    TINT m_iUnk74;            // 0x74: state (2, 3 or 4)
    TINT m_iUnk78;            // 0x78: the fading-to-black phase
    TFLOAT m_fUnk7C;          // 0x7C: the brightness to fade
    TFLOAT m_fUnk80;          // 0x80: the model's scale
    TINT m_iUnk84;            // 0x84: how many reactions to run

    TUnk7F129738(TPString8 *a_pName, AProjectileDoodleBob *a_pOwner, const TVector4 &a_rVec);
    virtual ~TUnk7F129738(); // the deleting destructor (fn_7F12999C)

    void Unk7F129A04();
    void Unk7F129C84();
    void Unk7F129E50();
    void Unk7F129EBC(TFLOAT a_fDelta);
    void Unk7F12A0D4();
    void Unk7F12A244(const TVector4 &a_rVec);
    void Unk7F12A440(TINT a_iUnk);
    void Unk7F12A46C();
    void Unk7F12AA50(TINT a_iFlag);

    static const TCHAR *UnkStripped() TSTRIPPED;

    TVector4 Unk7F12A1E4() const;
    TVector4 Unk7F12A84C() const;
    ANTWorldEntity *Unk7F12A908(TUnk7F12AA80 *a_pList);

};

// The small list the search results are collected in (count followed by the
// pointers), and the cursor used while walking it.
// fn_7F12AA80 is not a constructor: it reads the list count before writing.
class TUnk7F12AA80 {
public:
    TINT m_iCount;            // 0
    ANTWorldEntity *m_apItems[200]; // 4

    void Unk7F12AA80(ANTWorldEntity *const *a_ppItem);
    void Unk7F12AAA4();
};

class TUnk7F12AAE0 {
public:
    TUnk7F12AAE0() : m_iIndex(0), m_pList(TNULL) {}
    TUnk7F12AAE0(const TUnk7F12AAE0 &a_rOther)
    {
        m_pList = a_rOther.m_pList;
        m_iIndex = a_rOther.m_iIndex;
    }
    ANTWorldEntity *operator*() const { return *(m_pList->m_apItems + m_iIndex); }
    TUnk7F12AAE0(TUnk7F12AA80 *a_pList);
    TUnk7F12AAE0 &operator=(const TUnk7F12AAE0 &a_rOther)
    {
        if (this != &a_rOther) {
            m_pList = a_rOther.m_pList;
            m_iIndex = a_rOther.m_iIndex;
        }
        return *this;
    }
    TBOOL operator!=(const TUnk7F12AAF4 &a_rOther) const;
    TINT m_iIndex;            // 0
    TUnk7F12AA80 *m_pList;    // 4
};

class TUnk7F12AAF4 {
public:
    TUnk7F12AAF4(TUnk7F12AA80 *a_pList);
    TINT m_iIndex;            // 0
    TUnk7F12AA80 *m_pList;    // 4
};

inline TBOOL TUnk7F12AAE0::operator!=(const TUnk7F12AAF4 &a_rOther) const
{
    return m_iIndex != a_rOther.m_iIndex || m_pList != a_rOther.m_pList;
}

class TUnk7F12AB08 {
public:
    TUnk7F12AB08(TUnk7F12AA80 *a_pList, TUnk7F12AAE0 *a_pIndex);
    TINT m_iIndex;            // 0
    TUnk7F12AA80 *m_pList;    // 4
};

#endif
