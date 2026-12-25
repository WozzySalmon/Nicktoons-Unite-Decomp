// Unit 0x7F0274D8-0x7F028164: AInputDeviceManager, the input device manager
// (include/game/AInputDeviceManager.h).
#include <new>
#include "game/AInputMap.h"
#include "game/AGoddardSaveState.h"
#include "game/AApplication.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk7F028174.h"
#include "game/ACheatManager.h"
#include "game/AVibratorManager.h"
#include "game/AGUISystem.h"
#include "game/AWeaponManager.h"
#include "game/ALivesManager.h"
#include "game/ATokenManager.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TUtil.h"
#include "game/AGameStateController.h"

template <> AInputDeviceManager *TSingleton<AInputDeviceManager>::ms_pSingleton = TNULL;
TINT AInputDeviceManager::ms_iUnk00 = 0;
TINT AInputDeviceManager::ms_iUnk04 = 0;

AInputDeviceManager::AInputDeviceManager()
    : m_pMouse(TNULL), m_pKeyboard(TNULL), m_oInputListener(), m_oDeviceStatusListener(), m_iUnk48(0),
      m_oEmitter(this), m_fUnk68(0.0f)
{
    ms_iUnk00 = 0;
    ms_iUnk04 = 0;

    TKernelInterface::GetSingleton()->LoadInterface(TString8("TInputGCInterface"));
    const TClass *pClass = TClass::Find("TInputGCInterface", TNULL);
    TObject *pInterface = pClass->CreateObject();
    if (pInterface)
        pInterface->IsA(&TInputInterface::ms_oClass);

    for (TINT i = 0; i < 10; i++) {
        DeviceNode *pNode = static_cast<DeviceNode *>(TMalloc(sizeof(DeviceNode), TNULL, TNULL, -1));
        pNode->m_pNext = pNode;
        pNode->m_pPrev = pNode;
        pNode->m_pDevice = TNULL;
        pNode->m_iFlag = 0;
        m_oFreeNodes.PushBack(pNode);
    }
    TUtil::MemSet(m_apCommands.GetArray(), 0, sizeof(m_apCommands));
}

AInputDeviceManager::~AInputDeviceManager()
{
    m_oFreeNodes.DeleteAll();
    m_oActiveDevices.DeleteAll();
    delete TInputInterface::GetSingleton();
}

TBOOL AInputDeviceManager::Init()
{
    TInputInterface::GetSingleton()->Initialise();
    m_pMouse = static_cast<TInputDeviceMouse *>(TInputInterface::GetSingleton()->GetDeviceByIndex(&TInputDeviceMouse::ms_oClass, 0));
    m_pKeyboard = static_cast<TInputDeviceKeyboard *>(TInputInterface::GetSingleton()->GetDeviceByIndex(&TInputDeviceKeyboard::ms_oClass, 0));
    m_oInputListener.Connect(&TInputInterface::GetSingleton()->m_InputEventEmitter, this,
                                 (TGenericListener::t_Callback)InputCallback, 0);
    m_oDeviceStatusListener.Connect(&TInputInterface::GetSingleton()->m_DeviceStatusEmitter, this,
                                    (TGenericListener::t_Callback)DeviceStatusCallback, 0);
    return TTRUE;
}

void AInputDeviceManager::Shutdown()
{
    m_oInputListener.Disconnect();
    m_oDeviceStatusListener.Disconnect();
}

void AInputDeviceManager::Update(TFLOAT a_fDeltaTime)
{
    m_fDeltaTime = a_fDeltaTime;
    TInputInterface::GetSingleton()->AcquireAll();
    TInputInterface::GetSingleton()->ProcessEvents(a_fDeltaTime);
}

TBOOL AInputDeviceManager::IsActive(TInputDevice *a_pDevice) const
{
    DeviceList::Iterator it = m_oActiveDevices.Begin();
    DeviceList::Iterator end = m_oActiveDevices.End();
    while (it != end) {
        if (a_pDevice == it->m_pDevice)
            return TTRUE;
        ++it;
    }
    return TFALSE;
}

