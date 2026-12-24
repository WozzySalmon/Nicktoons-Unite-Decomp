#ifndef GAME_ANTENTITYMANAGER_H
#define GAME_ANTENTITYMANAGER_H

#include <new>
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/T2SList.h"
#include "toshi/T2Map.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

#include "game/ANTWorldEntity.h"

class AEntityParams;

// ANTEntityManager's TObject sits at 0x18 in ANTWorldEntity; a static_cast
// performs that subtraction without a hand-written byte-offset cast.
inline ANTWorldEntity *EntityFromObject(TObject &a_rObject)
{
    return &static_cast<ANTWorldEntity &>(a_rObject);
}

// The data the manager keeps per entity id: a count and a total.
struct TUnk7F0805A8Data {
    TINT m_iCount;
    TINT m_iTotal;
};

struct TUnk7F0805A8Comparator {
    static TINT Compare(const TINT &a_rFirst, const TINT &a_rSecond) { return a_rFirst - a_rSecond; }
};

// Entity id to its data.
typedef T2Map<TINT, TUnk7F0805A8Data, TUnk7F0805A8Comparator> TUnk7F0805A8Tree;

// Owns the world entities loaded from a level's TRB and indexes their ids.
// 0x24 bytes: vtable, the empty TSingleton base (4 bytes), entity list,
// then the id/count tree. The constructor stores the singleton pointer
// before the vtable, as TGUIManager's does.
class ANTEntityManager : public TObject, public TSingleton<ANTEntityManager> {
    TDECLARE_CLASS();

public:
    ANTEntityManager();
    virtual ~ANTEntityManager();

    ANTWorldEntity *Unk7F080774(TClass *a_pClass);
    void Unk7F0807D8(ANTWorldEntity *a_pEntity);
    void Unk7F080828(ANTWorldEntity *a_pEntity);
    void Unk7F080878(ANTWorldEntity *a_pEntity);
    TBOOL Unk7F080938(TClass *a_pClass);
    void Unk7F0809E4(TFLOAT a_fDeltaTime);
    void Unk7F080B2C(TUINT a_uiUnk);
    void Unk7F080B88(const TString8 &a_rName);
    void Unk7F0811DC();
    void Unk7F081680(void *a_pUnk, TINT a_iUnk);
    ANTWorldEntity *Unk7F081718(TINT a_iId);
    ANTWorldEntity *Unk7F081798(const TString8 &a_rName);
    void Unk7F08186C(TINT a_iKey, TINT a_iCount, TBOOL a_bAdd);
    void Unk7F081990();
    ANTWorldEntity *Unk7F081A3C(const TPString8 &a_rName);
    // Empty in the retail build; both callers pass the matrix they are
    // about to give an entity (r3), so it is not a member call.
    static void Unk7F081A60(TMatrix44 &a_rMatrix);
    void Unk7F081A64(TINT a_iUnk);

    // Stand-ins for members removed by the original linker. Their strings
    // and the two 6.0f constants remain in ANTEntityManager.cpp's .rodata
    // (defined there; the "[ERROR] ..." and "" strings come from its
    // TRenderName.h include, so units that include this header get none).
    const TCHAR *UnkStripped00() TSTRIPPED;
    const TCHAR *UnkStripped01() TSTRIPPED;
    TFLOAT UnkStripped04() TSTRIPPED;
    TFLOAT UnkStripped05() TSTRIPPED;

    // 0x04: the TSingleton base
    T2SList<ANTWorldEntity> m_oEntities; // 0x08
    TUnk7F0805A8Tree m_oTree;            // 0x0C

    static TINT ms_iUnk04;
};


#endif
