#ifndef TOSHI_TGUICOMPONENTINFO_H
#define TOSHI_TGUICOMPONENTINFO_H

#include "toshi/TArray.h"
#include "toshi/TNodeList.h"
#include "toshi/TPString8.h"

// Description of a TGUIComponent class (OpenBarnyard's
// TGUI/TGUIComponentInfo.h). Each component class has a static instance,
// registered with the TGUIManager: its name (the "type" of component blocks),
// a label and the names of its elements.
class TGUIComponentInfo : public TNodeList<TGUIComponentInfo>::TNode {
public:
    TGUIComponentInfo();
    ~TGUIComponentInfo();

    // Unregisters the class and releases its data.
    void Clear();

    // Sets the name and finds the TClass with that name.
    void SetComponentName(const TPString8 &a_rcName);
    void SetComponentLabel(const TPString8 &a_rcLabel);
    void AddElementName(const TPString8 &a_rcName);

    const TPString8 &GetComponentName() const { return m_strComponentName; }
    const TPString8 &GetComponentLabel() const { return m_strComponentLabel; }
    const TClass *GetTClass() const { return m_pClass; }
    TINT GetElementCount() const { return m_aElementNames.Size(); }
    const TPString8 &GetElementName(TINT a_iIndex) const { return m_aElementNames[a_iIndex]; }

private:
    TPString8 m_strComponentName;        // 0x0C
    TPString8 m_strComponentLabel;       // 0x10
    const TClass *m_pClass;              // 0x14
    TArray<TPString8> m_aElementNames;   // 0x18
    // 0x28: no code in the game reads or writes it, but every component
    // class's static info takes 0x2C bytes of .bss.
    TINT m_iUnk28;
};

#endif
