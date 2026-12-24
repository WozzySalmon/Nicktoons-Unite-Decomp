// Unit 0x7F1550DC-0x7F155494, renamed game/APropTriggerText.cpp:
// APropTriggerText (include/game/APropTriggerText.h). A trigger that reads
// its "Locale" property and shows the corresponding localised message.

#include <new>
// TRenderName.h's "[ERROR] %s is to long..." string follows "bad_alloc"
// in the original's .rodata.
#include "toshi/TRenderName.h"
#include "game/APropTriggerText.h"
#include "game/AEntityParams.h"
#include "game/TUnk80195F28.h"
#include "game/TUnk80195958.h"
#include "game/TUnk8019565C.h"
#include "toshi/T2Locale.h"

TDEFINE_CLASS(APropTriggerText, APropTrigger, 0x10000, 16);

void APropTriggerText::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);

    const char *pLocale;
    a_pProperties->Unk7F069ED8(pLocale, "Locale");
    m_iUnk100 = TUnk80195F28::ms_pSingleton->Unk7F245634(pLocale);
    m_iUnk104 = m_iUnk100 >= 0;
}

void APropTriggerText::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (Unk7F153FCC(a_rObject) && m_iUnk104 != 0 && m_iUnk108 == 0) {
        m_iUnk108 = 1;
        Unk7F1552E4();
    }
}

void APropTriggerText::OnTriggered(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    Unk7F1552E4();
}

void APropTriggerText::Unk7F1552E4()
{
    TriggerAllTargets(this);

    TUnk80195958::ms_pSingleton->ShowMessage(
        T2Locale::ms_pSingleton->GetString(m_iUnk100),
        TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk5C,
        2);
}
