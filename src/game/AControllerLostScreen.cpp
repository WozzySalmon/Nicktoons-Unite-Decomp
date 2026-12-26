// Unit 0x7F1C9628-0x7F1C976C: AControllerLostScreen (include/game/AInGameTwoEntryScreen.h),
// the in-game menu's message screen for a command.

#include <new>
#include "game/AInGameTwoEntryScreen.h"
#include "game/AGUIMenu.h"
#include "toshi/PPropertyReader.h"
#include "game/ATextFormat.h"
#include "game/ALocaleString.h"

AControllerLostScreen::AControllerLostScreen(AInGameMainMenuState *a_pState, ADeviceCommand a_oCommand)
    : AControllerMessageScreen(a_pState, a_oCommand)
{
    m_iChoice = 0;
    m_pSelf = this;
}

AControllerLostScreen::~AControllerLostScreen() {}

void AControllerLostScreen::Open()
{
    switch (m_oCommand.m_iCommand) {
    case 4:
        FormatTags(m_wszText, 300, ALocaleString::GC_CONTROLLER_REMOVED, PPropertyValue(m_oCommand.m_iPort + 1));
        break;
    case 6:
        FormatTags(m_wszText, 300, ALocaleString::GC_CONTROLLER_NOT_PRESENT);
        break;
    case 5:
        break;
    }
    AControllerMessageScreen::Open();
}
