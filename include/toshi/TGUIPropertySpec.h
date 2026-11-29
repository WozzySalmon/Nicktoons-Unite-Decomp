#ifndef TOSHI_TGUIPROPERTYSPEC_H
#define TOSHI_TGUIPROPERTYSPEC_H

// A description of one property of a TGUIDeserialisable, as in OpenBarnyard's
// TGUI/TGUIPropertySpec.h. This unit only deletes the specs in a property set:
// the fields before the vtable pointer are left as an opaque placeholder. The
// destructor is virtual and lives in another unit (the vtable pointer is at
// 0x24 in the original).
class TGUIPropertySpec {
    TUINT8 m_aUnk[0x24]; // 0x0: the fields before the vtable pointer

public:
    virtual ~TGUIPropertySpec();
};

#endif
