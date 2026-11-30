#ifndef GAME_AAIWAYPOINT_H
#define GAME_AAIWAYPOINT_H

#include "toshi/T2DList.h"
#include "toshi/TVector4.h"

// The game's AAIWaypoint (OpenToshi's class of the same name), 0x30 bytes.
// The list node is first here; the TObject part of the object is at 0x2c
// (fn_7F1B721C stores lbl_80097660 there, fn_7F1B7290 reads it).
class TUnk7F1B498C {
public:
    TUINT8 m_aUnk00[0x0D]; // 0x00
    TUINT8 m_ucUnk0D; // 0x0D: 1 for a jump link (fn_7F1B498C's result)
    TUINT8 m_aUnk0E[2]; // 0x0E..0x0F
    TVector4 m_vPosition; // 0x10
    TUINT8 m_aUnk20[0x1A]; // 0x20..0x39
    TUINT8 m_ucUnk3A; // 0x3A: network region
    TUINT8 m_ucUnk3B; // 0x3B
    TUINT16 m_uiUnk3C; // 0x3C: bit 3 is tested by AAIPathFinder's cache search
    // Returns the link between two AI nodes (TNULL when there is none).
    static TUnk7F1B498C *Unk7F1B498C(TUnk7F1B498C *a_pNode1, TUnk7F1B498C *a_pNode2) __asm__("fn_7F1B498C");
    void Unk7F1B4A4C(TFLOAT a_fUnk) __asm__("fn_7F1B4A4C");
};

class AAIWaypoint : public T2DList<AAIWaypoint>::Node {
public:
    TUINT8 m_aUnk08[8];             // 0x08
    TVector4 m_vPosition;           // 0x10
    TFLOAT m_fRadius;               // 0x20: 0.01f
    TUnk7F1B498C *m_pNode;          // 0x24
    TUINT8 m_uiFlags;               // 0x28: 2 = jump
    TUINT8 m_aUnk29[3];             // 0x29
    // The zeroing sequence used by every waypoint maker in AAIPathFinder
    // and AAIPath: one byte at 0x28 and the three bytes after it.
    // The four bytes at 0x28..0x2B are the waypoint's flags.
    void ClearFlags()
    {
        m_uiFlags = 0;
        m_aUnk29[0] = 0;
        m_aUnk29[1] = 0;
        m_aUnk29[2] = 0;
    }
    void *m_pUnk2C;                 // 0x2C: vtable pointer

    static AAIWaypoint *GetFreeWaypoint() __asm__("fn_7F1B72C4");
    // OpenToshi's global free list of waypoints.
    static T2GenericDList sm_FreeList __asm__("lbl_80197484");
};

#endif
