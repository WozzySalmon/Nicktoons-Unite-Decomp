// Unit 0x7F08A78C-0x7F08ADB0: two player components derived from
// TUnk7F08861C (include/game/TUnk7F08861C.h).

#include <new>
#include "game/TUnk7F08A78C.h"
#include "game/ANTWorldEntity.h"
#include "game/ADanny.h"
#include "game/AEnemy.h"
#include "game/AJellyFishHarvester.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk8019599C.h"
#include "toshi/TMemory.h"

// The 0x50-byte object slot 4 allocates (constructor fn_7F089CDC, in the
// next unit).
class TUnk7F089CDC {
public:
    TUnk7F089CDC() __asm__("fn_7F089CDC");
    TUINT8 m_aUnk00[0x50];
};

TUnk7F08A78C::TUnk7F08A78C(ANTWorldEntity *a_pOwner)
    : TUnk7F08861C(a_pOwner)
{
}

TUnk7F08A78C::~TUnk7F08A78C() {}

TINT TUnk7F08A78C::Unk7()
{
    if (TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(9), 9) != 0)
        return 5;
    return 1;
}

TFLOAT TUnk7F08A78C::Unk9()
{
    TFLOAT fUnk = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk98;
    return fUnk + GetOwner()->m_fUnk80;
}

void *TUnk7F08A78C::Unk4()
{
    return new TUnk7F089CDC;
}

TINT TUnk7F08A78C::Unk3() { return 1; }

TINT TUnk7F08A78C::Unk8() { return 5; }

TINT TUnk7F08A78C::Unk5()
{
    TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
    if (pManager->Unk7F19620C(TUnk80195C40::Unk7F196500(9), 9)) {
        ANTWorldEntity *pOwner = GetOwner();
        return pOwner == Unk7F0892D8() ? 2 : 1;
    }
    return 0;
}


TINT TUnk7F08A78C::Unk10(ANTWorldEntity &a_rTarget)
{
    TINT iResult;
    if (a_rTarget.IsA(&ADanny::ms_oClass)) {
        iResult = 0;
    } else if (a_rTarget.IsA(&AEnemy::ms_oClass)) {
        AEnemy &rEnemy = (AEnemy &)a_rTarget;
        if (a_rTarget.IsA(&AJellyFishHarvester::ms_oClass) && !rEnemy.Unk7F084688()) {
            iResult = a_rTarget.Unk7F08466C() == 0 ? 2 : 0;
        } else if (!rEnemy.Unk7F0C0840()) {
            iResult = 0;
        } else if (rEnemy.Unk7F084688()) {
            iResult = 0;
        } else if (rEnemy.Unk7F084674()) {
            iResult = 0;
        } else {
            iResult = rEnemy.Unk7F084664() ? 2 : 0;
        }
    } else {
        iResult = a_rTarget.Unk7F084664() ? 2 : 0;
    }
    return iResult;
}
