#ifndef GAME_TUNK7F110914_H
#define GAME_TUNK7F110914_H

#include "toshi/Defines.h"
#include "toshi/TVector4.h"

class TPString8;
class ACrocker;

// The list of waypoint indices built by fn_7F111074. Its count is at +0x30.
class TUnk7F111074 {
public:
    TUnk7F111074();
    TINT *At(TINT a_iIndex) { return &m_aiUnk0[a_iIndex]; }
    const TINT *At(TINT a_iIndex) const { return &m_aiUnk0[a_iIndex]; }
    TINT Count() const { return m_iUnk30; }
    void SetCount(TINT a_iCount) { m_iUnk30 = a_iCount; }

    TINT m_aiUnk0[12];              // 0x0..0x2F
    TINT m_iUnk30;                  // 0x30
};

// The node behind a waypoint record's list at +4. Its first virtual
// function tests a position (called by the random waypoint search).
class TUnk7F110B68Node {
public:
    TUINT8 m_aUnk0[0x8]; // 0x0..0x7
    virtual TBOOL Unk7F110B68(const TVector4 *a_pPosition) = 0;
};

// The waypoint record: a format string, the list of positions and the chosen
// position. The helper functions are in game/ACrocker.cpp (Unk7F10AF08.cpp).
class TUnk7F110914 {
public:
    TUnk7F110914();
    ~TUnk7F110914();

    TINT m_iUnk0;                   // 0x0
    TUnk7F110B68Node *m_pUnk4;      // 0x4: the nodes tested by the random search
    TUnk7F111074 *m_pUnk8;          // 0x8: the indices
    TUINT8 m_aUnkC[0x4];            // 0xC..0xF
    TVector4 m_avUnk10[12];         // 0x10..0xCF: the positions
    TINT m_iUnkD0;                  // 0xD0: number of waypoints
    TUINT8 m_aUnkD4[0x8];            // 0xD4..0xDB
    TUINT8 m_aUnkDC[0x4];            // 0xDC..0xDF
};

// The object constructed by fn_7F110AD4: two pointers and a position list.
class TUnk7F110AD4 {
public:
    TUnk7F110AD4();

    TUnk7F110914 *m_pUnk0;          // 0x0: the waypoint record
    TUnk7F110B68Node *m_pUnk4;      // 0x4: the nodes to test
    TUnk7F111074 m_oUnk8;           // 0x8: the indices
};

// The small cut-scene state built at fn_7F110EBC. fn_7F110F00 calls
// AFadeTransitionState's destructor on it, so it probably derives from
// AFadeTransitionState.
class TUnk7F110EBC {
public:
    void *m_pUnk0;                  // 0x0: vtable pointer
    TUINT8 m_aUnk4[0x60];           // 0x4..0x63
    ACrocker *m_pUnk64;             // 0x64
};

// The strafe-point chooser built at fn_7F110C64. Its vtable is
// 0x80070448, whose first virtual function is fn_7F110CF4.
class TUnk7F110C64 {
public:
    TUnk7F110C64(const TVector4 &a_r1, const TVector4 &a_r2, const TVector4 &a_r3);

    void *m_pUnk0;                  // 0x0: vtable pointer
    TUINT8 m_aUnk4[0xC];            // 0x4..0xF
    // 0x10..0x3F: the three comparison points (three members: the
    // constructor has no array loop).
    TVector4 m_vUnk10;
    TVector4 m_vUnk20;
    TVector4 m_vUnk30;
};

#endif
