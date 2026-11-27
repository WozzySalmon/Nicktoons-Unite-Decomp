// Stub written by tools/gen_class_stubs.py: only the registration of
// class ADPL1RatCatchingState: the TClass object, GetClass, the functions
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

class ADPL1RatCatchingState : public AMiniGameState {
    TDECLARE_CLASS();

public:
    virtual ~ADPL1RatCatchingState();

    ADPL1RatCatchingState() __asm__("fn_7F2004DC");

    TUINT8 m_aUnk[0x16c];
};

TClass *ADPL1RatCatchingState::GetClass() const { return &ms_oClass; }
TObject *ADPL1RatCatchingState::CreateTObject() { return (TObject *)new ADPL1RatCatchingState(); }
TObject *ADPL1RatCatchingState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) ADPL1RatCatchingState(); }
void ADPL1RatCatchingState::InitialiseClass() {}
void ADPL1RatCatchingState::DeinitialiseClass() {}
TClass ADPL1RatCatchingState::ms_oClass("ADPL1RatCatchingState", &AMiniGameState::ms_oClass, ADPL1RatCatchingState::CreateTObject, ADPL1RatCatchingState::CreateTObjectInPlace,
                       ADPL1RatCatchingState::InitialiseClass, ADPL1RatCatchingState::DeinitialiseClass, 0x0,
                       sizeof(ADPL1RatCatchingState), 4);

ADPL1RatCatchingState::~ADPL1RatCatchingState() {}
