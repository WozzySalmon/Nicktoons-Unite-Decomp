// Stub written by tools/gen_class_stubs.py: only the registration of
// class ANTGameState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AGameState {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~AGameState();
    static TClass ms_oClass;
};

class ANTGameState : public AGameState {
    TDECLARE_CLASS();

public:
    virtual ~ANTGameState();

    ANTGameState() __asm__("fn_7F012C20");

    TUINT8 m_aUnk[0x54];
};

TClass *ANTGameState::GetClass() const { return &ms_oClass; }
TObject *ANTGameState::CreateTObject() { return (TObject *)new ANTGameState(); }
TObject *ANTGameState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ANTGameState(); }
void ANTGameState::InitialiseClass() {}
void ANTGameState::DeinitialiseClass() {}
TClass ANTGameState::ms_oClass("ANTGameState", &AGameState::ms_oClass, ANTGameState::CreateTObject, ANTGameState::CreateTObjectInPlace,
                       ANTGameState::InitialiseClass, ANTGameState::DeinitialiseClass, 0x10000,
                       sizeof(ANTGameState), 4);

ANTGameState::~ANTGameState() {}
