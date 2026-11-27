// Stub written by tools/gen_class_stubs.py: only the registration of
// class ANTWorldGameState: the TClass object, GetClass, the functions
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

class ANTWorldGameState {
    TDECLARE_CLASS();

public:
    ANTWorldGameState() __asm__("fn_7F06F474");

    TUINT8 m_aUnk[0x58];
};

TClass *ANTWorldGameState::GetClass() const { return &ms_oClass; }
TObject *ANTWorldGameState::CreateTObject() { return (TObject *)new ANTWorldGameState(); }
TObject *ANTWorldGameState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANTWorldGameState(); }
void ANTWorldGameState::InitialiseClass() {}
void ANTWorldGameState::DeinitialiseClass() {}
TClass ANTWorldGameState::ms_oClass("ANTWorldGameState", &ANTGameState::ms_oClass, ANTWorldGameState::CreateTObject, ANTWorldGameState::CreateTObjectInPlace,
                       ANTWorldGameState::InitialiseClass, ANTWorldGameState::DeinitialiseClass, 0x10000,
                       sizeof(ANTWorldGameState), 4);
