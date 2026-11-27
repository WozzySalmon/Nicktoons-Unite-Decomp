// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AStaticInstanceShader, AStaticInstanceMaterial and AStaticInstanceMesh: the TClass object, GetClass, the functions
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

class AStaticInstanceShader {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0xc];
};

class AStaticInstanceMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual ~AStaticInstanceMaterial();

    TUINT8 m_aUnk[0x58];
};

class AStaticInstanceMesh {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x10];
};

TDEFINE_CLASS_NORUNTIME(AStaticInstanceShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(AStaticInstanceMaterial, TMaterial, 0x10000, 1);

AStaticInstanceMaterial::~AStaticInstanceMaterial() {}

TDEFINE_CLASS_NORUNTIME(AStaticInstanceMesh, TMesh, 0x10000, 1);
