// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASBL1RebelFindingState: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AMiniGameState {
public:
    static TClass ms_oClass;
};

class ASBL1RebelFindingState {
    TDECLARE_CLASS();

public:
    ASBL1RebelFindingState() __asm__("fn_7F201818");

    TUINT8 m_aUnk[0xf8];
};

TClass *ASBL1RebelFindingState::GetClass() const { return &ms_oClass; }
TObject *ASBL1RebelFindingState::CreateTObject() { return (TObject *)new ASBL1RebelFindingState(); }
TObject *ASBL1RebelFindingState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASBL1RebelFindingState(); }
void ASBL1RebelFindingState::InitialiseClass() {}
void ASBL1RebelFindingState::DeinitialiseClass() {}
TClass ASBL1RebelFindingState::ms_oClass("ASBL1RebelFindingState", &AMiniGameState::ms_oClass, ASBL1RebelFindingState::CreateTObject, ASBL1RebelFindingState::CreateTObjectInPlace,
                       ASBL1RebelFindingState::InitialiseClass, ASBL1RebelFindingState::DeinitialiseClass, 0x10000,
                       sizeof(ASBL1RebelFindingState), 4);
