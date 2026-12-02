// Unit 0x7F06D3C0-0x7F06D6E0: the level-table functions, the source file
// before ANickToonsWorldState's (include/game/TLevelEntry.h). They read only
// the .rodata from 0x800505F0 (the level-path strings and the 18-entry level
// table at 0x80051A48), which this unit doesn't own yet, so the table and the
// empty name keep their labels.
#include <new>
#include "game/TLevelEntry.h"
#include "game/TUnk80196100.h"

extern const TLevelEntry lbl_80051A48[];
extern const TWCHAR lbl_8005089C[];

const TLevelEntry *Unk7F06D3C0(TINT a_iLevel)
{
    return &lbl_80051A48[a_iLevel];
}

TINT Unk7F06D3D4(TINT a_iLevel)
{
    TINT iResult = a_iLevel;
    switch (a_iLevel) {
    case 14: iResult = 0; break;
    case 0: iResult = 1; break;
    case 1: iResult = 2; break;
    case 2: iResult = 3; break;
    case 3: iResult = 15; break;
    case 15: iResult = 4; break;
    case 4: iResult = 5; break;
    case 5: iResult = 6; break;
    case 6: iResult = 7; break;
    case 7: iResult = 16; break;
    case 16: iResult = 8; break;
    case 8: iResult = 9; break;
    case 9: iResult = 10; break;
    case 10: iResult = 17; break;
    case 17: iResult = 11; break;
    case 11: iResult = 12; break;
    default: break;
    }
    return iResult;
}

TINT Unk7F06D4DC()
{
    TINT iCount = 0;
    for (TINT i = 0; i < 18; ++i) {
        if ((0x1FFF >> i) & 1)
            ++iCount;
    }
    return iCount;
}

TINT Unk7F06D50C(TINT a_iCount)
{
    TINT iResult = 0;
    for (TINT i = 0; i < a_iCount; ++i) {
        if ((0x1FFF >> i) & 1)
            ++iResult;
    }
    return iResult;
}

TWCHAR *Unk7F06D544(TINT a_iLevel)
{
    switch (a_iLevel) {
    case 0: return TUnk80196100::ms_pSingleton->GetString(0x9A);
    case 1: return TUnk80196100::ms_pSingleton->GetString(0x9B);
    case 2: return TUnk80196100::ms_pSingleton->GetString(0x9C);
    case 3: return TUnk80196100::ms_pSingleton->GetString(0x9D);
    case 4: return TUnk80196100::ms_pSingleton->GetString(0x99);
    case 5: return TUnk80196100::ms_pSingleton->GetString(0xA2);
    case 6: return TUnk80196100::ms_pSingleton->GetString(0xA3);
    case 7: return TUnk80196100::ms_pSingleton->GetString(0xA4);
    case 8: return TUnk80196100::ms_pSingleton->GetString(0x9E);
    case 9: return TUnk80196100::ms_pSingleton->GetString(0x9F);
    case 10: return TUnk80196100::ms_pSingleton->GetString(0xA1);
    case 11: return TUnk80196100::ms_pSingleton->GetString(0xA5);
    case 12: return TUnk80196100::ms_pSingleton->GetString(0xA8);
    case 14: return TUnk80196100::ms_pSingleton->GetString(0x97);
    case 15: return TUnk80196100::ms_pSingleton->GetString(0x97);
    case 16: return TUnk80196100::ms_pSingleton->GetString(0x97);
    case 17: return TUnk80196100::ms_pSingleton->GetString(0x97);
    default: return (TWCHAR *)lbl_8005089C;
    }
}
