// Stub written by tools/gen_class_stubs.py: only the registration of
// class ALoadingScreenState: the TClass object, GetClass, the functions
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

class ALoadingScreenState : public ANTGameState {
    TDECLARE_CLASS();

public:
    virtual ~ALoadingScreenState();

    TUINT8 m_aUnk[0xdc];
};

TDEFINE_CLASS_EXTERN(ALoadingScreenState, ANTGameState, 0x10000, 4);

ALoadingScreenState::~ALoadingScreenState() {}
