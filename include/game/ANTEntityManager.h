#ifndef GAME_ANTENTITYMANAGER_H
#define GAME_ANTENTITYMANAGER_H

#include <new>
#include "toshi/TObject.h"
#include "toshi/TSingleton.h"
#include "toshi/T2SList.h"
#include "toshi/T2RedBlackTree.h"
#include "toshi/TString8.h"
#include "toshi/TPString8.h"
#include "toshi/TMatrix44.h"
#include "toshi/TVector4.h"

#include "game/ANTWorldEntity.h"

class TUnk7F069E78;

// ANTEntityManager's TObject sits at 0x18 in ANTWorldEntity; a static_cast
// performs that subtraction without a hand-written byte-offset cast.
inline ANTWorldEntity *EntityFromObject(TObject &a_rObject)
{
    return &static_cast<ANTWorldEntity &>(a_rObject);
}

// One entry in the TRB's "Main" table (0x14 bytes).
struct TUnk7F0805A8Entry {
    const TCHAR *m_szName;       // 0x00
    TINT m_iNumProperties;       // 0x04
    TUnk7F069E78 *m_pProperties; // 0x08
    void *m_pTransform;          // 0x0C
    TVector4 *m_pPosition;       // 0x10
};

struct TUnk7F0805A8Table {
    TUnk7F0805A8Entry *m_pEntries; // 0x00
    TINT m_iNumEntries;            // 0x04
};

// The manager's red-black-tree value: an entity id, its count and a total.
struct TUnk7F0805A8Value {
    TINT m_iKey;
    TINT m_iCount;
    TINT m_iTotal;
};

struct TUnk7F0805A8Comparator {
    static TINT Compare(const TUnk7F0805A8Value &a_rFirst, const TUnk7F0805A8Value &a_rSecond)
    {
        return a_rFirst.m_iKey - a_rSecond.m_iKey;
    }
};

class TUnk7F0805A8Tree : public T2RedBlackTree<TUnk7F0805A8Value, TUnk7F0805A8Comparator> {
public:
    typedef T2RedBlackTree<TUnk7F0805A8Value, TUnk7F0805A8Comparator>::Node Node;

    TUnk7F0805A8Tree(T2Allocator *a_pAllocator);
    ~TUnk7F0805A8Tree();

    void Unk7F081CE0();
    static Node **Unk7F081C00(Node **a_pOut, T2GenericRedBlackTree *a_pTree);
    static Node **Unk7F081C38(Node **a_pOut, T2GenericRedBlackTree *a_pTree);
    Node *Unk7F081C44(Node **a_pFrom, Node **a_pTo);
    static Node **Unk7F081D34(Node **a_pOut, T2GenericRedBlackTree *a_pTree, const TUnk7F0805A8Value &a_rValue);
    static Node **Unk7F081E4C(Node **a_pOut, T2GenericRedBlackTree *a_pTree, TINT *a_pKey, const TUnk7F0805A8Value &a_rValue);
};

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
    void Unk7F081A60();
    void Unk7F081A64(TINT a_iUnk);

    // Stand-ins for inline members removed by the original linker. Their
    // strings and the two 6.0f constants remain in this unit's .rodata.
    const TCHAR *UnkStripped00() TSTRIPPED;
    const TCHAR *UnkStripped01() TSTRIPPED;
    const TCHAR *UnkStripped02() TSTRIPPED;
    const TCHAR *UnkStripped03() TSTRIPPED;
    TFLOAT UnkStripped04() TSTRIPPED;
    TFLOAT UnkStripped05() TSTRIPPED;

    // 0x04: the TSingleton base
    T2SList<ANTWorldEntity> m_oEntities; // 0x08
    TUnk7F0805A8Tree m_oTree;            // 0x0C

    static TINT ms_iUnk04;
};

inline const TCHAR *ANTEntityManager::UnkStripped00() { return "[ERROR] %s is to long, needs to be less then %d characters\n"; }
inline const TCHAR *ANTEntityManager::UnkStripped01() { return ""; }

#endif
