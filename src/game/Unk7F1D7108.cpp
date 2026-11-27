// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGoddardSaveState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class ANTGameState {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~ANTGameState();
    static TClass ms_oClass;
};

class AGoddardSaveState : public ANTGameState {
    TDECLARE_CLASS();

public:
    virtual ~AGoddardSaveState();

    AGoddardSaveState() __asm__("fn_7F1D72D8");

    TUINT8 m_aUnk[0x68];
};

TClass *AGoddardSaveState::GetClass() const { return &ms_oClass; }
TObject *AGoddardSaveState::CreateTObject() { return (TObject *)new AGoddardSaveState(); }
TObject *AGoddardSaveState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGoddardSaveState(); }
void AGoddardSaveState::InitialiseClass() {}
void AGoddardSaveState::DeinitialiseClass() {}
TClass AGoddardSaveState::ms_oClass("AGoddardSaveState", &ANTGameState::ms_oClass, AGoddardSaveState::CreateTObject, AGoddardSaveState::CreateTObjectInPlace,
                       AGoddardSaveState::InitialiseClass, AGoddardSaveState::DeinitialiseClass, 0x0,
                       sizeof(AGoddardSaveState), 4);

AGoddardSaveState::~AGoddardSaveState() {}