void AInputDeviceManager::AddDevice(TInputDevice *a_pDevice)
{
    if (!a_pDevice)
        return;
    TBOOL bFound = IsActive(a_pDevice);
    if (bFound)
        return;
    TINT iFlag = 1;
    DeviceNode *pNode = m_oFreeNodes.PopBack();
    pNode->m_iFlag = iFlag;
    pNode->m_pDevice = a_pDevice;
    m_oActiveDevices.PushBack(pNode);
    DeviceEvent oEvent;
    oEvent.m_iStatus = bFound;
    oEvent.m_pDevice = a_pDevice;
    m_oEmitter.Throw(&oEvent);
}

void AInputDeviceManager::RemoveDevice(TInputDevice *a_pDevice)
{
    DeviceList::Iterator it = m_oActiveDevices.Begin();
    DeviceList::Iterator end = m_oActiveDevices.End();
    while (it != end) {
        if (a_pDevice == it->m_pDevice) {
            DeviceNode *pNode = it;
            pNode->Remove();
            m_oFreeNodes.PushBack(pNode);
            break;
        }
        ++it;
    }
}

TInputDevice *AInputDeviceManager::GetFirstDevice() const
{
    if (m_oActiveDevices.IsEmpty())
        return TNULL;
    DeviceList::Iterator it = m_oActiveDevices.Begin();
    return it->m_pDevice;
}

TBOOL AInputDeviceManager::DeviceStatusCallback(AInputDeviceManager *a_pCaller, void *a_pOwner,
                                TInputInterface::DeviceStatusEvent *a_pEvent)
{
    TInputDevice *pDevice = a_pEvent->pDevice;
    if (a_pEvent->eStatus == TInputInterface::DEVICESTATUS_DISCONNECTED) {
        if (a_pCaller->IsActive(pDevice)) {
            a_pCaller->RemoveDevice(pDevice);
            if (pDevice) {
                const TClass *pClass = &TInputDeviceController::ms_oClass;
                pDevice->GetClass()->IsA(pClass);
            }
        }
    } else if (a_pEvent->eStatus == TInputInterface::DEVICESTATUS_CONNECTED) {
        const TClass *pClass = &TInputDeviceController::ms_oClass;
        if (pDevice->GetClass()->IsA(pClass)) {
            a_pCaller->AddDevice(pDevice);
            ADeviceCommand oCommand = a_pCaller->GetCommandFor(pDevice);
            if (!a_pCaller->GetVibrator(pDevice)) {
                ADeviceCommand oCommandCopy = oCommand;
                a_pCaller->TakeVibrator(pDevice, a_pCaller->GetPort(oCommandCopy));
            }
        }
    }
    return TTRUE;
}

TBOOL AInputDeviceManager::InputCallback(AInputDeviceManager *a_pCaller, void *a_pOwner,
                                const TInputInterface::InputEvent *a_pEvent)
{
    const TInputInterface::InputEvent *pEvent = a_pEvent;
    AInputDeviceManager *pThis = a_pCaller;
    if (pEvent->m_pSource != pThis->m_pKeyboard && pEvent->m_pSource != pThis->m_pMouse &&
        !pThis->IsActive(pEvent->m_pSource)) {
        return AGameStateController::ms_pSingleton->ProcessInactiveDeviceInput(pEvent);
    }
    if (AGUISystem::ms_pSingleton->OnButtonPress(pEvent) != 1)
        AGameStateController::ms_pSingleton->ProcessInput(pEvent);
    return TTRUE;
}

ADeviceCommand AInputDeviceManager::GetCommandFor(TInputDevice *a_pDevice)
{
    ADeviceCommand oCommand;
    ClearCommand(&oCommand);
    if (!a_pDevice)
        return oCommand;

    // The port of a GameCube controller (-1 for other devices).
    TINT iPort = -1;
    if (a_pDevice->IsA(&TInputGCDeviceController::ms_oClass) == TTRUE)
        iPort = static_cast<TInputGCDeviceController *>(a_pDevice)->GetPortIndex();
    oCommand.m_iPort = iPort;
    oCommand.m_pDevice = a_pDevice;
    oCommand.m_iSubPort = -1;
    return oCommand;
}

void AInputDeviceManager::TakeVibrator(TInputDevice *a_pDevice, TINT a_iIndex)
{
    m_apCommands[a_iIndex] = AVibratorManager::ms_pSingleton->TakeVibrator(static_cast<TInputGCDeviceController *>(a_pDevice));
}

