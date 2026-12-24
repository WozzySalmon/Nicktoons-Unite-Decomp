#ifndef GAME_ANAMEDANIMATIONSET_H
#define GAME_ANAMEDANIMATIONSET_H

#include "toshi/TObject.h"
#include "toshi/TRefCounted.h"
#include "toshi/TPString8.h"
#include "toshi/T2Map.h"

class PProperties;
class TSkeleton;
class ANamedAnimation; // game/ATimmyWeapon.h: the named animation

// A set of named animations (0x28 bytes), as in OpenBarnyard's
// ANamedAnimationSet: a TRefCounted count at 0, TObject at 4, the name at 8,
// the map of named animations at 0xC and the allocator at 0x24. The methods
// without a name in OpenBarnyard keep their addresses' names.
class ANamedAnimationSet : public TRefCounted, public TObject {
    TDECLARE_CLASS();

public:
    typedef T2Map<TPString8, ANamedAnimation *, TPString8::Comparator> Map;

    ANamedAnimationSet();
    ANamedAnimationSet(T2Allocator *a_pAllocator);
    virtual ~ANamedAnimationSet();

    void AddAnimation(ANamedAnimation *a_pAnimation);
    void RemoveAnimation(ANamedAnimation *a_pAnimation);
    TBOOL Create(const PProperties *a_pProperties, TSkeleton *a_pSkeleton);
    TBOOL CreateAnimation(const PProperties *a_pProperties, TSkeleton *a_pSkeleton);
    ANamedAnimation *GetNullAnimation();
    ANamedAnimation *GetAnimation(const TPString8 &a_rName);
    ANamedAnimation *FindByExportedName(const TCHAR *a_szName);
    TINT GetNumLoaded();
    ANamedAnimation *GetLoaded(TINT a_iIndex);

    TPString8 m_strName;        // 0x8, after TRefCounted and TObject
    Map m_oMap;                 // 0xC
    T2Allocator *m_pAllocator;  // 0x24
};

#endif
