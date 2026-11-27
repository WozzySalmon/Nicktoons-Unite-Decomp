// Stub written by tools/gen_class_stubs.py: only the registration of
// class AGUIInputContext: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TGUIInputContext {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~TGUIInputContext();
    static TClass ms_oClass;
};

class AGUIInputContext : public TGUIInputContext {
    TDECLARE_CLASS();

public:
    virtual ~AGUIInputContext();

    AGUIInputContext() __asm__("fn_7F034F04");

    TUINT8 m_aUnk[0x24];
};

TClass *AGUIInputContext::GetClass() const { return &ms_oClass; }
TObject *AGUIInputContext::CreateTObject() { return (TObject *)new AGUIInputContext(); }
TObject *AGUIInputContext::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AGUIInputContext(); }
void AGUIInputContext::InitialiseClass() {}
void AGUIInputContext::DeinitialiseClass() {}
TClass AGUIInputContext::ms_oClass("AGUIInputContext", &TGUIInputContext::ms_oClass, AGUIInputContext::CreateTObject, AGUIInputContext::CreateTObjectInPlace,
                       AGUIInputContext::InitialiseClass, AGUIInputContext::DeinitialiseClass, 0x10000,
                       sizeof(AGUIInputContext), 4);

AGUIInputContext::~AGUIInputContext() {}
