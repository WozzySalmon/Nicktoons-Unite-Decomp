// Unit 0x7F087F70-0x7F0882E4: a player component derived from TUnk7F08861C
// (include/game/TUnk7F08861C.h).

#include <new>
// The original's .rodata is "bad_alloc", "" and the error string.
#include "toshi/TRenderName.h"
#include "game/TUnk7F087F70.h"
#include "game/ANTWorldEntity.h"
#include "game/APropValve.h"
#include "game/APropInteractable.h"
#include "game/ANTCharEntity.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk7F08ADB0.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8Static.h"

// The curve of the marker this unit creates has an inline destructor in the
// original's header, which offers the vector's Clear to this unit.
inline TUnk7F1F6A24::~TUnk7F1F6A24() {}

// The "prop_clef" name (the static at 0x80126CF8).
static TPString8Static s_strPropClef = "prop_clef";

TUnk7F087F70::TUnk7F087F70(ANTWorldEntity *a_pOwner)
    : TUnk7F08861C(a_pOwner)
{
}

TUnk7F087F70::~TUnk7F087F70() {}

TFLOAT TUnk7F087F70::Unk9()
{
    return GetOwner()->m_fUnk80 + 1.0f;
}

void *TUnk7F087F70::Unk4()
{
    return new TUnk7F08ADB0(4, s_strPropClef.m_oString, 2, 0.333f, 1.0f);
}

TINT TUnk7F087F70::Unk5()
{
    TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
    if (!pManager->Unk7F19620C(TUnk80195C40::Unk7F196500(14), 14))
        return 0;
    if (((ANTCharEntity *)Unk7F0892CC())->m_iUnk174 == 2) {
        if (GetOwner() == Unk7F0892CC())
            return 2;
    }
    return 1;
}

TINT TUnk7F087F70::Unk10(ANTWorldEntity &a_rTarget)
{
    if (a_rTarget.IsA(&APropValve::ms_oClass))
        return a_rTarget.Unk7F08469C() ? 2 : 0;
    if (a_rTarget.IsA(&APropInteractable::ms_oClass))
        return ((APropInteractable &)a_rTarget).Unk88() ? 2 : 0;
    return 0;
}
