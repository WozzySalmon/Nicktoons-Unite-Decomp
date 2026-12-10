#ifndef TOSHI_TGUIACTIONMAP_H
#define TOSHI_TGUIACTIONMAP_H

#include "toshi/TArray.h"
#include "toshi/TObject.h"

// Maps the doodads (buttons) of the input devices to the actions of the GUI.
// As in OpenBarnyard's TGUI/TGUIActionMap.h; the table of labels is left
// uninitialised in this game (the create function doesn't set it). 0x94 bytes.
class TGUIActionMap : public TObject {
    TDECLARE_CLASS();

public:
    struct Mapping {
        Mapping() {}
        TINT m_iDoodad;   // 0x0
        TUINT m_uiActions; // 0x4
        ~Mapping() {}
    };

    TGUIActionMap();
    virtual ~TGUIActionMap();

    void AddActionMapping(TINT a_iDoodad, TUINT a_uiActions);
    TINT FindMapping(TINT a_iDoodad) const;
    const TWCHAR *GetActionLabel(TUINT a_uiActions) const;

private:
    TArray<Mapping> m_aMappings;         // 0x4
    const TWCHAR *m_apLabels[32];        // 0x14
};

#endif
