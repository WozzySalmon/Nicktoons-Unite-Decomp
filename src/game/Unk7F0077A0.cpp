// Stub written by tools/gen_class_stubs.py: only the registration of
// class AFrontEndMovieState: the TClass object, GetClass, the functions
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

class AFrontEndMovieState : public AFrontEndState {
    TDECLARE_CLASS();

public:
    virtual ~AFrontEndMovieState();

    TUINT8 m_aUnk[0x64];
};

TDEFINE_CLASS_EXTERN(AFrontEndMovieState, AFrontEndState, 0x10000, 4);

AFrontEndMovieState::~AFrontEndMovieState() {}
