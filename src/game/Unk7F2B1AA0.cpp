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

    TUINT8 m_aUnk[0x2c];
};

class TNullSceneResource : public TSceneObject {
    TDECLARE_CLASS();

public:
    virtual ~TNullSceneResource();

};

TDEFINE_CLASS_EXTERN(TSceneObject, TResource, 0x10000, 4);

TSceneObject::~TSceneObject() {}

TDEFINE_CLASS_EXTERN(TNullSceneResource, TSceneObject, 0x10000, 4);

TNullSceneResource::~TNullSceneResource() {}
