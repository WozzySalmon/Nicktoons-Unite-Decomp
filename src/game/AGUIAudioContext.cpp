// Unit 0x7F02FF58-0x7F03014C: AGUIAudioContext
// (include/game/AGUIAudioContext.h). Its .rodata starts with the
// "bad_alloc" at 0x800487A0.

#include <new>
#include "toshi/TObject.h"
#include "game/AGUIAudioContext.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"

TDEFINE_CLASS(AGUIAudioContext, TGUIAudioContext, 0x10000, 4);

AGUIAudioContext::AGUIAudioContext()
{
}

AGUIAudioContext::~AGUIAudioContext()
{
}

void AGUIAudioContext::PlaySound(TINT16 a_iSoundID)
{
    if (a_iSoundID >= 0)
        ASoundManager::ms_pSingleton->PlayCue(a_iSoundID);
}
