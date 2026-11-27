// Stub written by tools/gen_class_stubs.py: only the registration of
// class AParticleAttractor: the TClass object, GetClass, the functions
// the TClass is built from and the destructor (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AParticleAffector {
public:
    virtual TClass *GetClass() const;
    virtual void Delete();
    virtual ~AParticleAffector();
    static TClass ms_oClass;
};

class AParticleAttractor : public AParticleAffector {
    TDECLARE_CLASS();

public:
    virtual ~AParticleAttractor() {};

    TUINT8 m_aUnk[0x3c];
};

TDEFINE_CLASS_EXTERN(AParticleAttractor, AParticleAffector, 0x10000, 16);
