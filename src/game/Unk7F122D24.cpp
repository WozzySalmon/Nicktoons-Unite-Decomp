// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFxTorch: the TClass object, GetClass, the functions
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

class AFxTorch : public TStubBase18, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AFxTorch();

    AFxTorch() __asm__("fn_7F122DBC");

    TUINT8 m_aUnk[0xd4];
};

TClass *AFxTorch::GetClass() const { return &ms_oClass; }
TObject *AFxTorch::CreateTObject() { return new AFxTorch(); }
TObject *AFxTorch::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AFxTorch(); }
void AFxTorch::InitialiseClass() {}
void AFxTorch::DeinitialiseClass() {}
TClass AFxTorch::ms_oClass("AFxTorch", &ANTWorldEntity::ms_oClass, AFxTorch::CreateTObject, AFxTorch::CreateTObjectInPlace,
                       AFxTorch::InitialiseClass, AFxTorch::DeinitialiseClass, 0x10000,
                       sizeof(AFxTorch), 16);
