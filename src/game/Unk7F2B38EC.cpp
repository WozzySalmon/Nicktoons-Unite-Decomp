// Stub written by tools/gen_class_stubs.py: only the registration of
// class TVertexFactoryResource: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TVertexFactoryResourceInterface {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~TVertexFactoryResourceInterface();
    static TClass ms_oClass;
};

class TVertexFactoryResource : public TVertexFactoryResourceInterface {
    TDECLARE_CLASS();

public:
    virtual ~TVertexFactoryResource();

    TUINT8 m_aUnk[0x78];
};

TDEFINE_CLASS_EXTERN(TVertexFactoryResource, TVertexFactoryResourceInterface, 0x10000, 4);

TVertexFactoryResource::~TVertexFactoryResource() {}
