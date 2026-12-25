#ifndef GAME_APOWERUPDATA_H
#define GAME_APOWERUPDATA_H

#include "toshi/Defines.h"
#include "toshi/TSingleton.h"
#include "toshi/TSortedArray.h"

// The (id, value) table in the four words at 0x4..0x13 of the table object.
typedef TKeyedArray<TINT, TFLOAT> TUnk7F14BA28Table;

// The powerup table built from "Powerup.trb" at boot (0x18 bytes: its vtable
// pointer is at 0x14). Its constructor is called from GetHitVertices's unit and
// the singleton pointer (a TSingleton, APowerupData::ms_pSingleton) is read by the weapon
// code.
class APowerupData : public TSingleton<APowerupData> {
public:
    APowerupData();
    virtual ~APowerupData();

    TINT Load(const TCHAR *a_szFile);
    void SetValue(TINT a_iId, TFLOAT *a_pfValue);
    TFLOAT GetValue(TINT a_iId);

    // 0x0: the empty TSingleton base still takes 4 bytes
    TUnk7F14BA28Table m_oTable; // 0x4
    // 0x14: the vtable pointer of the virtual destructor.
};

#endif
