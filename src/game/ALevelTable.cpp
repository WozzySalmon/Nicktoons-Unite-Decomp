// Unit 0x7F06D3C0-0x7F06D6E0: the level-table functions, the source file
// before ANickToonsWorldState's (include/game/TLevelEntry.h), and the level
// data they read: the 18-entry level table, each level's asset files and the
// lists of names the level loads.
#include <new>
#include "game/TLevelEntry.h"
#include "toshi/T2Locale.h"
#include "game/ALocaleString.h"

// The empty string after "bad_alloc" in .rodata is the first string the unit
// writes, before the name lists' strings. Nothing that survives uses it before
// the table (TestWorld's empty .tso name), so it came from code the linker
// removed.
TSTRIPPED static const TCHAR *ALevelTable_StrippedEmpty()
{
    return "";
}

// Unreferenced: a pair of names of the demo level.
const TCHAR *g_apszDemoLevelNames[2] = { "jimmyworld_demolevel", "jimmyworld_demolevel" };

// The names every level loads (the table's 0x30 list).
const TCHAR *g_apszCommonSounds[2] = { "common", "vo" };

// Each level's own names (the table's 0x38 list), in level order.
const TCHAR *g_apszLevelSoundsDanny1[5] = { "danny01", "grunt", "ghost", "props", "ai" };
const TCHAR *g_apszLevelSoundsDanny2[5] = { "danny02", "ghost", "grunt", "props", "ai" };
const TCHAR *g_apszLevelSoundsDanny3[4] = { "danny03", "grunt", "props", "ai" };
const TCHAR *g_apszLevelSoundsDanny4[3] = { "ghost", "grunt", "vlad" };
const TCHAR *g_apszLevelSoundsSpongeBob1[6] = { "clam", "grunt", "sandy", "props", "sb01", "ai" };
const TCHAR *g_apszLevelSoundsSpongeBob2[5] = { "grunt", "clam", "ghost", "props", "ai" };
const TCHAR *g_apszLevelSoundsSpongeBob3[4] = { "grunt", "patrick", "props", "ai" };
const TCHAR *g_apszLevelSoundsSpongeBob4[2] = { "plankton", "grunt" };
const TCHAR *g_apszLevelSoundsTimmy1[5] = { "grunt", "ghost", "timmy01", "props", "ai" };
const TCHAR *g_apszLevelSoundsTimmy2[5] = { "grunt", "timmy02", "props", "fairies", "ai" };
const TCHAR *g_apszLevelSoundsTimmy4[2] = { "grunt", "crocker" };
const TCHAR *g_apszLevelSoundsJimmy1[4] = { "jimmy01", "grunt", "props", "ai" };
const TCHAR *g_apszLevelSoundsJimmy4[2] = { "grunt", "doomsday" };
const TCHAR *g_apszLevelSoundsJimmyLab[2] = { "props", "ai" };

// The world names of the levels, in table order; no surviving code uses them.
TSTRIPPED static const TCHAR *ALevelTable_StrippedWorldName(TINT a_iLevel)
{
    switch (a_iLevel) {
    case 0: return "NickToonWorld_DannyL1";
    case 1: return "NickToonWorld_DannyL2";
    case 2: return "NickToonWorld_DannyL3";
    case 3: return "NickToonWorld_DannyL4";
    case 4: return "NickToonWorld_SpongeBob1";
    case 5: return "NickToonWorld_SpongeBob2";
    case 6: return "NickToonWorld_SpongeBob3";
    case 7: return "NickToonWorld_SpongeBob4";
    case 8: return "NickToonWorld_TimmyL1";
    case 9: return "NickToonWorld_TimmyL2";
    case 10: return "NickToonWorld_TimmyL4";
    case 11: return "NickToonWorld_JimmyL1";
    case 12: return "NickToonWorld_JimmyL4";
    case 13: return "NickToonWorld_CombatArena";
    case 14: return "NickToonWorld_JimmysLabA";
    case 15: return "NickToonWorld_JimmysLabB";
    case 16: return "NickToonWorld_JimmysLabC";
    case 17: return "NickToonWorld_JimmysLabD";
    default: return "unknown";
    }
}

