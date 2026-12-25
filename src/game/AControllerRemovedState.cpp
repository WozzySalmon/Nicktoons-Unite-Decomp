// game/AControllerRemovedState.cpp (0x7F0136F8-0x7F014118): the state
// itself (include/game/AControllerRemovedState.h). The input helpers
// before it are in src/game/AInputHelpers.cpp.

#include <new>
// The original's .rodata has TRenderName's "" and "[ERROR]" strings after
// "bad_alloc", as in game/AGameState.cpp.
#include "toshi/TRenderName.h"
#include "toshi/TMemory.h"
#include "game/AControllerRemovedState.h"
#include "game/AApplication.h"
#include "game/ASoundManager.h"

// Other units' objects and functions, with only what this unit uses.


extern ALoadingIcon *lbl_80195FFC;

void SetTransform(void *, TFLOAT, TFLOAT, TFLOAT) __asm__("SetTransform__12T2GUIElementfff");
void FormatTags(void *, TINT, TINT) __asm__("FormatTags__FPUsii");
void FormatTagsValue(void *, TINT, TINT, const PPropertyValue &) __asm__("FormatTags__FPUsiiRC14PPropertyValue");
void SetMenuInputEvent(void *, TINT) __asm__("SetInputEvent__20AInGameMainMenuStatePv");

// Data of the earlier source file of this unit (at addresses before this
// file's "bad_alloc"); those bytes are still the original's.

TDEFINE_CLASS(AControllerRemovedState, AGameState, 0x0, 4);

AControllerRemovedState::AControllerRemovedState(TINT a_iUnk1, TINT a_iUnk2)
{
    m_iKind = a_iUnk1;
    m_iResumesOnReturn = a_iUnk2;
    m_oRecords.m_iLast = -1;
    m_pPrompt = TNULL;
    m_pBackground = TNULL;
    m_iWasInGame = 0;
    m_iSoundWasPaused = 0;
    m_uiUnk68 = 0;
}

AControllerRemovedState::~AControllerRemovedState()
{
    for (TINT i = 0; i < m_oRecords.Size(); i++)
        TFree(m_oRecords.At(i));
}

TBOOL AControllerRemovedState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_iKind == 1) {
        TBOOL bFound = TFALSE;
        TInputDeviceController *pDevice = TNULL;
        TINT iState = 0;
        TINT iValid = 0;
        for (TINT i = 0; i < m_oRecords.Size(); i++) {
            if (static_cast<AControllerRecord *>(m_oRecords.At(i))->m_iState != 0)
                iValid++;
        }
        for (TINT i = 0; i < m_oRecords.Size(); i++) {
            pDevice = static_cast<AControllerRecord *>(m_oRecords.At(i))->m_pDevice;
            iState = static_cast<AControllerRecord *>(m_oRecords.At(i))->m_iState;
            if (pDevice != TNULL) {
                TBOOL bUnk = TFALSE;
                if (iState != 0)
                    bUnk = Unk7F013E50(pDevice) == 0;
                if (!pDevice->IsEnabled() || (bUnk && iValid > 1)) {
                    bFound = TTRUE;
                    GetControllerPort(pDevice);
                    break;
                }
            }
        }
        if (!bFound) {
            OnControllersBack();
            return TTRUE;
        }
        TINT iValue = Unk7F013E48(pDevice);
        if (iState != 0 && Unk7F013E58(iValue) == 0)
            ClearMessage(iValue);
        else
            ShowReinsertMessage(iValue, GetControllerPort(pDevice), iState);
        m_pPrompt->SetFlag(1, TTRUE);
    } else {
        if (AInputDeviceManager::ms_pSingleton->CountControllers() > 0) {
            OnControllersBack();
            return TTRUE;
        }
        m_pPrompt->SetFlag(1, TTRUE);
        ShowContinueMessage();
    }
    return AGameState::OnUpdate(a_fDeltaTime);
}

