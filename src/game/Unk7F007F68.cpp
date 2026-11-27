// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFrontEndPreLevelMovieState: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AFrontEndState {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~AFrontEndState();
    static TClass ms_oClass;
};

class AFrontEndPreLevelMovieState : public AFrontEndState {
    TDECLARE_CLASS();

public:
    virtual ~AFrontEndPreLevelMovieState();

    AFrontEndPreLevelMovieState(TINT a_iUnk = 0) __asm__("fn_7F007FE0");

    TUINT8 m_aUnk[0x6c];
};

TClass *AFrontEndPreLevelMovieState::GetClass() const { return &ms_oClass; }
TObject *AFrontEndPreLevelMovieState::CreateTObject() { return (TObject *)new AFrontEndPreLevelMovieState(); }
TObject *AFrontEndPreLevelMovieState::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AFrontEndPreLevelMovieState(); }
void AFrontEndPreLevelMovieState::InitialiseClass() {}
void AFrontEndPreLevelMovieState::DeinitialiseClass() {}
TClass AFrontEndPreLevelMovieState::ms_oClass("AFrontEndPreLevelMovieState", &AFrontEndState::ms_oClass, AFrontEndPreLevelMovieState::CreateTObject, AFrontEndPreLevelMovieState::CreateTObjectInPlace,
                       AFrontEndPreLevelMovieState::InitialiseClass, AFrontEndPreLevelMovieState::DeinitialiseClass, 0x10000,
                       sizeof(AFrontEndPreLevelMovieState), 4);

AFrontEndPreLevelMovieState::~AFrontEndPreLevelMovieState() {}