// Each level's asset files (common, common cutscenes, manual, auto), the three
// sets of 32 counts the table points to, and the table itself. They are
// static, so GCC writes them at the end of the unit: the table first (the
// functions use it), then the rest in declaration order.
static const TCHAR *const g_apszPacksSpongeBob1[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/spongeboblevel1/assetsManual.nta",
    "data/spongeboblevel1/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksSpongeBob2[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/spongeboblevel2/assetsManual.nta",
    "data/spongeboblevel2/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksSpongeBob3[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/spongeboblevel3/assetsManual.nta",
    "data/spongeboblevel3/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksSpongeBob4[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/spongeboblevel4/assetsManual.nta",
    "data/spongeboblevel4/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksDanny1[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/dannyphantomlevel1/assetsManual.nta",
    "data/dannyphantomlevel1/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksDanny2[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/dannyphantomlevel2/assetsManual.nta",
    "data/dannyphantomlevel2/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksDanny3[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/dannyphantomlevel3/assetsManual.nta",
    "data/dannyphantomlevel3/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksDanny4[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/dannyphantomlevel4/assetsManual.nta",
    "data/dannyphantomlevel4/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksTimmy1[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/timmyturnerlevel1/assetsManual.nta",
    "data/timmyturnerlevel1/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksTimmy2[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/timmyturnerlevel2/assetsManual.nta",
    "data/timmyturnerlevel2/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksTimmy4[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/timmyturnerlevel4/assetsManual.nta",
    "data/timmyturnerlevel4/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksJimmy1[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/jimmyneutronlevel1_01/assetsManual.nta",
    "data/jimmyneutronlevel1_01/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksJimmy4[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/jimmyneutronlevel4/assetsManual.nta",
    "data/jimmyneutronlevel4/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksJimmyLab[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/jimmyneutronlab/assetsManual.nta",
    "data/jimmyneutronlab/assetsAuto.nta",
};

static const TCHAR *const g_apszPacksTestWorld[] = {
    "data/common/AssetsCommon.nta",
    "data/common/AssetsCommonCS.nta",
    "data/testworld/assetsManual.nta",
    "data/testworld/assetsAuto.nta",
};

static const TINT g_aiProjectileCounts[32] = {
    10, 16, 192, 24, 10, 10, 10, 30, 3, 3, 3, 6, 12, 4, 12, 32, 8, 2, 24, 0, 0, 10, 3, 3, 10, 4, 0, 0, 0, 0, 0, 0,
};

static const TINT g_aiProjectileCountsDanny1[32] = {
    10, 16, 192, 24, 10, 10, 10, 30, 3, 3, 3, 6, 12, 4, 12, 32, 8, 2, 24, 8, 0, 10, 3, 0, 10, 2, 0, 0, 0, 0, 0, 0,
};

static const TINT g_aiProjectileCountsBoss[32] = {
    10, 16, 192, 24, 10, 10, 10, 30, 3, 6, 6, 6, 12, 4, 12, 32, 8, 2, 24, 6, 8, 10, 3, 0, 10, 2, 5, 5, 5, 5, 5, 5,
};

