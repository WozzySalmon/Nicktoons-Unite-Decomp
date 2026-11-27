// Stub written by tools/gen_class_stubs.py: only the registration of
// class ASBL1SandyEscortState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AMiniGameState {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~AMiniGameState();
    static TClass ms_oClass;
};

class ASBL1SandyEscortState : public AMiniGameState {
    TDECLARE_CLASS();

public:
    virtual ~ASBL1SandyEscortState();

    ASBL1SandyEscortState() __asm__("fn_7F202048");

    TUINT8 m_aUnk[0x8c];
};

TClass *ASBL1SandyEscortState::GetClass() const { return &ms_oClass; }
TObject *ASBL1SandyEscortState::CreateTObject() { return (TObject *)new ASBL1SandyEscortState(); }
TObject *ASBL1SandyEscortState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ASBL1SandyEscortState(); }
void ASBL1SandyEscortState::InitialiseClass() {}
void ASBL1SandyEscortState::DeinitialiseClass() {}
TClass ASBL1SandyEscortState::ms_oClass("ASBL1SandyEscortState", &AMiniGameState::ms_oClass, ASBL1SandyEscortState::CreateTObject, ASBL1SandyEscortState::CreateTObjectInPlace,
                       ASBL1SandyEscortState::InitialiseClass, ASBL1SandyEscortState::DeinitialiseClass, 0x0,
                       sizeof(ASBL1SandyEscortState), 16);

ASBL1SandyEscortState::~ASBL1SandyEscortState() {}
