// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ASkinShader, ASkinMaterial and ASkinMesh: the TClass object, GetClass, the functions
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

class ASkinShader {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x2c];
};

class ASkinMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual ~ASkinMaterial();

    TUINT8 m_aUnk[0x54];
};

class ASkinMesh {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x1c];
};

TDEFINE_CLASS_NORUNTIME(ASkinShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(ASkinMaterial, TMaterial, 0x10000, 1);

ASkinMaterial::~ASkinMaterial() {}

TDEFINE_CLASS_NORUNTIME(ASkinMesh, TMesh, 0x10000, 1);
