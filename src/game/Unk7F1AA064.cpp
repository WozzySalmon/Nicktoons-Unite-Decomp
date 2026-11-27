// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFxGlow: the TClass object, GetClass, the functions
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

class AFxGlow : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AFxGlow();

    AFxGlow() __asm__("fn_7F1AA0FC");

    TUINT8 m_aUnk[0xf4];
};

TClass *AFxGlow::GetClass() const { return &ms_oClass; }
TObject *AFxGlow::CreateTObject() { return new AFxGlow(); }
TObject *AFxGlow::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AFxGlow(); }
void AFxGlow::InitialiseClass() {}
void AFxGlow::DeinitialiseClass() {}
TClass AFxGlow::ms_oClass("AFxGlow", &ANTWorldEntityStaticMesh::ms_oClass, AFxGlow::CreateTObject, AFxGlow::CreateTObjectInPlace,
                       AFxGlow::InitialiseClass, AFxGlow::DeinitialiseClass, 0x10000,
                       sizeof(AFxGlow), 16);
