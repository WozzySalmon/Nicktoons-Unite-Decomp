#ifndef TOSHI_TGUIACTIONMAP_H
#define TOSHI_TGUIACTIONMAP_H

#include "toshi/TSortedArray.h"
#include "toshi/TObject.h"

// Maps the doodads (buttons) of the input devices to the actions of the GUI.
// As in OpenBarnyard's TGUI/TGUIActionMap.h; the table of labels is left
// uninitialised in this game (the create function doesn't set it). 0x94 bytes.
class TGUIActionMap : public TObject {
    TDECLARE_CLASS();

public:
    struct Mapping {
        Mapping() {}
        // Member by member: the original copies one word at a time when
        // TSortedArray moves the items.
        Mapping &operator=(const Mapping &a_rOther)
        {
            m_iDoodad = a_rOther.m_iDoodad;
            m_uiActions = a_rOther.m_uiActions;
            return *this;
        }
        TINT m_iDoodad;   // 0x0
        TUINT m_uiActions; // 0x4
        ~Mapping() {}
    };

    struct MappingSortResults {
        TINT operator()(const Mapping &a_rFirst, const Mapping &a_rSecond) const
        {
            return a_rFirst.m_iDoodad - a_rSecond.m_iDoodad;
        }
    };

    TGUIActionMap();
    virtual ~TGUIActionMap();

    void AddActionMapping(TINT a_iDoodad, TUINT a_uiActions);
    TINT FindMapping(TINT a_iDoodad) const;
    const TWCHAR *GetActionLabel(TUINT a_uiActions) const;

private:
    // The mapping of a doodad, or End(). The key is a local of this inline,
    // so its stack slot comes after the caller's iterator (FindMapping).
    // TSTRIPPED, defined after the class: the unit emits the vtable and so
    // would write out a copy the original doesn't have.
    TSTRIPPED TArray<Mapping>::Iterator FindDoodad(TINT a_iDoodad);

    TSortedArray<Mapping, MappingSortResults> m_aMappings;     // 0x4
    const TWCHAR *m_apLabels[32];        // 0x14
};

inline TArray<TGUIActionMap::Mapping>::Iterator TGUIActionMap::FindDoodad(TINT a_iDoodad)
{
    Mapping oKey;
    oKey.m_iDoodad = a_iDoodad;
    return m_aMappings.Find(oKey);
}

#endif
