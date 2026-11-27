// Stub written by tools/gen_class_stubs.py: only the registration of
// classes AWorldShader, AWorldMaterial and AWorldMesh: the TClass object, GetClass, the functions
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

class AWorldShader {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x18];
};

class AWorldMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual ~AWorldMaterial();

    TUINT8 m_aUnk[0x58];
};

class AWorldMesh {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x10];
};

TDEFINE_CLASS_NORUNTIME(AWorldShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(AWorldMaterial, TMaterial, 0x10000, 1);

AWorldMaterial::~AWorldMaterial() {}

TDEFINE_CLASS_NORUNTIME(AWorldMesh, TMesh, 0x10000, 1);
