#ifndef GAME_AANIMATABLEOBJECTTYPE_H
#define GAME_AANIMATABLEOBJECTTYPE_H

#include "game/ANamedAnimationSet.h"
#include "toshi/T2DList.h"
#include "toshi/T2Vector.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"

// One named model in the animation-breakpoint database (0x24 bytes): a list
// node, the model's name, and the named animation sets read from its TRB.
// Its constructor is fn_7F021D50; the destructor is fn_7F021D94 and is
// renamed in link.json (a destructor may not carry an __asm__ name).
class TFile;
class PProperties;
class TSkeleton;
class AModel;

// The entry's named animation sets (+0xC): a T2Vector of four TRefs. Its
// PushBack and Clear are emitted in this unit; Size is AApplication's copy
// (fn_7F006230).
typedef T2Vector<TRef<ANamedAnimationSet>, 4> TUnk7F021D50Sets;

// TTRUE when a_rRef holds a_pSet (the properties loader calls it with
// TNULL; it may be a free operator== of TRef).
TBOOL IsSameSet(ANamedAnimationSet *a_pSet, const TRef<ANamedAnimationSet> &a_rRef);

class AAnimatableObjectType : public T2DList<AAnimatableObjectType>::Node {
public:
    AAnimatableObjectType();
    ~AAnimatableObjectType();

    TBOOL Load(TFile *a_pFile, const TCHAR *a_szName);
    TBOOL CreateSet(PProperties *a_pProperties);
    void ClearSets();
    TRef<ANamedAnimationSet> GetFirstSet();
    typedef TRef<ANamedAnimationSet> SetRef;
    SetRef FindSet(const TPString8 *a_pName);

    TPString8 m_strName;               // 0x8
    TUnk7F021D50Sets m_oSets;          // 0xC..0x1F
    AModel *m_pModel;           // 0x20: the loaded model (AModelManager::FindModel)
};

#endif
