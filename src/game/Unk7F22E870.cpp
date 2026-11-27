// Stub written by tools/gen_class_stubs.py: only the registration of
// class AParticleGravity: the TClass object, GetClass, the functions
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

class AParticleGravity : public AParticleAffector {
    TDECLARE_CLASS();

public:
    virtual ~AParticleGravity() {};

    AParticleGravity() __asm__("fn_7F22E8E0");

    TUINT8 m_aUnk[0x2c];
};

TClass *AParticleGravity::GetClass() const { return &ms_oClass; }
TObject *AParticleGravity::CreateTObject() { return (TObject *)new AParticleGravity(); }
TObject *AParticleGravity::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AParticleGravity(); }
void AParticleGravity::InitialiseClass() {}
void AParticleGravity::DeinitialiseClass() {}
TClass AParticleGravity::ms_oClass("AParticleGravity", &AParticleAffector::ms_oClass, AParticleGravity::CreateTObject, AParticleGravity::CreateTObjectInPlace,
                       AParticleGravity::InitialiseClass, AParticleGravity::DeinitialiseClass, 0x10000,
                       sizeof(AParticleGravity), 16);
