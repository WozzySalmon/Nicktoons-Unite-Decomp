#ifndef GAME_TLEVELENTRY_H
#define GAME_TLEVELENTRY_H

#include "toshi/Defines.h"

// The table's 0x50-byte entry. The level paths and TRB names are the words
// used by the front-end level loader; the other words are read by the game's
// world loader, so they keep their offsets' names.
struct TLevelEntry {
    TINT m_iLevel;              // 0x00
    const TCHAR *m_pszDirectory; // 0x04
    const TCHAR *m_pszWorldFile; // 0x08
    const void *m_pAssetTable;   // 0x0C
    TINT m_iUnk10;              // 0x10
    TINT m_iUnk14;              // 0x14
    const void *m_pUnk18;       // 0x18
    const TCHAR *m_pszNetwork;  // 0x1C
    const TCHAR *m_pszCamera;   // 0x20
    const TCHAR *m_pszEntities; // 0x24
    const TCHAR *m_pszParticles;// 0x28
    const TCHAR *m_pszSky;      // 0x2C
    const void *m_pUnk30;       // 0x30
    TINT m_iUnk34;              // 0x34
    const void *m_pUnk38;       // 0x38
    TINT m_iUnk3C;              // 0x3C
    const void *m_pUnk40;       // 0x40
    const TCHAR *m_pszRender;   // 0x44
    const void *m_pUnk48;       // 0x48
    TINT m_iUnk4C;              // 0x4C
};

extern const void *lbl_800B7FF8 __asm__("lbl_800B7FF8");
extern const void *lbl_800B800C __asm__("lbl_800B800C");
extern const void *lbl_800B8020 __asm__("lbl_800B8020");
extern const void *lbl_800B8030 __asm__("lbl_800B8030");
extern const void *lbl_800B803C __asm__("lbl_800B803C");
extern const void *lbl_800B8054 __asm__("lbl_800B8054");
extern const void *lbl_800B8068 __asm__("lbl_800B8068");
extern const void *lbl_800B8078 __asm__("lbl_800B8078");
extern const void *lbl_800B808C __asm__("lbl_800B808C");
extern const void *lbl_800B80A0 __asm__("lbl_800B80A0");
extern const void *lbl_80195930 __asm__("lbl_80195930");
extern const void *lbl_80195938 __asm__("lbl_80195938");
extern const void *lbl_80195940 __asm__("lbl_80195940");
extern const void *lbl_80195948 __asm__("lbl_80195948");
extern const void *lbl_80195950 __asm__("lbl_80195950");
extern const void *const lbl_800505FC[] __asm__("lbl_800505FC");
extern const void *const lbl_80052074[] __asm__("lbl_80052074");
extern const void *const lbl_800520D0[] __asm__("lbl_800520D0");
extern const void *const lbl_8005212C[] __asm__("lbl_8005212C");
extern const void *const lbl_80052188[] __asm__("lbl_80052188");
extern const void *const lbl_800521EC[] __asm__("lbl_800521EC");
extern const void *const lbl_80052250[] __asm__("lbl_80052250");
extern const void *const lbl_800522B4[] __asm__("lbl_800522B4");
extern const void *const lbl_80052318[] __asm__("lbl_80052318");
extern const void *const lbl_80052378[] __asm__("lbl_80052378");
extern const void *const lbl_800523D8[] __asm__("lbl_800523D8");
extern const void *const lbl_80052438[] __asm__("lbl_80052438");
extern const void *const lbl_800524A0[] __asm__("lbl_800524A0");
extern const void *const lbl_80052504[] __asm__("lbl_80052504");
extern const void *const lbl_80052560[] __asm__("lbl_80052560");
extern const void *const lbl_800525B0[] __asm__("lbl_800525B0");
extern const void *const lbl_800525C0[] __asm__("lbl_800525C0");
extern const void *const lbl_80052640[] __asm__("lbl_80052640");
extern const void *const lbl_800526C0[] __asm__("lbl_800526C0");



#endif
