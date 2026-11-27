// Stub written by tools/gen_class_stubs.py: only the registration of
// classes TSceneObject and TNullSceneResource: the TClass object, GetClass, the functions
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

class TSceneObject : public TResource {
    TDECLARE_CLASS();

public:
    virtual ~TSceneObject();

    TSceneObject() __asm__("fn_7F2B1B80");

    TUINT8 m_aUnk[0x2c];
};

class TNullSceneResource : public TSceneObject {
    TDECLARE_CLASS();

public:
    virtual ~TNullSceneResource();

    TNullSceneResource() __asm__("fn_7F2B1DB4");

};

TClass *TSceneObject::GetClass() const { return &ms_oClass; }
TObject *TSceneObject::CreateTObject() { return (TObject *)new TSceneObject(); }
TObject *TSceneObject::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TSceneObject(); }
void TSceneObject::InitialiseClass() {}
void TSceneObject::DeinitialiseClass() {}
TClass TSceneObject::ms_oClass("TSceneObject", &TResource::ms_oClass, TSceneObject::CreateTObject, TSceneObject::CreateTObjectInPlace,
                       TSceneObject::InitialiseClass, TSceneObject::DeinitialiseClass, 0x10000,
                       sizeof(TSceneObject), 4);

TSceneObject::~TSceneObject() {}

TClass *TNullSceneResource::GetClass() const { return &ms_oClass; }
TObject *TNullSceneResource::CreateTObject() { return (TObject *)new TNullSceneResource(); }
TObject *TNullSceneResource::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) TNullSceneResource(); }
void TNullSceneResource::InitialiseClass() {}
void TNullSceneResource::DeinitialiseClass() {}
TClass TNullSceneResource::ms_oClass("TNullSceneResource", &TSceneObject::ms_oClass, TNullSceneResource::CreateTObject, TNullSceneResource::CreateTObjectInPlace,
                       TNullSceneResource::InitialiseClass, TNullSceneResource::DeinitialiseClass, 0x10000,
                       sizeof(TNullSceneResource), 4);

TNullSceneResource::~TNullSceneResource() {}
