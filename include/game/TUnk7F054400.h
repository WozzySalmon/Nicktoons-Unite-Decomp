#ifndef GAME_TUNK7F054400_H
#define GAME_TUNK7F054400_H

#include "game/AModelInstance.h"
#include "game/TUnk7F053798.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

class TUnk7F054460;
class TUnk7F0546B0;

class TUnk7F0546B0Material {
public:
    TUINT8 m_aUnk00[0x14]; // 0x0..0x13
    TINT m_iUnk14;         // 0x14
    TINT m_iUnk18;         // 0x18
    TUINT8 m_aUnk1C[0x7C]; // 0x1C..0x97
    TFLOAT m_fUnk98;       // 0x98
};

class TUnk7F0546B0 {
public:
    virtual TClass *Unk00() { return TNULL; }
    virtual void Unk01() {}
    virtual void Unk02() {}
    virtual void Unk03() {}
    virtual void Unk04() {}
    virtual void Unk05() {}
    virtual void Unk06() {}
    virtual void Unk07() {}

    TINT m_iUnk04;             // 0x4
    TUINT8 m_aUnk08[0xC];      // 0x8..0x13
    TUnk7F0546B0Material **m_apUnk14; // 0x14
};

class TUnk7F054460 {
public:
    TUINT8 m_aUnk00[0x10]; // 0x0..0xF
    TINT m_iCount10;       // 0x10
    TUnk7F0546B0 **m_apChildren; // 0x14
    TUINT8 m_aUnk18[8];    // 0x18..0x1F
};

class TUnk7F054400 {
public:
    TUnk7F054460 *m_pGroups;     // 0x0, the group array base
    AModelInstance *m_pModel;    // 0x4
    TUINT8 m_aUnk08[0x48];       // 0x8..0x4F
    TVector4 m_vec50;            // 0x50
    TVector4 m_vec60;            // 0x60
    TVector4 m_vec70;            // 0x70
    TVector4 m_vec80;            // 0x80
    TUINT8 m_aUnk90[4];          // 0x90
    TUINT8 m_aUnk94[4];          // 0x94
    TINT m_iUnk98;               // 0x98
    TUINT8 m_aUnk9C[0xC];        // 0x9C..0xA7
    TINT m_iUnkA8;               // 0xA8
    TINT m_iUnkAC;               // 0xAC
    TFLOAT m_fUnkB0;             // 0xB0
};

class TUnk7F053798;
// A cursor over the viewfinder's model list, returned by value by
// TUnk7F053798::Unk7F0543D8 (at the count) and Unk7F0543EC (at 0).
struct TUnk7F0543D8 {
    TUnk7F0543D8(TUnk7F053798 *a_pManager, TINT a_iIndex)
    {
        m_iIndex = a_iIndex;
        m_pManager = a_pManager;
    }

    TINT m_iIndex;               // 0x0
    TUnk7F053798 *m_pManager;    // 0x4
};


#endif
