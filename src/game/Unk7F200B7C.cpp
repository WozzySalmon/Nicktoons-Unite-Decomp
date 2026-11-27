// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASBL1BoulderChaseState: the TClass object, GetClass, the functions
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

class ASBL1BoulderChaseState {
    TDECLARE_CLASS();

public:
    ASBL1BoulderChaseState() __asm__("fn_7F200BEC");

    TUINT8 m_aUnk[0x94];
};

TClass *ASBL1BoulderChaseState::GetClass() const { return &ms_oClass; }
TObject *ASBL1BoulderChaseState::CreateTObject() { return (TObject *)new ASBL1BoulderChaseState(); }
TObject *ASBL1BoulderChaseState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASBL1BoulderChaseState(); }
void ASBL1BoulderChaseState::InitialiseClass() {}
void ASBL1BoulderChaseState::DeinitialiseClass() {}
TClass ASBL1BoulderChaseState::ms_oClass("ASBL1BoulderChaseState", &AMiniGameState::ms_oClass, ASBL1BoulderChaseState::CreateTObject, ASBL1BoulderChaseState::CreateTObjectInPlace,
                       ASBL1BoulderChaseState::InitialiseClass, ASBL1BoulderChaseState::DeinitialiseClass, 0x0,
                       sizeof(ASBL1BoulderChaseState), 4);
