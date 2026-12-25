// Unit 0x7F1AA454-0x7F1AA84C: AMusicTrigger (include/game/AMusicTrigger.h).
// APropTrigger that reads a music id from its properties and changes the
// music once, from slot 32 and from slot 43.

#include <new>
// The original's .rodata has TRenderName's two strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/AMusicTrigger.h"
#include "game/AEntityParams.h"
#include "game/ASSeqController.h"
#include "game/AMusicManager.h"
#include "toshi/TPString8Static.h"

TDEFINE_CLASS(AMusicTrigger, APropTrigger, 0x0, 16);

static TPString8Static s_strStreamName = "StreamName";

AMusicTrigger::AMusicTrigger()
    : m_iMusic(-1), m_iUsed(0)
{
}

AMusicTrigger::~AMusicTrigger() {}

void AMusicTrigger::ProcessParams(AEntityParams *a_pProperties)
{
    TINT iMusic;
    a_pProperties->GetValue(iMusic, "Music");
    m_iMusic = iMusic;
    TBOOL bPlayImmediately = TFALSE;
    a_pProperties->GetIntAsBool(bPlayImmediately, "PlayImmediately");
    APropTrigger::ProcessParams(a_pProperties);
}

void AMusicTrigger::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    if (ASSeqController::ms_pSingleton->IsPlaying() != 1 && m_iUsed == 0) {
        if (m_iMusic == -2)
            AMusicManager::ms_pSingleton->FadeOut(3.0f);
        else if (m_iMusic != -1) {
            AMusicManager::ms_pSingleton->Play(m_iMusic, 1.0f, -1.0f);
            AMusicManager::ms_pSingleton->m_iNextTrack = m_iMusic;
        }
        m_iUsed = 1;
    }
}

void AMusicTrigger::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    if (ASSeqController::ms_pSingleton->IsPlaying() != 1 && m_iUsed == 0) {
        if (m_iMusic == -2)
            AMusicManager::ms_pSingleton->FadeOut(3.0f);
        else if (m_iMusic != -1) {
            AMusicManager::ms_pSingleton->Play(m_iMusic, 1.0f, -1.0f);
            AMusicManager::ms_pSingleton->m_iNextTrack = m_iMusic;
        }
        m_iUsed = 1;
    }
}
