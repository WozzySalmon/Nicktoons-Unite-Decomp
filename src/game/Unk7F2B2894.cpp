// Stub written by tools/gen_class_stubs.py: only the registration of
// class TIndexPoolResource: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TIndexPoolResourceInterface {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~TIndexPoolResourceInterface();
    static TClass ms_oClass;
};

class TIndexPoolResource : public TIndexPoolResourceInterface {
    TDECLARE_CLASS();

public:
    virtual ~TIndexPoolResource();

    TIndexPoolResource() __asm__("fn_7F2B2904");

    TUINT8 m_aUnk[0x38];
};

TClass *TIndexPoolResource::GetClass() const { return &ms_oClass; }
TObject *TIndexPoolResource::CreateTObject() { return (TObject *)new TIndexPoolResource(); }
TObject *TIndexPoolResource::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TIndexPoolResource(); }
void TIndexPoolResource::InitialiseClass() {}
void TIndexPoolResource::DeinitialiseClass() {}
TClass TIndexPoolResource::ms_oClass("TIndexPoolResource", &TIndexPoolResourceInterface::ms_oClass, TIndexPoolResource::CreateTObject, TIndexPoolResource::CreateTObjectInPlace,
                       TIndexPoolResource::InitialiseClass, TIndexPoolResource::DeinitialiseClass, 0x10000,
                       sizeof(TIndexPoolResource), 4);

TIndexPoolResource::~TIndexPoolResource() {}
