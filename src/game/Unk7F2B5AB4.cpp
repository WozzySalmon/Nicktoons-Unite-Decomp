// Stub written by tools/gen_class_stubs.py: only the registration of
// class TVertexPoolResource: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TVertexPoolResourceInterface {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~TVertexPoolResourceInterface();
    static TClass ms_oClass;
};

class TVertexPoolResource : public TVertexPoolResourceInterface {
    TDECLARE_CLASS();

public:
    virtual ~TVertexPoolResource();

    TUINT8 m_aUnk[0x5c];
};

TDEFINE_CLASS_EXTERN(TVertexPoolResource, TVertexPoolResourceInterface, 0x10000, 4);

TVertexPoolResource::~TVertexPoolResource() {}
