// Stub written by tools/gen_class_stubs.py: only the registration of
// class AWaypointEntity: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTWorldEntity {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AWaypointEntity : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AWaypointEntity();

    AWaypointEntity() __asm__("fn_7F1AB65C");

    TUINT8 m_aUnk[0xc4];
};

TClass *AWaypointEntity::GetClass() const { return &ms_oClass; }
TObject *AWaypointEntity::CreateTObject() { return new AWaypointEntity(); }
TObject *AWaypointEntity::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AWaypointEntity(); }
void AWaypointEntity::InitialiseClass() {}
void AWaypointEntity::DeinitialiseClass() {}
TClass AWaypointEntity::ms_oClass("AWaypointEntity", &ANTWorldEntity::ms_oClass, AWaypointEntity::CreateTObject, AWaypointEntity::CreateTObjectInPlace,
                       AWaypointEntity::InitialiseClass, AWaypointEntity::DeinitialiseClass, 0x10000,
                       sizeof(AWaypointEntity), 16);
