// Unit 0x7F0154C0-0x7F015928: AApplication's HUD element manager
// (include/game/AHudElementManager.h) and the three out-of-line
// T2DList<AHudElement> copies its loops use. The vtable and the
// singleton pointer live in this file's own .rodata/.sdata ranges.

#include <new>
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/AHudElementManager.h"
#include "game/AGameStateController.h"

AHudElementManager::AHudElementManager() {}

AHudElementManager::~AHudElementManager() {}

TBOOL AHudElementManager::Init()
{
    return TTRUE;
}

void AHudElementManager::Shutdown()
{
    T2DList<AHudElement>::Iterator it;
    for (it = Begin(&m_List); it != End(&m_List); ++it)
        it->OnDetach();
}

void AHudElementManager::Update(TFLOAT a_fDeltaTime)
{
    TUINT32 *pHudMask = &AGameStateController::ms_pSingleton->GetCurrentState()->m_HUDParams.m_uiFlags;
    T2DList<AHudElement>::Iterator it;
    for (it = Begin(&m_List); it != End(&m_List); ++it) {
        AHudElement *pElement = it;
        TBOOL bMask = (pElement->m_eMask & *pHudMask) != 0;
        if (pElement->m_bForceHide == TTRUE && pElement->m_bCurrentlyVisible == TTRUE) {
            pElement->Hide();
        } else if (bMask == TTRUE && pElement->m_bCurrentlyVisible == TFALSE) {
            pElement->Show();
        } else if (bMask == TFALSE && pElement->m_bCurrentlyVisible == TTRUE) {
            pElement->Hide();
        }
        if (pElement->m_bCurrentlyVisible == TTRUE)
            pElement->Update(a_fDeltaTime);
    }
}

bool AHudElementManager::IsReady()
{
    T2DList<AHudElement>::Iterator it;
    for (it = Begin(&m_List); it != End(&m_List); ++it)
        it->Reset();
    return true;
}

TBOOL AHudElementManager::AddMessageBox(AHudElement *a_pMessageBox)
{
    if (!a_pMessageBox->OnAttach())
        return TFALSE;
    PushBack(&m_List, a_pMessageBox);
    return TTRUE;
}

void AHudElementManager::RemoveMessageBox(AHudElement *a_pMessageBox)
{
    TBOOL bLinked = a_pMessageBox->IsLinked();
    if (bLinked == TTRUE) {
        a_pMessageBox->OnDetach();
        a_pMessageBox->Remove();
    }
}

T2DList<AHudElement>::Iterator AHudElementManager::Begin(const T2DList<AHudElement> *a_pList)
{
    return *(T2DList<AHudElement>::Iterator *)&a_pList->m_oRoot.m_pNext;
}

T2DList<AHudElement>::Iterator AHudElementManager::End(const T2DList<AHudElement> *a_pList)
{
    return *(T2DList<AHudElement>::Iterator *)&a_pList;
}

void AHudElementManager::PushBack(T2DList<AHudElement> *a_pList, AHudElement *a_pElement)
{
    AHudElement *pRoot = (AHudElement *)((TUINT8 *)&a_pList->m_oRoot - 4);
    a_pElement->InsertBefore(pRoot);
}
