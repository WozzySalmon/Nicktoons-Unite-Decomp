// Stub written by tools/gen_class_stubs.py: only the registration of
// classes TShader, TMaterial and TMesh: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class TShader {
    TDECLARE_CLASS();

    TUINT8 m_aUnk[0x8];
};

class TMaterial : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~TMaterial();

    TUINT8 m_aUnk[0x44];
};

class TMesh : public TObject {
    TDECLARE_CLASS();

public:
    virtual ~TMesh() {};

    TUINT8 m_aUnk[0xc];
};

TDEFINE_CLASS_NORUNTIME(TShader, TObject, 0x10000, 1);

TDEFINE_CLASS_NORUNTIME(TMaterial, TObject, 0x10000, 1);

TMaterial::~TMaterial() {}

TDEFINE_CLASS_NORUNTIME(TMesh, TObject, 0x10000, 1);
