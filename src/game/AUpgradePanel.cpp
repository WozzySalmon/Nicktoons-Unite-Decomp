// Unit 0x7F1CEFE4-0x7F1CF054: AUpgradePanel, a GUI element.
#include <new>
#pragma implementation "AUpgradePanel.h"
#include "game/AInGameMessageScreen.h"

AUpgradePanel::AUpgradePanel(void *a_pState)
{
    m_pState = (AWeaponUpgradeState *)a_pState;
    m_uiVisibilityMask = 2;
}
