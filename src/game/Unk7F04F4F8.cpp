// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AFXShader, AFXMaterial and AFXMesh: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TShader {
public:
    static TClass ms_oClass;
};

class TMaterial {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~TMaterial();
    static TClass ms_oClass;
};

class TMesh {
public:
    static TClass ms_oClass;
};

class AFXShader {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x2c];
};

class AFXMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual ~AFXMaterial();

    TUINT8 m_aUnk[0x50];
};

class AFXMesh {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x1c];
};

TDEFINE_CLASS_NORUNTIME(AFXShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(AFXMaterial, TMaterial, 0x10000, 1);

AFXMaterial::~AFXMaterial() {}

TDEFINE_CLASS_NORUNTIME(AFXMesh, TMesh, 0x10000, 1);
