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

    TVertexPoolResource() __asm__("fn_7F2B5B24");

    TUINT8 m_aUnk[0x5c];
};

TClass *TVertexPoolResource::GetClass() const { return &ms_oClass; }
TObject *TVertexPoolResource::CreateTObject() { return (TObject *)new TVertexPoolResource(); }
TObject *TVertexPoolResource::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TVertexPoolResource(); }
void TVertexPoolResource::InitialiseClass() {}
void TVertexPoolResource::DeinitialiseClass() {}
TClass TVertexPoolResource::ms_oClass("TVertexPoolResource", &TVertexPoolResourceInterface::ms_oClass, TVertexPoolResource::CreateTObject, TVertexPoolResource::CreateTObjectInPlace,
                       TVertexPoolResource::InitialiseClass, TVertexPoolResource::DeinitialiseClass, 0x10000,
                       sizeof(TVertexPoolResource), 4);

TVertexPoolResource::~TVertexPoolResource() {}
