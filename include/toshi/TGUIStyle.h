#ifndef TOSHI_TGUISTYLE_H
#define TOSHI_TGUISTYLE_H

#include "toshi/TGUIDeserialisable.h"
#include "toshi/TNodeList.h"

// A style instance of the TGUIManager (OpenBarnyard's TGUI/TGUIStyle.h).
// It is stored in the manager's TNodeList; only the parts TGUIStyleBlock
// uses are declared here.
class TGUIStyle : public TGUIDeserialisable, public TNodeList<TGUIStyle>::TNode {
public:
    static TClass ms_oClass;

    const TPString8 &GetName() const { return m_strName; }

private:
    TUINT8 m_aUnk10[0x8]; // 0x10..0x17
    TPString8 m_strName;   // 0x18: TGUIDeserialisable::Serialise reads it
};

#endif
