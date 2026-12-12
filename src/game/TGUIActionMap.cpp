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

struct MappingSortResults {
    TINT operator()(const TGUIActionMap::Mapping &a_rFirst, const TGUIActionMap::Mapping &a_rSecond) const
    {
        return a_rFirst.m_iDoodad - a_rSecond.m_iDoodad;
    }
};

// The first mapping with the given doodad, or the end of the array.
static inline TArray<TGUIActionMap::Mapping>::Iterator FindMappingIterator(const TArray<TGUIActionMap::Mapping> &a_rMappings, const TGUIActionMap::Mapping &a_rKey)
{
    TINT iLow = 0;
    TINT iHigh = a_rMappings.Size() - 1;
    while (iLow <= iHigh) {
        TINT iMiddle = (iLow + iHigh) / 2;
        TINT iCompare = -MappingSortResults()(a_rMappings[iMiddle], a_rKey);
        if (iCompare < 0)
            iHigh = iMiddle - 1;
        else if (iCompare > 0)
            iLow = iMiddle + 1;
        else {
            for (iMiddle--; iMiddle >= iLow && MappingSortResults()(a_rMappings[iMiddle], a_rKey) == 0; iMiddle--)
                ;
            TArray<TGUIActionMap::Mapping>::Iterator itFound;
            itFound.m_poArray = const_cast<TArray<TGUIActionMap::Mapping> *>(&a_rMappings);
            itFound.m_iIndex = iMiddle + 1;
            return itFound;
        }
    }
    return a_rMappings.End();
}

void TGUIActionMap::AddActionMapping(TINT a_iDoodad, TUINT a_uiActions)
{
    Mapping oKey;
    oKey.m_iDoodad = a_iDoodad;
    TArray<Mapping>::Iterator it = FindMappingIterator(m_aMappings, oKey);
    if (it != m_aMappings.End()) {
        (*it).m_uiActions |= a_uiActions;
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
    Mapping oKey;
    oKey.m_iDoodad = a_iDoodad;
    TArray<Mapping>::Iterator it = FindMappingIterator(m_aMappings, oKey);
    if (it == m_aMappings.End())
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
