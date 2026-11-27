// Stub written by tools/gen_class_stubs.py: only the registration of
// class ANTWorldEntityStaticMesh: the TClass object, GetClass, the functions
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

class ANTWorldEntityStaticMesh : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~ANTWorldEntityStaticMesh();

    ANTWorldEntityStaticMesh() __asm__("fn_7F086CFC");

    TUINT8 m_aUnk[0xe4];
};

TClass *ANTWorldEntityStaticMesh::GetClass() const { return &ms_oClass; }
TObject *ANTWorldEntityStaticMesh::CreateTObject() { return new ANTWorldEntityStaticMesh(); }
TObject *ANTWorldEntityStaticMesh::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ANTWorldEntityStaticMesh(); }
void ANTWorldEntityStaticMesh::InitialiseClass() {}
void ANTWorldEntityStaticMesh::DeinitialiseClass() {}
TClass ANTWorldEntityStaticMesh::ms_oClass("ANTWorldEntityStaticMesh", &ANTWorldEntity::ms_oClass, ANTWorldEntityStaticMesh::CreateTObject, ANTWorldEntityStaticMesh::CreateTObjectInPlace,
                       ANTWorldEntityStaticMesh::InitialiseClass, ANTWorldEntityStaticMesh::DeinitialiseClass, 0x10000,
                       sizeof(ANTWorldEntityStaticMesh), 16);
