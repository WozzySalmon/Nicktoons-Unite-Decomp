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

    TUINT8 m_aUnk[0x16c];
};

TDEFINE_CLASS_EXTERN(ADPL1RatCatchingState, AMiniGameState, 0x0, 4);

ADPL1RatCatchingState::~ADPL1RatCatchingState() {}