TINT AInputDeviceManager::GetPort(const ADeviceCommand &a_rCommand)
{
    return a_rCommand.m_iPort;
}

TVibrator *AInputDeviceManager::GetVibrator(TInputDevice *a_pDevice)
{
    ADeviceCommand oCommand = GetCommandFor(a_pDevice);
    ADeviceCommand oCommandCopy = oCommand;
    TINT iIndex = GetPort(oCommandCopy);
    if (iIndex != -1)
        return m_apCommands[iIndex];
    return TNULL;
}

TINT AInputDeviceManager::GetSubPortOf(TInputDevice *a_pDevice) { return -1; }

TINT AInputDeviceManager::GetPortOf(TInputDevice *a_pDevice)
{
    if (a_pDevice) {
        TClass *pClass = &TInputGCDeviceController::ms_oClass;
        if (a_pDevice->GetClass()->IsA(pClass) == 1)
            return static_cast<TInputGCDeviceController *>(a_pDevice)->GetPortIndex();
    }
    return -1;
}

TInputDevice *AInputDeviceManager::FindDevice(TINT a_iUnk, TINT a_iPort)
{
    DeviceList::Iterator it = m_oActiveDevices.Begin();
    DeviceList::Iterator end = m_oActiveDevices.End();
    while (it != m_oActiveDevices.End()) {
        const TClass *pClass = &TInputGCDeviceController::ms_oClass;
        if (it->m_pDevice->GetClass()->IsA(pClass) == 1) {
            TInputGCDeviceController *pController = static_cast<TInputGCDeviceController *>(it->m_pDevice);
            if (pController->GetPortIndex() == a_iPort)
                return pController;
        }
        ++it;
    }
    return TNULL;
}

TBOOL AInputDeviceManager::IsVibrationOn(TUINT a_uiIndex) const
{
    if (a_uiIndex > 3 || !m_apCommands[a_uiIndex])
        return TFALSE;
    return m_apCommands[a_uiIndex]->m_uiFlags & 1;
}

void AInputDeviceManager::SetVibration(TINT a_iEnable, TUINT a_uiIndex)
{
    if (a_uiIndex <= 3 && m_apCommands[a_uiIndex])
        m_apCommands[a_uiIndex]->Enable(a_iEnable);
}

TInputDevice *AInputDeviceManager::GetLastDevice() const
{
    TInputDevice *pDevice;
    if (m_oActiveDevices.IsEmpty())
        pDevice = TNULL;
    else
        pDevice = m_oActiveDevices.Back()->m_pDevice;
    return pDevice;
}

TINT AInputDeviceManager::CountControllers()
{
    TInputInterface *pInterface = TInputInterface::GetSingleton();
    const TClass *pClass = &TInputGCDeviceController::ms_oClass;
    if (pClass == TNULL)
        return 1;
    TUINT i = 0;
    TINT iCount = 0;
    TInputDevice *pDevice;
    while ((pDevice = pInterface->GetDeviceByIndex(pClass, i++)) != TNULL) {
        if (static_cast<TInputGCDeviceController *>(pDevice)->IsEnabled())
            iCount++;
    }
    return iCount;
}

void AInputDeviceManager::DeviceList::PushBack(DeviceNode *a_pNode)
{
    a_pNode->InsertBefore(&m_oRoot);
}

TBOOL AInputDeviceManager::DeviceList::IsEmpty() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

AInputDeviceManager::DeviceNode *AInputDeviceManager::DeviceList::PopFront()
{
    DeviceNode *pNode = static_cast<DeviceNode *>(m_oRoot.m_pNext);
    pNode->Remove();
    return pNode;
}

void AInputDeviceManager::DeviceList::DeleteAll()
{
    while (!IsEmpty()) {
        DeviceNode *pNode = PopFront();
        if (pNode)
            TFree(pNode);
    }
}

AInputDeviceManager::DeviceNode *AInputDeviceManager::DeviceList::PopBack()
{
    DeviceNode *pNode = static_cast<DeviceNode *>(m_oRoot.m_pPrev);
    pNode->Remove();
    return pNode;
}

AInputDeviceManager::DeviceNode *AInputDeviceManager::DeviceList::Back() const
{
    return static_cast<DeviceNode *>(m_oRoot.m_pPrev);
}
