#ifndef TOSHI_TGUILAYOUTMANAGER_H
#define TOSHI_TGUILAYOUTMANAGER_H

#include "toshi/TGUIDeserialisable.h"
#include "toshi/TNodeList.h"

class TGUIWidget;

// OpenBarnyard's TGUILayoutManager.cpp declares TGUILayoutInfo next to the
// manager: one entry in TGUIManager's list of layout types. The two pooled
// strings here are released by its destructor; the other fields (the class
// and its property set) are not touched by this unit.
class TGUILayoutInfo : public TNodeList<TGUILayoutInfo>::TNode {
public:
    ~TGUILayoutInfo();

    TPString8 m_strName;  // 0xC
    TPString8 m_strLabel; // 0x10
};

// OpenBarnyard's TGUILayoutManager: the base of the objects that arrange a
// widget's children (the "layout" block). The virtual slots after the
// inherited TGUIDeserialisable ones are Clone, DoPack and DoLayout; this
// class is abstract, so its create functions return TNULL. The code is in
// src/toshi/TGUILayoutManager.cpp.
class TGUILayoutManager : public TGUIDeserialisable {
    TDECLARE_CLASS();

public:
    virtual ~TGUILayoutManager();

    virtual TBOOL Deserialise(const PProperties *a_pProperties);
    virtual TBOOL Serialise(PProperties *a_pProperties);

    virtual PropertySet *GetPropertyInfoSet() const;
    virtual PropertySet *GetPropertyInfoOrderedSet() const;

    virtual TGUILayoutManager *Clone() const = 0;
    virtual void DoPack(TGUIWidget *a_pWidget) = 0;
    virtual void DoLayout(TGUIWidget *a_pWidget, TINT &a_rWidth, TINT &a_rHeight) = 0;

    TUINT32 m_uiUnk4; // 0x4: the class size is 8 in the original
};

#endif
