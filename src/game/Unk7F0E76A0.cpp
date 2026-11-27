// Stub written by tools/gen_class_stubs.py: only the registration of
// class AJellyFishHarvesterBehaviour: the TClass object, GetClass, the functions
// the TClass is built from (a non-empty initialise function stays
// the original's code). The class layout is a placeholder of the
// right size, not the real one. The rest of the unit is still the
// original's code.
#include <new>
#include "toshi/TObject.h"

class AEnemyBehaviour {
public:
    static TClass ms_oClass;
};

class AJellyFishHarvesterBehaviour {
    TDECLARE_CLASS();

public:
    AJellyFishHarvesterBehaviour() __asm__("fn_7F0E7710");

    TUINT8 m_aUnk[0x13c];
};

TClass *AJellyFishHarvesterBehaviour::GetClass() const { return &ms_oClass; }
TObject *AJellyFishHarvesterBehaviour::CreateTObject() { return (TObject *)new AJellyFishHarvesterBehaviour(); }
TObject *AJellyFishHarvesterBehaviour::CreateTObjectInPlace(void *a_pPtr) { return (TObject *)new (a_pPtr) AJellyFishHarvesterBehaviour(); }
void AJellyFishHarvesterBehaviour::InitialiseClass() {}
void AJellyFishHarvesterBehaviour::DeinitialiseClass() {}
TClass AJellyFishHarvesterBehaviour::ms_oClass("AJellyFishHarvesterBehaviour", &AEnemyBehaviour::ms_oClass, AJellyFishHarvesterBehaviour::CreateTObject, AJellyFishHarvesterBehaviour::CreateTObjectInPlace,
                       AJellyFishHarvesterBehaviour::InitialiseClass, AJellyFishHarvesterBehaviour::DeinitialiseClass, 0x10000,
                       sizeof(AJellyFishHarvesterBehaviour), 16);
