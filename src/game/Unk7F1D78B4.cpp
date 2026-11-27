// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGoddardSlotSelect: the TClass object, GetClass, the functions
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

class AGoddardSlotSelect {
    TDECLARE_CLASS();

public:
    AGoddardSlotSelect() __asm__("fn_7F1D7924");

    TUINT8 m_aUnk[0x350];
};

TClass *AGoddardSlotSelect::GetClass() const { return &ms_oClass; }
TObject *AGoddardSlotSelect::CreateTObject() { return (TObject *)new AGoddardSlotSelect(); }
TObject *AGoddardSlotSelect::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGoddardSlotSelect(); }
void AGoddardSlotSelect::InitialiseClass() {}
void AGoddardSlotSelect::DeinitialiseClass() {}
TClass AGoddardSlotSelect::ms_oClass("AGoddardSlotSelect", &ANTGameState::ms_oClass, AGoddardSlotSelect::CreateTObject, AGoddardSlotSelect::CreateTObjectInPlace,
                       AGoddardSlotSelect::InitialiseClass, AGoddardSlotSelect::DeinitialiseClass, 0x0,
                       sizeof(AGoddardSlotSelect), 4);