void AControllerRemovedState::OnControllersBack()
{
    if (m_iResumesOnReturn != 0) {
        AGameState::RemoveSelf();
        AInGameMainMenuStateView *pUnk = new AInGameMainMenuStateView(1);
        SetMenuInputEvent(pUnk, (TINT)AInputDeviceManager::ms_pSingleton->GetLastDevice());
        g_oTheApp.m_pGameStates->PushState(pUnk);
    } else {
        AGameState::RemoveSelf();
    }
}

void AControllerRemovedState::OnInsertion()
{
    T2GUIElement *pRoot = g_pT2GUI->m_pRootElement;
    m_pPrompt = new AGUIMessagePrompt();
    m_pPrompt->SetMessage((const TWCHAR *)L"", 0);
    m_pPrompt->SetFlag(1, TFALSE);
    TFLOAT f0, f1;
    pRoot->GetDimensions(f0, f1);
    m_pBackground = new T2GUIRectangle();
    m_pBackground->m_iColour = 0xFF;
    m_pBackground->SetDimensions(f0, f1);
    pRoot->AddChildTail((T2GUIElement *)m_pBackground);
    pRoot->AddChildTail(m_pPrompt);
    AGameState::OnInsertion();
    m_iWasInGame = g_oTheApp.m_unk74;
    g_oTheApp.SetUnk74(0);
    m_iSoundWasPaused = ASoundManager::ms_pSingleton->IsPaused();
    ASoundManager::ms_pSingleton->PauseAllCues(1);
}

void AControllerRemovedState::OnRemoval()
{
    m_pPrompt->RemoveFromParent();
    delete m_pPrompt;
    m_pPrompt = TNULL;
    m_pBackground->RemoveFromParent();
    delete m_pBackground;
    m_pBackground = TNULL;
    AGameState::OnRemoval();
    g_oTheApp.SetUnk74(m_iWasInGame);

    ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "InGame", 0), 0);
    ASoundManager::ms_pSingleton->PauseCategory(TPString8::Create(TStringPools::GetTPString8Pool(), "Music", 0), 0);
    ASoundManager::ms_pSingleton->PauseAllCues(m_iSoundWasPaused);
}

TINT AControllerRemovedState::GetControllerPort(TInputDeviceController *a_pDevice)
{
    if (a_pDevice->IsA(&TInputGCDeviceController::ms_oClass))
        return a_pDevice->GetPortIndex();
    return 0;
}

TINT AControllerRemovedState::Unk7F013E48(TInputDeviceController *a_pDevice) { return 0; }
TINT AControllerRemovedState::Unk7F013E50(TInputDeviceController *a_pDevice) { return 0; }
TINT AControllerRemovedState::Unk7F013E58(TINT a_iValue) { return 0; }

void AControllerRemovedState::ClearMessage(TINT a_iValue)
{
    m_uiUnk68 = 0;
    void *pRecord = &m_uiUnk68;
    m_pPrompt->SetMessage((const TWCHAR *)pRecord, 0);
}

void AControllerRemovedState::ShowReinsertMessage(TINT a_iValue, TINT a_iIndex, TINT a_iUnk)
{
    void *pRecord = &m_uiUnk68;
    FormatTagsValue(pRecord, 0x12C, 0x3E8, PPropertyValue(a_iIndex + 1));
    m_pPrompt->SetMessage((const TWCHAR *)pRecord, 0);
}

void AControllerRemovedState::ShowContinueMessage()
{
    void *pRecord = &m_uiUnk68;
    FormatTags(pRecord, 0x12C, 0x3E9);
    m_pPrompt->SetMessage((const TWCHAR *)pRecord, 0);
}

void AControllerRemovedState::AddController(TInputDeviceController *a_pDevice)
{
    TINT iValue = Unk7F013E50(a_pDevice);
    m_oRecords.PushBack(new AControllerRecord(a_pDevice, iValue));
    Unk7F013E48(a_pDevice);
}

TINT AControllerRecordList::Size() const
{
    return m_iLast + 1;
}

void *&AControllerRecordList::At(TINT a_iIndex)
{
    return m_apItems[a_iIndex];
}

void AControllerRecordList::PushBack(void *const &a_rpItem)
{
    m_iLast++;
    if (m_iLast <= 9)
        m_apItems[m_iLast] = a_rpItem;
}
