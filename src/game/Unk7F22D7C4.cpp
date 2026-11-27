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

    AParticleAttractor() __asm__("fn_7F22D834");

    TUINT8 m_aUnk[0x3c];
};

TClass *AParticleAttractor::GetClass() const { return &ms_oClass; }
TObject *AParticleAttractor::CreateTObject() { return (TObject *)new AParticleAttractor(); }
TObject *AParticleAttractor::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AParticleAttractor(); }
void AParticleAttractor::InitialiseClass() {}
void AParticleAttractor::DeinitialiseClass() {}
TClass AParticleAttractor::ms_oClass("AParticleAttractor", &AParticleAffector::ms_oClass, AParticleAttractor::CreateTObject, AParticleAttractor::CreateTObjectInPlace,
                       AParticleAttractor::InitialiseClass, AParticleAttractor::DeinitialiseClass, 0x10000,
                       sizeof(AParticleAttractor), 16);
