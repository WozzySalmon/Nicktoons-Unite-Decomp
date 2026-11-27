// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ALineShader, ALineMaterial and ALineMesh: the TClass object, GetClass, the functions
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

class ALineShader {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0xc];
};

class ALineMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual ~ALineMaterial();

    TUINT8 m_aUnk[0x44];
};

class ALineMesh {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0xc];
};

TDEFINE_CLASS_NORUNTIME(ALineShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(ALineMaterial, TMaterial, 0x10000, 1);

ALineMaterial::~ALineMaterial() {}

TDEFINE_CLASS_NORUNTIME(ALineMesh, TMesh, 0x10000, 1);
