// Stub written by tools/gen_class_stubs.py: only the registration of
// class GCSaveLoadState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTGameState {
public:
    static TClass ms_oClass;
};

class GCSaveLoadState {
    TDECLARE_CLASS();

public:
    GCSaveLoadState() __asm__("fn_7F244468");

    TUINT8 m_aUnk[0x74];
};

TClass *GCSaveLoadState::GetClass() const { return &ms_oClass; }
TObject *GCSaveLoadState::CreateTObject() { return (TObject *)new GCSaveLoadState(); }
TObject *GCSaveLoadState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) GCSaveLoadState(); }
void GCSaveLoadState::InitialiseClass() {}
void GCSaveLoadState::DeinitialiseClass() {}
TClass GCSaveLoadState::ms_oClass("GCSaveLoadState", &ANTGameState::ms_oClass, GCSaveLoadState::CreateTObject, GCSaveLoadState::CreateTObjectInPlace,
                       GCSaveLoadState::InitialiseClass, GCSaveLoadState::DeinitialiseClass, 0x10000,
                       sizeof(GCSaveLoadState), 4);
