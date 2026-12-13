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
// The original materialises `it != End()` as a 0/1 value (subfic/adde/xori)
// before testing it; no iterator compare form tried gives that.
void TGUIActionMap::AddActionMapping(TINT a_iDoodad, TUINT a_uiActions)
{
    Mapping oKey;
    oKey.m_iDoodad = a_iDoodad;
    TArray<Mapping>::Iterator it = m_aMappings.Find(oKey);
    if (it != m_aMappings.End()) {
        (*it).m_uiActions |= a_uiActions;
        return;
    }
    Mapping oMapping;
    oMapping.m_iDoodad = a_iDoodad;
    oMapping.m_uiActions = a_uiActions;
    m_aMappings.Push(oMapping);
}

TINT TGUIActionMap::FindMapping(TINT a_iDoodad) const
{
    Mapping oKey;
    oKey.m_iDoodad = a_iDoodad;
    TArray<Mapping>::Iterator it = const_cast<TGUIActionMap *>(this)->m_aMappings.Find(oKey);
    if (it.Index() == m_aMappings.End().Index())
        return 0;
    return (*it).m_uiActions;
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
