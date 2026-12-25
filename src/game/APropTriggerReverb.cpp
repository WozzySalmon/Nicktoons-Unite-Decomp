// Unit 0x7F154964-0x7F154BB0 (was game/APropTriggerReverb.cpp): APropTriggerReverb
// (include/game/APropTriggerReverb.h). It overrides three virtual functions
// and changes nothing else about APropTrigger.

#include <new>
// TRenderName.h's two strings follow "bad_alloc" in the original's .rodata.
#include "toshi/TRenderName.h"
#include "game/APropTriggerReverb.h"

TDEFINE_CLASS(APropTriggerReverb, APropTrigger, 0x10000, 16);

APropTriggerReverb::APropTriggerReverb() {}
APropTriggerReverb::~APropTriggerReverb() {}
void APropTriggerReverb::ProcessParams(AEntityParams *a_pProperties) { APropTrigger::ProcessParams(a_pProperties); }
void APropTriggerReverb::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup) {}
void APropTriggerReverb::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData) {}
