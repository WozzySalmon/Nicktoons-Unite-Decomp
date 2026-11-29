#ifndef GAME_ANAMEDANIMATIONSET_H
#define GAME_ANAMEDANIMATIONSET_H

#include "toshi/TObject.h"
#include "toshi/TRefCounted.h"
#include "toshi/TPString8.h"
#include "toshi/T2Map.h"

class PProperties;
class TSkeleton;
class TUnk7F022F6C; // game/ATimmyWeapon.h: the named animation

// A set of named animations (0x28 bytes), as in OpenBarnyard's
// ANamedAnimationSet: a TRefCounted count at 0, TObject at 4, the name at 8,
// the map of named animations at 0xC and the allocator at 0x24. The methods
// without a name in OpenBarnyard keep their addresses' names.
class ANamedAnimationSet : public TRefCounted, public TObject {
    TDECLARE_CLASS();

public:
    typedef T2Map<TPString8, TUnk7F022F6C *, TPString8::Comparator> Map;

    ANamedAnimationSet() __asm__("fn_7F023984");
    ANamedAnimationSet(T2Allocator *a_pAllocator) __asm__("fn_7F0239E4");
    virtual ~ANamedAnimationSet();

    void Unk7F023B34(TUnk7F022F6C *a_pAnimation) __asm__("fn_7F023B34");
    void Unk7F023B6C(TUnk7F022F6C *a_pAnimation) __asm__("fn_7F023B6C");
    TBOOL Unk7F023C48(const PProperties *a_pProperties, TSkeleton *a_pSkeleton) __asm__("fn_7F023C48");
    TBOOL Unk7F023DB4(const PProperties *a_pProperties, TSkeleton *a_pSkeleton) __asm__("fn_7F023DB4");
    TUnk7F022F6C *Unk7F023EA8() __asm__("fn_7F023EA8");
    TUnk7F022F6C *Unk7F023ECC(const TPString8 &a_rName) __asm__("fn_7F023ECC");
    TUnk7F022F6C *Unk7F023F90(const TCHAR *a_szName) __asm__("fn_7F023F90");
    TINT Unk7F024040() __asm__("fn_7F024040");
    TUnk7F022F6C *Unk7F0240C8(TINT a_iIndex) __asm__("fn_7F0240C8");

    TPString8 m_strName;        // 0x8, after TRefCounted and TObject
    Map m_oMap;                 // 0xC
    T2Allocator *m_pAllocator;  // 0x24
};

#endif
