// Stub written by tools/gen_class_stubs.py: only the registration of
// class AJellyFishHarvester: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemyBoss {
public:
    static TClass ms_oClass;
};

// A base class with 0x28 bytes of data before TObject.
class TStubBase28 {
    TUINT8 m_aUnk[0x28];
};

class AJellyFishHarvester : public TStubBase28, public TObject {
    TDECLARE_CLASS();

public:
    virtual ~AJellyFishHarvester();

    AJellyFishHarvester() __asm__("fn_7F0E2690");

    TUINT8 m_aUnk[0x544];
};

TClass *AJellyFishHarvester::GetClass() const { return &ms_oClass; }
TObject *AJellyFishHarvester::CreateTObject() { return new AJellyFishHarvester(); }
TObject *AJellyFishHarvester::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AJellyFishHarvester(); }
void AJellyFishHarvester::InitialiseClass() {}
void AJellyFishHarvester::DeinitialiseClass() {}
TClass AJellyFishHarvester::ms_oClass("AJellyFishHarvester", &AEnemyBoss::ms_oClass, AJellyFishHarvester::CreateTObject, AJellyFishHarvester::CreateTObjectInPlace,
                       AJellyFishHarvester::InitialiseClass, AJellyFishHarvester::DeinitialiseClass, 0x10000,
                       sizeof(AJellyFishHarvester), 16);
