// Unit 0x7F1AA454-0x7F1AA84C: AMusicTrigger (include/game/AMusicTrigger.h).
// APropTrigger that reads a music id from its properties and changes the
// music once, from slot 32 and from slot 43.

#include <new>
// The original's .rodata has TRenderName's two strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/AMusicTrigger.h"
#include "game/AEntityParams.h"
#include "game/TUnk80195F00.h"
#include "game/TUnk80195710.h"
#include "toshi/TPString8Static.h"

TDEFINE_CLASS(AMusicTrigger, APropTrigger, 0x0, 16);

static TPString8Static s_strStreamName = "StreamName";

AMusicTrigger::AMusicTrigger()
    : m_iUnk100(-1), m_iUnk104(0)
{
}

AMusicTrigger::~AMusicTrigger() {}

void AMusicTrigger::ProcessParams(AEntityParams *a_pProperties)
{
    TINT iMusic;
    a_pProperties->Unk7F069E58(iMusic, "Music");
    m_iUnk100 = iMusic;
    TBOOL bPlayImmediately = TFALSE;
    a_pProperties->Unk7F069CC4(bPlayImmediately, "PlayImmediately");
    APropTrigger::ProcessParams(a_pProperties);
}

void AMusicTrigger::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (TUnk80195F00::ms_pSingleton->Unk7F23AC40() != 1 && m_iUnk104 == 0) {
        if (m_iUnk100 == -2)
            TUnk80195710::ms_pSingleton->Unk7F03A2AC(3.0f);
        else if (m_iUnk100 != -1) {
            TUnk80195710::ms_pSingleton->Unk7F03A21C(m_iUnk100, 1.0f, -1.0f);
            TUnk80195710::ms_pSingleton->m_iUnkC = m_iUnk100;
        }
        m_iUnk104 = 1;
    }
}

void AMusicTrigger::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (TUnk80195F00::ms_pSingleton->Unk7F23AC40() != 1 && m_iUnk104 == 0) {
        if (m_iUnk100 == -2)
            TUnk80195710::ms_pSingleton->Unk7F03A2AC(3.0f);
        else if (m_iUnk100 != -1) {
            TUnk80195710::ms_pSingleton->Unk7F03A21C(m_iUnk100, 1.0f, -1.0f);
            TUnk80195710::ms_pSingleton->m_iUnkC = m_iUnk100;
        }
        m_iUnk104 = 1;
    }
}
