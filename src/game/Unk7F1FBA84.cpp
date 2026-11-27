// Stub written by tools/gen_class_stubs.py: only the registration of
// class AIceCube: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTWorldEntityStaticMesh {
public:
    static TClass ms_oClass;
};

// A base class with 0x18 bytes of data before TObject.
class TStubBase18 {
    TUINT8 m_aUnk[0x18];
};

class AIceCube : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AIceCube();

    AIceCube() __asm__("fn_7F1FC090");

    TUINT8 m_aUnk[0x234];
};

TClass *AIceCube::GetClass() const { return &ms_oClass; }
TObject *AIceCube::CreateTObject() { return new AIceCube(); }
TObject *AIceCube::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AIceCube(); }
void AIceCube::InitialiseClass() {}
void AIceCube::DeinitialiseClass() {}
TClass AIceCube::ms_oClass("AIceCube", &ANTWorldEntityStaticMesh::ms_oClass, AIceCube::CreateTObject, AIceCube::CreateTObjectInPlace,
                       AIceCube::InitialiseClass, AIceCube::DeinitialiseClass, 0x10000,
                       sizeof(AIceCube), 16);