static const TLevelEntry g_aLevelTable[18] = {
    { 0, "data/dannyphantomlevel1/", "data/dannyphantomlevel1/WorldCommon.ttl", g_apszPacksDanny1, 4, 0, TNULL, "Data/dannyphantomlevel1/Network.trb", "Data/dannyphantomlevel1/Camera.ini", "Data/dannyphantomlevel1/Entities.trb", "Data/dannyphantomlevel1/ParticlesData.trb", "Data/dannyphantomlevel1/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsDanny1, 5, "Data/dannyphantomlevel1/SS_DP_L1.tso", "Data/dannyphantomlevel1/RenderParams.trb", g_aiProjectileCountsDanny1, 1 },
    { 1, "data/dannyphantomlevel2/", "data/dannyphantomlevel2/WorldCommon.ttl", g_apszPacksDanny2, 4, 0, TNULL, "Data/dannyphantomlevel2/Network.trb", "Data/dannyphantomlevel2/Camera.ini", "Data/dannyphantomlevel2/Entities.trb", "Data/dannyphantomlevel2/ParticlesData.trb", "Data/dannyphantomlevel2/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsDanny2, 5, "Data/dannyphantomlevel2/SS_DP_L2.tso", "Data/dannyphantomlevel2/RenderParams.trb", g_aiProjectileCounts, 0 },
    { 2, "data/dannyphantomlevel3/", "data/dannyphantomlevel3/WorldCommon.ttl", g_apszPacksDanny3, 4, 0, TNULL, "Data/dannyphantomlevel3/Network.trb", "Data/dannyphantomlevel3/Camera.ini", "Data/dannyphantomlevel3/Entities.trb", "Data/dannyphantomlevel3/ParticlesData.trb", "Data/dannyphantomlevel3/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsDanny3, 4, "Data/dannyphantomlevel3/SS_DP_L3.tso", "Data/dannyphantomlevel3/RenderParams.trb", g_aiProjectileCounts, 0 },
    { 3, TNULL, TNULL, g_apszPacksDanny4, 4, 0, TNULL, "Data/dannyphantomlevel4/Network.trb", "Data/dannyphantomlevel4/Camera.ini", "Data/dannyphantomlevel4/Entities.trb", "Data/dannyphantomlevel4/ParticlesData.trb", "Data/dannyphantomlevel4/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsDanny4, 3, "Data/dannyphantomlevel4/SS_DP_L4.tso", "Data/dannyphantomlevel4/RenderParams.trb", g_aiProjectileCountsBoss, 0 },
    { 4, "data/SpongeBobLevel1/", "data/SpongeBobLevel1/WorldCommon.ttl", g_apszPacksSpongeBob1, 4, 0, TNULL, "Data/spongeboblevel1/Network.trb", "Data/spongeboblevel1/Camera.ini", "Data/spongeboblevel1/SBL1_Ents.trb", "Data/spongeboblevel1/ParticlesData.trb", "Data/spongeboblevel1/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsSpongeBob1, 6, "Data/spongeboblevel1/SS_SB_L1.tso", "Data/spongeboblevel1/RenderParams.trb", g_aiProjectileCounts, 0 },
    { 5, "data/spongeboblevel2/", "data/spongeboblevel2/WorldCommon.ttl", g_apszPacksSpongeBob2, 4, 0, TNULL, "Data/spongeboblevel2/Network.trb", "Data/spongeboblevel2/Camera.ini", "Data/spongeboblevel2/Entities.trb", "Data/spongeboblevel2/ParticlesData.trb", "Data/spongeboblevel2/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsSpongeBob2, 5, "Data/spongeboblevel2/SS_SB_L2.tso", "Data/spongeboblevel2/RenderParams.trb", g_aiProjectileCounts, 0 },
    { 6, "data/spongeboblevel3/", "data/spongeboblevel3/WorldCommon.ttl", g_apszPacksSpongeBob3, 4, 0, TNULL, "Data/spongeboblevel3/Network.trb", "Data/spongeboblevel3/Camera.ini", "Data/spongeboblevel3/Entities.trb", "Data/spongeboblevel3/ParticlesData.trb", "Data/spongeboblevel3/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsSpongeBob3, 4, "Data/spongeboblevel3/SS_SB_L3.tso", "Data/spongeboblevel3/RenderParams.trb", g_aiProjectileCounts, 0 },
    { 7, TNULL, TNULL, g_apszPacksSpongeBob4, 4, 0, TNULL, "Data/spongeboblevel4/Network.trb", "Data/spongeboblevel4/Camera.ini", "Data/spongeboblevel4/Entities.trb", "Data/spongeboblevel4/ParticlesData.trb", "Data/spongeboblevel4/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsSpongeBob4, 2, "Data/spongeboblevel4/SS_SB_L4.tso", "Data/spongeboblevel4/RenderParams.trb", g_aiProjectileCountsBoss, 0 },
    { 8, "data/TimmyTurnerLevel1/", "data/TimmyTurnerLevel1/WorldCommon.ttl", g_apszPacksTimmy1, 4, 0, TNULL, "Data/timmyturnerlevel1/Network.trb", "Data/timmyturnerlevel1/Camera.ini", "Data/timmyturnerlevel1/Entities.trb", "Data/timmyturnerlevel1/ParticlesData.trb", "Data/timmyturnerlevel1/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsTimmy1, 5, "Data/timmyturnerlevel1/SS_TT_L1.tso", "Data/timmyturnerlevel1/RenderParams.trb", g_aiProjectileCounts, 0 },
    { 9, "data/TimmyTurnerLevel2/", "data/TimmyTurnerLevel2/WorldCommon.ttl", g_apszPacksTimmy2, 4, 0, TNULL, "Data/timmyturnerlevel2/Network.trb", "Data/timmyturnerlevel2/Camera.ini", "Data/timmyturnerlevel2/Entities.trb", "Data/timmyturnerlevel2/ParticlesData.trb", "Data/timmyturnerlevel2/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsTimmy2, 5, "Data/timmyturnerlevel2/SS_TT_L2.tso", "Data/timmyturnerlevel2/RenderParams.trb", g_aiProjectileCounts, 0 },
    { 10, TNULL, TNULL, g_apszPacksTimmy4, 4, 0, TNULL, "Data/timmyturnerlevel4/Network.trb", "Data/timmyturnerlevel4/Camera.ini", "Data/timmyturnerlevel4/Entities.trb", "Data/timmyturnerlevel4/ParticlesData.trb", "Data/timmyturnerlevel4/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsTimmy4, 2, "Data/timmyturnerlevel4/SS_TT_L4.tso", "Data/timmyturnerlevel4/RenderParams.trb", g_aiProjectileCountsBoss, 0 },
    { 11, "data/jimmyneutronlevel1_01/", "data/jimmyneutronlevel1_01/WorldCommon.ttl", g_apszPacksJimmy1, 4, 0, TNULL, "Data/jimmyneutronlevel1_01/Network.trb", "Data/jimmyneutronlevel1_01/Camera.ini", "Data/jimmyneutronlevel1_01/Entities.trb", "Data/jimmyneutronlevel1_01/ParticlesData.trb", "Data/jimmyneutronlevel1_01/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsJimmy1, 4, "Data/jimmyneutronlevel1_01/SS_JN_L1.tso", "Data/jimmyneutronlevel1_01/RenderParams.trb", g_aiProjectileCounts, 0 },
    { 12, TNULL, TNULL, g_apszPacksJimmy4, 4, 0, TNULL, "Data/jimmyneutronlevel4/Network.trb", "Data/jimmyneutronlevel4/Camera.ini", "Data/jimmyneutronlevel4/Entities.trb", "Data/jimmyneutronlevel4/ParticlesData.trb", "Data/jimmyneutronlevel4/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsJimmy4, 2, "Data/jimmyneutronlevel4/SS_JN_L4.tso", "Data/jimmyneutronlevel4/RenderParams.trb", g_aiProjectileCountsBoss, 0 },
    { 13, TNULL, TNULL, g_apszPacksTestWorld, 4, 0, TNULL, "Data/TestWorld/Network.trb", "Data/TestWorld/Camera.ini", "Data/TestWorld/Entities.trb", "Data/TestWorld/ParticlesData.trb", "Data/TestWorld/SkyData.trb", g_apszCommonSounds, 2, TNULL, 0, "", "Data/TestWorld/RenderParams.trb", g_aiProjectileCounts, 0 },
    { 14, TNULL, TNULL, g_apszPacksJimmyLab, 4, 0, TNULL, "Data/JimmyNeutronLab/Network.trb", "Data/JimmyNeutronLab/Camera.ini", "Data/JimmyNeutronLab/Entities.trb", "Data/JimmyNeutronLab/ParticlesData.trb", "Data/JimmyNeutronLab/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsJimmyLab, 2, "Data/JimmyNeutronLab/SS_JN_LAB.tso", "Data/JimmyNeutronLab/RenderParams.trb", g_aiProjectileCounts, 0 },
    { 15, TNULL, TNULL, g_apszPacksJimmyLab, 4, 0, TNULL, "Data/JimmyNeutronLab/Network.trb", "Data/JimmyNeutronLab/Camera.ini", "Data/JimmyNeutronLab/Entities.trb", "Data/JimmyNeutronLab/ParticlesData.trb", "Data/JimmyNeutronLab/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsJimmyLab, 2, "Data/JimmyNeutronLab/SS_JN_LAB.tso", "Data/JimmyNeutronLab/RenderParams.trb", g_aiProjectileCounts, 0 },
    { 16, TNULL, TNULL, g_apszPacksJimmyLab, 4, 0, TNULL, "Data/JimmyNeutronLab/Network.trb", "Data/JimmyNeutronLab/Camera.ini", "Data/JimmyNeutronLab/Entities.trb", "Data/JimmyNeutronLab/ParticlesData.trb", "Data/JimmyNeutronLab/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsJimmyLab, 2, "Data/JimmyNeutronLab/SS_JN_LAB.tso", "Data/JimmyNeutronLab/RenderParams.trb", g_aiProjectileCounts, 0 },
    { 17, TNULL, TNULL, g_apszPacksJimmyLab, 4, 0, TNULL, "Data/JimmyNeutronLab/Network.trb", "Data/JimmyNeutronLab/Camera.ini", "Data/JimmyNeutronLab/Entities.trb", "Data/JimmyNeutronLab/ParticlesData.trb", "Data/JimmyNeutronLab/SkyData.trb", g_apszCommonSounds, 2, g_apszLevelSoundsJimmyLab, 2, "Data/JimmyNeutronLab/SS_JN_LAB.tso", "Data/JimmyNeutronLab/RenderParams.trb", g_aiProjectileCounts, 0 },
};

const TLevelEntry *GetLevelEntry(TINT a_iLevel)
{
    return &g_aLevelTable[a_iLevel];
}

TINT GetLevelOrder(TINT a_iLevel)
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

TINT GetNumLevels()
{
    TINT iCount = 0;
    for (TINT i = 0; i < 18; ++i) {
        if ((0x1FFF >> i) & 1)
            ++iCount;
    }
    return iCount;
}

TINT CountLevelsBefore(TINT a_iCount)
{
    TINT iResult = 0;
    for (TINT i = 0; i < a_iCount; ++i) {
        if ((0x1FFF >> i) & 1)
            ++iResult;
    }
    return iResult;
}

TWCHAR *GetLevelName(TINT a_iLevel)
{
    switch (a_iLevel) {
    case 0: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_DANNYL1);
    case 1: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_DANNYL2);
    case 2: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_DANNYL3);
    case 3: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_DANNYL4);
    case 4: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_SPONGEBOB);
    case 5: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_SPONGEBOB2);
    case 6: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_SPONGEBOB3);
    case 7: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_SPONGEBOB4);
    case 8: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_TIMMYL1);
    case 9: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_TIMMYL2);
    case 10: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_TIMMYL4);
    case 11: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_JIMMY1);
    case 12: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_JIMMY4);
    case 14: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_JIMMYSLAB);
    case 15: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_JIMMYSLAB);
    case 16: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_JIMMYSLAB);
    case 17: return T2Locale::ms_pSingleton->GetString(ALocaleString::LEVEL_JIMMYSLAB);
    default: return (TWCHAR *)L"";
    }
}
