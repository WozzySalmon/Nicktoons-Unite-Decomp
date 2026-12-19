// Unit 0x7F25E5D8-0x7F25FB18 (was game/Unk7F25E5D8.cpp): TGUIActionMap
// (include/toshi/TGUIActionMap.h), as in OpenBarnyard. The OPCODE AABB-tree
// functions at the start of the original unit are third-party code and remain
// the original's bytes.

#include <new>
#include "toshi/TGUIActionMap.h"

TDEFINE_CLASS(TGUIActionMap, TObject, 0x10000, 4);

TGUIActionMap::TGUIActionMap()
    : m_aMappings(10, 0)
{
}

TGUIActionMap::~TGUIActionMap()
{
}

// The search and insert are TSortedArray's (OpenBarnyard writes them out).
// The insert is in the else branch: the condition's End() temporaries are
// still live there, so the insertion's iterators get new stack slots.
// NonMatching: the original reads the key in FindInsertionPoint and the item
// in Insert through a register (addi r5,r1,0x20; mr r27,r5); here both are
// read with r1 offsets. DUMMYLOCAL: it verified with file-local helpers that
// take `const Mapping *pKey = &a_rMapping;` and pass `*pKey` (and the same for
// the item); rejected in review as dummy pointer locals.
void TGUIActionMap::AddActionMapping(TINT a_iDoodad, TUINT a_uiActions)
{
    TArray<Mapping>::Iterator it = FindDoodad(a_iDoodad);
    if (it != m_aMappings.End()) {
        (*it).m_uiActions |= a_uiActions;
    } else {
        Mapping oMapping;
        oMapping.m_iDoodad = a_iDoodad;
        oMapping.m_uiActions = a_uiActions;
        m_aMappings.Push(oMapping);
    }
}

TINT TGUIActionMap::FindMapping(TINT a_iDoodad) const
{
    TArray<Mapping>::Iterator it = const_cast<TGUIActionMap *>(this)->FindDoodad(a_iDoodad);
    if (it != m_aMappings.End())
        return (*it).m_uiActions;
    return 0;
}

// A stripped function's int-to-float constant comes before GetActionLabel's.
static TSTRIPPED TFLOAT TGUIActionMap_StrippedToFloat(TINT a_iValue) { return (TFLOAT)a_iValue; }

const TWCHAR *TGUIActionMap::GetActionLabel(TUINT a_uiActions) const
{
    if (a_uiActions != 0) {
        TFLOAT fActions = (TFLOAT)(TINT)a_uiActions;
        TINT iAction = (*(TINT *)&fActions >> 23) - 127;
        return m_apLabels[iAction];
    }
    return TNULL;
}
