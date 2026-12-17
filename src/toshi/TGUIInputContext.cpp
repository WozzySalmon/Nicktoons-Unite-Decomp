// Unit 0x7F262DB4-0x7F2631C8: Toshi's GUI input context.
#include <new>

#include "toshi/TGUIManager.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TGUIInputContext.h"
#include "toshi/TGUIFormattedText.h"
#include "toshi/TGUIFont.h"
#include "toshi/TString16.h"
#include "toshi/TPString16.h"
#include "toshi/TRef.h"
#include "toshi/TStringManager.h"
#include "toshi/TUnk7F26245C.h"

TDEFINE_CLASS_NORUNTIME(TGUIInputContext, TObject, 0x10000, 1);

TGUIInputContext::TGUIInputContext() : m_aInputMappings(10, 0) {}

TGUIInputContext::~TGUIInputContext() {}

void TGUIInputContext::SetScreen(TGUIScreen *a_pScreen) { m_pScreen = a_pScreen; }

// Not in the binary (the linker left it out), but writing a command object
// here makes this file emit ContextCommandInfo's vtable and its inline
// destructor (after the static initialiser), as the original does.
void TGUIInputContext::AddContextCommand(TINT a_iCommand) { m_oCommands.InsertTail(new ContextCommandInfo(a_iCommand)); }

void TGUIInputContext::UpdateStatusDisplay()
{
    if (!m_pScreen)
        return;

    TGUIWidget *pWidget = m_pScreen->m_pFocusedWidget;
    if (!pWidget)
        return;

    TGUIActionMap &rActionMap = TGUIManager::GetSingleton()->m_oActionMap;
    TGUIWidgetInfo *pInfo = (TGUIWidgetInfo *)pWidget->GetWidgetInfo();
    TUINT uiActions = pInfo->m_uiActions;

    TNodeList<ContextCommandInfo>::Iterator it = m_oCommands.Begin();
    TNodeList<ContextCommandInfo>::Iterator itEnd = m_oCommands.End();
    for (; it != itEnd; it++) {
        ContextCommandInfo *pCommand = it;
        TINT iCommandActions = rActionMap.FindMapping(pCommand->m_iCommand);
        if (uiActions & iCommandActions)
            SetContextCommand(*pCommand, 0, rActionMap.GetActionLabel(uiActions & iCommandActions));

        TGUIWidgetAction *pAction = m_pScreen->m_pFocusedWidget->m_oActions.Begin();
        if (pAction != (TGUIWidgetAction *)m_pScreen->m_pFocusedWidget->m_oActions.End()) {
            do {
                if (pAction->m_iDoodad == pCommand->m_iCommand && pAction->m_bEnabled) {
                    SetContextCommand(*pCommand, pAction->m_iCommand, pAction->m_pLabel);
                    break;
                }
                pAction = (TGUIWidgetAction *)pAction->m_pNext;
            } while (pAction != (TGUIWidgetAction *)m_pScreen->m_pFocusedWidget->m_oActions.End());
        }
    }
}

inline void TGUIInputContext::FireWidgetAction(TGUIWidget *a_pWidget, TGUIWidgetAction *a_pAction) {}

inline void TGUIInputContext::Unknown_0x1C() {}
