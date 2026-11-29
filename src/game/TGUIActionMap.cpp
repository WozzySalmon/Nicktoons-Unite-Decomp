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

void TGUIActionMap::AddActionMapping(TINT a_iDoodad, TUINT a_uiActions)
{
    TINT iIndex = FindMapping(a_iDoodad);
    if (iIndex != -1) {
        m_aMappings[iIndex].m_uiActions |= a_uiActions;
        return;
    }

    TINT iLow = 0;
    TINT iHigh = m_aMappings.Size() - 1;
    while (iLow <= iHigh) {
        TINT iMiddle = (iLow + iHigh) / 2;
        TINT iCompare = a_iDoodad - m_aMappings[iMiddle].m_iDoodad;
        if (iCompare < 0)
            iHigh = iMiddle - 1;
        else {
            iLow = iMiddle + 1;
            if (iCompare == 0) {
                while (iLow <= iHigh && m_aMappings[iLow].m_iDoodad == a_iDoodad)
                    iLow++;
                break;
            }
        }
    }

    Mapping oMapping;
    oMapping.m_iDoodad = a_iDoodad;
    oMapping.m_uiActions = a_uiActions;
    m_aMappings.InsertBefore(TArray<Mapping>::Iterator(iLow, &m_aMappings), oMapping);
}

TINT TGUIActionMap::FindMapping(TINT a_iDoodad) const
{
    TINT iLow = 0;
    TINT iHigh = m_aMappings.Size() - 1;
    while (iLow <= iHigh) {
        TINT iMiddle = (iLow + iHigh) / 2;
        TINT iCompare = a_iDoodad - m_aMappings[iMiddle].m_iDoodad;
        if (iCompare < 0)
            iHigh = iMiddle - 1;
        else if (iCompare > 0)
            iLow = iMiddle + 1;
        else {
            while (iMiddle - 1 >= iLow && m_aMappings[iMiddle - 1].m_iDoodad == a_iDoodad)
                iMiddle--;
            return iMiddle;
        }
    }
    return -1;
}

const TWCHAR *TGUIActionMap::GetActionLabel(TUINT a_uiActions) const
{
    if (!a_uiActions)
        return TNULL;

    TINT iAction = 31;
    while (!(a_uiActions & (1U << iAction)))
        iAction--;
    return m_apLabels[iAction];
}
