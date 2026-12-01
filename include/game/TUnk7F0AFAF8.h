#ifndef GAME_TUNK7F0AFAF8_H
#define GAME_TUNK7F0AFAF8_H

#include "toshi/TObject.h"
#include "toshi/TUtil.h"

// Placeholders for the classes whose TClass objects this unit references and
// for the strings its stripped inline members leave in .rodata. No header
// guard for another header is defined here.
// The enemy-attribute table: three TClass pointers followed by a pointer to
// the matching float values. All four words are read as their real types.
struct TAPlayerBehaviourEnemyTable {
    TClass *m_aClasses[3]; // 0x0
    const TFLOAT *m_pValues; // 0xC
};

class AAbilityPod {
public:
    static TClass ms_oClass;
};

class TUnk7F0AFAF8 {
public:
    TSTRIPPED const TCHAR *UnkStrippedEmpty();
    TSTRIPPED const TCHAR *UnkStrippedError();
    TSTRIPPED const TCHAR *UnkStrippedFactoryName();
    TSTRIPPED const TCHAR *UnkStrippedResourceName();
};

inline const TCHAR *TUnk7F0AFAF8::UnkStrippedEmpty() { return ""; }
inline const TCHAR *TUnk7F0AFAF8::UnkStrippedError() { return "[ERROR] %s is too long, needs to be less then %d characters\n"; }
inline const TCHAR *TUnk7F0AFAF8::UnkStrippedFactoryName() { return "TTextureFactoryHAL"; }
inline const TCHAR *TUnk7F0AFAF8::UnkStrippedResourceName() { return "TTextureResourceHAL"; }

#endif
