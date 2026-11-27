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

    TUINT8 m_aUnk[0x8c];
};

TDEFINE_CLASS_EXTERN(ASBL1SandyEscortState, AMiniGameState, 0x0, 16);

ASBL1SandyEscortState::~ASBL1SandyEscortState() {}
