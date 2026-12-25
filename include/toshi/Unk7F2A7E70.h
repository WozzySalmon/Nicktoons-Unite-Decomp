#ifndef TOSHI_UNK7F2A7E70_H
#define TOSHI_UNK7F2A7E70_H

#include "toshi/Defines.h"

// An unknown engine class (0x28C4 bytes: ATerrainSection has one at 0xC and
// its next field at 0x28D0, game/ATerrainInterface.cpp): 100 entries and a list
// of 12-byte records, each naming an item of the object at 0x0 by index.
// The entries' constructor is empty, so 0x68 bytes each is only the most
// that fits before 0x28A4. The code is in src/toshi/Unk7F2A7E70.cpp.
struct TUnk7F2A7E70Item {
    TUINT8 m_aUnk0[0x80];
    TINT m_iUnk80; // 0x80
};

struct TUnk7F2A7E70Items {
    TUINT8 m_aUnk0[4];
    TUnk7F2A7E70Item **m_apItems; // 0x4
};

struct TUnk7F2A7E70Entry {
    TUnk7F2A7E70Entry() {}

    TUINT8 m_aUnk[0x68];
};

struct TUnk7F2A7E70Record {
    TINT m_iItem;   // 0x0
    TUINT8 m_aUnk4[8];
};

class TUnk7F2A7E70 {
public:
    TUnk7F2A7E70();
    ~TUnk7F2A7E70();

    void Destroy();
    void Reset();

    TUnk7F2A7E70Items *m_pItems;           // 0x0
    TUnk7F2A7E70Entry m_aEntries[100];     // 0x4
    TUnk7F2A7E70Record *m_pRecords;        // 0x28A4
    TINT m_iNumRecords;                    // 0x28A8
    TINT m_iUnk28AC;                       // 0x28AC
    TUINT8 m_aUnk28B0[0x10];               // 0x28B0
    TINT m_iUnk28C0;                       // 0x28C0
};

#endif
