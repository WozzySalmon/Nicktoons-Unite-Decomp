#ifndef GAME_TUNKRECORDARRAY_H
#define GAME_TUNKRECORDARRAY_H

#include "toshi/TVector4.h"
#include "toshi/TPString8.h"

class TUnk7F068444;

// A collision hit (0x30 bytes): the collision object hit, the surface
// normal, the collision group and the distance. AGndMotorComponent's slot
// 14 fills one; fn_7F0777E4 (game/ANTCharEntity.cpp) fills an array of
// them, which AGndMotorComponent's fn_7F0B8BC0 walks (the hit's type at
// 0x3C and entity at 0x34, the normal's y).
class TUnkRecord {
public:
    TUnk7F068444 *m_pHit;  // 0x0
    TUINT8 m_aUnk04[0xC];  // 0x4..0xF
    TVector4 m_vNormal;    // 0x10
    TPString8 m_strGroup;  // 0x20
    TFLOAT m_fDistance;    // 0x24
    TUINT8 m_aUnk28[0x8];  // 0x28..0x2F
};

// Up to 5 hits after a count and 0xC bytes of padding. The functions are
// in game/ANTCharEntity.cpp.
class TUnkRecordArray {
public:
    TUnkRecordArray() : m_iCount(0) {}
    // Inline, but defined after its use in game/Unk7F0B6614.cpp, so that
    // unit has its own copy (0x7F0BAE48) that fn_7F0B8BC0 calls.
    ~TUnkRecordArray();
    void Clear() __asm__("fn_7F0786C0");
    TINT GetCount() __asm__("fn_7F0787CC");
    TUnkRecord &operator[](TINT a_iIndex) { TUnkRecord *pRecords = m_aRecords; return pRecords[a_iIndex]; }
    TINT GetCapacity() __asm__("fn_7F0787D4");
    void Add(const TUnkRecord &a_rcRecord) __asm__("fn_7F0787DC");

    TINT m_iCount;         // 0x0
    TUINT8 m_aUnk04[0xC]; // 0x4..0xF
    TUnkRecord m_aRecords[5];
};

#endif
