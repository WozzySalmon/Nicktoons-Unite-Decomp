// Stub written by tools/gen_class_stubs.py: only the registration of
// class AJellyFishBehaviour: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AAIBehaviour {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~AAIBehaviour();
    static TClass ms_oClass;
};

class AJellyFishBehaviour : public AAIBehaviour {
    TDECLARE_CLASS();

public:
    virtual ~AJellyFishBehaviour();

    TUINT8 m_aUnk[0xdc];
};

TDEFINE_CLASS_EXTERN(AJellyFishBehaviour, AAIBehaviour, 0x10000, 16);

AJellyFishBehaviour::~AJellyFishBehaviour() {}
