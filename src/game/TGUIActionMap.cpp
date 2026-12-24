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

// The search and insert are the keyed array's (OpenBarnyard writes them out).
// The insert is in the else branch: the condition's End() temporaries are
// still live there, so the insertion's iterators get new stack slots.
void TGUIActionMap::AddActionMapping(TINT a_iDoodad, TUINT a_uiActions)
{
    MappingArray::Iterator it = m_aMappings.FindKey(a_iDoodad);
    if (it != m_aMappings.End())
        (*it).m_Value |= a_uiActions;
    else
        m_aMappings.Add(a_iDoodad, a_uiActions);
}

TINT TGUIActionMap::FindMapping(TINT a_iDoodad) const
{
    MappingArray::Iterator it = const_cast<TGUIActionMap *>(this)->m_aMappings.FindKey(a_iDoodad);
    if (it != m_aMappings.End())
        return (*it).m_Value;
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
