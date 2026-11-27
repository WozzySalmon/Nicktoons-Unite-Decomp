// Stub written by tools/gen_class_stubs.py: only the registration of
// classes ANTWorldShader, ANTWorldMaterial and ANTWorldMesh: the TClass object, GetClass, the functions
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

class ANTWorldShader {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x18];
};

class ANTWorldMaterial : public TMaterial {
    TDECLARE_CLASS();

public:
    virtual ~ANTWorldMaterial();

    TUINT8 m_aUnk[0x58];
};

class ANTWorldMesh {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x10];
};

TDEFINE_CLASS_NORUNTIME(ANTWorldShader, TShader, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(ANTWorldMaterial, TMaterial, 0x10000, 1);

ANTWorldMaterial::~ANTWorldMaterial() {}

TDEFINE_CLASS_NORUNTIME(ANTWorldMesh, TMesh, 0x10000, 1);
