// Stub written by tools/gen_class_stubs.py: only the registration of
// class TIndexFactoryResource: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TIndexFactoryResourceInterface {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~TIndexFactoryResourceInterface();
    static TClass ms_oClass;
};

class TIndexFactoryResource : public TIndexFactoryResourceInterface {
    TDECLARE_CLASS();

public:
    virtual ~TIndexFactoryResource();

    TUINT8 m_aUnk[0x38];
};

TDEFINE_CLASS_EXTERN(TIndexFactoryResource, TIndexFactoryResourceInterface, 0x10000, 4);

TIndexFactoryResource::~TIndexFactoryResource() {}
