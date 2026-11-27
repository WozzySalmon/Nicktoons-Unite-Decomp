// Stub written by tools/gen_class_stubs.py: only the registration of
// class ATimmyBehaviour: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class APlayerBehaviour {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~APlayerBehaviour();
    static TClass ms_oClass;
};

class ATimmyBehaviour : public APlayerBehaviour {
    TDECLARE_CLASS();

public:
    virtual ~ATimmyBehaviour();

    TUINT8 m_aUnk[0x110c];
};

TDEFINE_CLASS_EXTERN(ATimmyBehaviour, APlayerBehaviour, 0x10000, 16);

ATimmyBehaviour::~ATimmyBehaviour() {}
