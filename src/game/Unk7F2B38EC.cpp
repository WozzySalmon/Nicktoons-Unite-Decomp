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

    TVertexFactoryResource() __asm__("fn_7F2B58B4");

    TUINT8 m_aUnk[0x78];
};

TClass *TVertexFactoryResource::GetClass() const { return &ms_oClass; }
TObject *TVertexFactoryResource::CreateTObject() { return (TObject *)new TVertexFactoryResource(); }
TObject *TVertexFactoryResource::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TVertexFactoryResource(); }
void TVertexFactoryResource::InitialiseClass() {}
void TVertexFactoryResource::DeinitialiseClass() {}
TClass TVertexFactoryResource::ms_oClass("TVertexFactoryResource", &TVertexFactoryResourceInterface::ms_oClass, TVertexFactoryResource::CreateTObject, TVertexFactoryResource::CreateTObjectInPlace,
                       TVertexFactoryResource::InitialiseClass, TVertexFactoryResource::DeinitialiseClass, 0x10000,
                       sizeof(TVertexFactoryResource), 4);

TVertexFactoryResource::~TVertexFactoryResource() {}
