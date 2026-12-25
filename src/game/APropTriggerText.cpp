// Unit 0x7F1550DC-0x7F155494, renamed game/APropTriggerText.cpp:
// APropTriggerText (include/game/APropTriggerText.h). A trigger that reads
// its "Locale" property and shows the corresponding localised message.

#include <new>
// TRenderName.h's "[ERROR] %s is to long..." string follows "bad_alloc"
// in the original's .rodata.
#include "toshi/TRenderName.h"
#include "game/APropTriggerText.h"
#include "game/AEntityParams.h"
#include "game/ALocaleEnumMap.h"
#include "game/ANickToonsWorldState.h"
#include "game/AHudData.h"
#include "toshi/T2Locale.h"

TDEFINE_CLASS(APropTriggerText, APropTrigger, 0x10000, 16);

void APropTriggerText::ProcessParams(AEntityParams *a_pProperties)
{
    APropTrigger::ProcessParams(a_pProperties);

    const char *pLocale;
    a_pProperties->GetString(pLocale, "Locale");
    m_iText = ALocaleEnumMap::ms_pSingleton->FindName(pLocale);
    m_iTextFound = m_iText >= 0;
}

void APropTriggerText::OnTouched(TObject &a_rObject, TVector4 *a_pPosition, TVector4 *a_pNormal, TPString8 *a_pGroup)
{
    if (AcceptsObject(a_rObject) && m_iTextFound != 0 && m_iShowing == 0) {
        m_iShowing = 1;
        ShowText();
    }
}

void APropTriggerText::OnTriggered(ANTWorldEntity *a_pActivator, void *a_pData)
{
    ShowText();
}

void APropTriggerText::ShowText()
{
    TriggerAllTargets(this);

    ANickToonsWorldState::ms_pSingleton->ShowMessage(
        T2Locale::ms_pSingleton->GetString(m_iText),
        AHudData::ms_pSingleton->m_pMessageBox->m_fTriggerTextTime,
        2);
}
