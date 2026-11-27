// Stub written by tools/gen_class_stubs.py: only the registration of
// class TVertexFactoryResourceInterface: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TResource {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~TResource();
    static TClass ms_oClass;
};

class TVertexFactoryResourceInterface : public TResource {
    TDECLARE_CLASS();

public:
    virtual ~TVertexFactoryResourceInterface();

    TUINT8 m_aUnk[0x78];
};

TDEFINE_CLASS_NORUNTIME(TVertexFactoryResourceInterface, TResource, 0x10000, 1);

TVertexFactoryResourceInterface::~TVertexFactoryResourceInterface() {}
