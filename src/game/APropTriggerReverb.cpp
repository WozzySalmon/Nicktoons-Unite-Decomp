// Unit 0x7F154964-0x7F154BB0 (was game/Unk7F154964.cpp): APropTriggerReverb
// (include/game/APropTriggerReverb.h). It overrides three virtual functions
// and changes nothing else about APropTrigger.

#include <new>
// TRenderName.h's two strings follow "bad_alloc" in the original's .rodata.
#include "toshi/TRenderName.h"
#include "game/APropTriggerReverb.h"

TDEFINE_CLASS(APropTriggerReverb, APropTrigger, 0x10000, 16);

APropTriggerReverb::APropTriggerReverb() {}
APropTriggerReverb::~APropTriggerReverb() {}
void APropTriggerReverb::Unk7F0828CC(AEntityParams *a_pProperties) { APropTrigger::Unk7F0828CC(a_pProperties); }
void APropTriggerReverb::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3) {}
void APropTriggerReverb::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2) {}
