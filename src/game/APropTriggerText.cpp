// Unit 0x7F1550DC-0x7F155494, renamed game/APropTriggerText.cpp:
// APropTriggerText (include/game/APropTriggerText.h). A trigger that reads
// its "Locale" property and shows the corresponding localised message.

#include <new>
// TRenderName.h's "[ERROR] %s is to long..." string follows "bad_alloc"
// in the original's .rodata.
#include "toshi/TRenderName.h"
#include "game/APropTriggerText.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk80195F28.h"
#include "game/TUnk80195958.h"
#include "game/TUnk8019565C.h"
#include "game/TUnk80196100.h"

TDEFINE_CLASS(APropTriggerText, APropTrigger, 0x10000, 16);

void APropTriggerText::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    APropTrigger::Unk7F0828CC(a_pProperties);

    const char *pLocale;
    a_pProperties->Unk7F069ED8(pLocale, "Locale");
    m_iUnk100 = TUnk80195F28::ms_pSingleton->Unk7F245634(pLocale);
    m_iUnk104 = m_iUnk100 >= 0;
}

void APropTriggerText::Unk7F0836B8(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    if (Unk7F153FCC(a_rObject) && m_iUnk104 != 0 && m_iUnk108 == 0) {
        m_iUnk108 = 1;
        Unk7F1552E4();
    }
}

void APropTriggerText::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    Unk7F1552E4();
}

void APropTriggerText::Unk7F1552E4()
{
    Unk7F13F230(this);

    TUnk80195958::ms_pSingleton->ShowMessage(
        TUnk80196100::ms_pSingleton->GetString(m_iUnk100),
        TUnk8019565C::ms_pSingleton->m_pUnk30->m_fUnk5C,
        2);
}
