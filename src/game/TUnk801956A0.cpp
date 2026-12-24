// Unit 0x7F0274D8-0x7F028164: TUnk801956A0, the input device manager
// (include/game/TUnk801956A0.h).
#include <new>
#include "game/AInputMap.h"
#include "game/AGoddardSaveState.h"
#include "game/AApplication.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk7F028174.h"
#include "game/TUnk80195698.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnk801956D8.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk80195D1C.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TUtil.h"

template <> TUnk801956A0 *TSingleton<TUnk801956A0>::ms_pSingleton = TNULL;
TINT TUnk801956A0::ms_iUnk00 = 0;
TINT TUnk801956A0::ms_iUnk04 = 0;

TUnk801956A0::TUnk801956A0()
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
        m_oFreeNodes.Unk7F028064(pNode);
    }
    TUtil::MemSet(m_apCommands.GetArray(), 0, sizeof(m_apCommands));
}

TUnk801956A0::~TUnk801956A0()
{
    m_oFreeNodes.Unk7F0280D8();
    m_oActiveDevices.Unk7F0280D8();
    delete TInputInterface::GetSingleton();
}

TBOOL TUnk801956A0::Init()
{
    TInputInterface::GetSingleton()->Initialise();
    m_pMouse = static_cast<TInputDeviceMouse *>(TInputInterface::GetSingleton()->GetDeviceByIndex(&TInputDeviceMouse::ms_oClass, 0));
    m_pKeyboard = static_cast<TInputDeviceKeyboard *>(TInputInterface::GetSingleton()->GetDeviceByIndex(&TInputDeviceKeyboard::ms_oClass, 0));
    m_oInputListener.Connect(&TInputInterface::GetSingleton()->m_InputEventEmitter, this,
                                 (TGenericListener::t_Callback)Unk7F027B70, 0);
    m_oDeviceStatusListener.Connect(&TInputInterface::GetSingleton()->m_DeviceStatusEmitter, this,
                                    (TGenericListener::t_Callback)Unk7F027A38, 0);
    return TTRUE;
}

void TUnk801956A0::Shutdown()
{
    m_oInputListener.Disconnect();
    m_oDeviceStatusListener.Disconnect();
}

void TUnk801956A0::Update(TFLOAT a_fDeltaTime)
{
    m_fDeltaTime = a_fDeltaTime;
    TInputInterface::GetSingleton()->AcquireAll();
    TInputInterface::GetSingleton()->ProcessEvents(a_fDeltaTime);
}

TBOOL TUnk801956A0::Unk7F02783C(TInputDevice *a_pDevice) const
{
    DeviceList::Iterator it = m_oActiveDevices.Unk7F013368();
    DeviceList::Iterator end = m_oActiveDevices.Unk7F013378();
    while (it != end) {
        if (a_pDevice == it->m_pDevice)
            return TTRUE;
        ++it;
    }
    return TFALSE;
}

void TUnk801956A0::Unk7F0278CC(TInputDevice *a_pDevice)
{
    if (!a_pDevice)
        return;
    TBOOL bFound = Unk7F02783C(a_pDevice);
    if (bFound)
        return;
    TINT iFlag = 1;
    DeviceNode *pNode = m_oFreeNodes.Unk7F028128();
    pNode->m_iFlag = iFlag;
    pNode->m_pDevice = a_pDevice;
    m_oActiveDevices.Unk7F028064(pNode);
    DeviceEvent oEvent;
    oEvent.m_iStatus = bFound;
    oEvent.m_pDevice = a_pDevice;
    m_oEmitter.Throw(&oEvent);
}

void TUnk801956A0::Unk7F027944(TInputDevice *a_pDevice)
{
    DeviceList::Iterator it = m_oActiveDevices.Unk7F013368();
    DeviceList::Iterator end = m_oActiveDevices.Unk7F013378();
    while (it != end) {
        if (a_pDevice == it->m_pDevice) {
            DeviceNode *pNode = it;
            pNode->Remove();
            m_oFreeNodes.Unk7F028064(pNode);
            break;
        }
        ++it;
    }
}

TInputDevice *TUnk801956A0::Unk7F0279E0() const
{
    if (m_oActiveDevices.Unk7F028090())
        return TNULL;
    DeviceList::Iterator it = m_oActiveDevices.Unk7F013368();
    return it->m_pDevice;
}

TBOOL TUnk801956A0::Unk7F027A38(TUnk801956A0 *a_pCaller, void *a_pOwner,
                                TInputInterface::DeviceStatusEvent *a_pEvent)
{
    TInputDevice *pDevice = a_pEvent->pDevice;
    if (a_pEvent->eStatus == TInputInterface::DEVICESTATUS_DISCONNECTED) {
        if (a_pCaller->Unk7F02783C(pDevice)) {
            a_pCaller->Unk7F027944(pDevice);
            if (pDevice) {
                const TClass *pClass = &TInputDeviceController::ms_oClass;
                pDevice->GetClass()->IsA(pClass);
            }
        }
    } else if (a_pEvent->eStatus == TInputInterface::DEVICESTATUS_CONNECTED) {
        const TClass *pClass = &TInputDeviceController::ms_oClass;
        if (pDevice->GetClass()->IsA(pClass)) {
            a_pCaller->Unk7F0278CC(pDevice);
            TUnkCommand oCommand = a_pCaller->Unk7F027BF4(pDevice);
            if (!a_pCaller->Unk7F027D18(pDevice)) {
                TUnkCommand oCommandCopy = oCommand;
                a_pCaller->Unk7F027CD8(pDevice, a_pCaller->Unk7F027D10(oCommandCopy));
            }
        }
    }
    return TTRUE;
}

TBOOL TUnk801956A0::Unk7F027B70(TUnk801956A0 *a_pCaller, void *a_pOwner,
                                const TInputInterface::InputEvent *a_pEvent)
{
    const TInputInterface::InputEvent *pEvent = a_pEvent;
    TUnk801956A0 *pThis = a_pCaller;
    if (pEvent->m_pSource != pThis->m_pKeyboard && pEvent->m_pSource != pThis->m_pMouse &&
        !pThis->Unk7F02783C(pEvent->m_pSource)) {
        return AGameStateController::ms_pSingleton->Unk7F011F7C(pEvent);
    }
    if (TUnk801956D8::ms_pSingleton->Unk7F0365DC(pEvent) != 1)
        AGameStateController::ms_pSingleton->Unk7F011E78(pEvent);
    return TTRUE;
}

TUnkCommand TUnk801956A0::Unk7F027BF4(TInputDevice *a_pDevice)
{
    TUnkCommand oCommand;
    ClearCommand(&oCommand);
    if (!a_pDevice)
        return oCommand;

    // The port of a GameCube controller (-1 for other devices).
    TINT iPort = -1;
    if (a_pDevice->IsA(&TInputGCDeviceController::ms_oClass) == TTRUE)
        iPort = static_cast<TInputGCDeviceController *>(a_pDevice)->GetPortIndex();
    oCommand.m_iUnk00 = iPort;
    oCommand.m_pUnk0C = a_pDevice;
    oCommand.m_iUnk04 = -1;
    return oCommand;
}

void TUnk801956A0::Unk7F027CD8(TInputDevice *a_pDevice, TINT a_iIndex)
{
    m_apCommands[a_iIndex] = TUnk7F02FA7C::ms_pSingleton->Unk7F02FDA0();
}

TINT TUnk801956A0::Unk7F027D10(const TUnkCommand &a_rCommand)
{
    return a_rCommand.m_iUnk00;
}

TVibrator *TUnk801956A0::Unk7F027D18(TInputDevice *a_pDevice)
{
    TUnkCommand oCommand = Unk7F027BF4(a_pDevice);
    TUnkCommand oCommandCopy = oCommand;
    TINT iIndex = Unk7F027D10(oCommandCopy);
    if (iIndex != -1)
        return m_apCommands[iIndex];
    return TNULL;
}

TINT TUnk801956A0::Unk7F027DA0() { return -1; }

TINT TUnk801956A0::Unk7F027DA8(TInputDevice *a_pDevice)
{
    if (a_pDevice) {
        TClass *pClass = &TInputGCDeviceController::ms_oClass;
        if (a_pDevice->GetClass()->IsA(pClass) == 1)
            return static_cast<TInputGCDeviceController *>(a_pDevice)->GetPortIndex();
    }
    return -1;
}

TInputDevice *TUnk801956A0::Unk7F027E24(TINT a_iUnk, TINT a_iPort)
{
    DeviceList::Iterator it = m_oActiveDevices.Unk7F013368();
    DeviceList::Iterator end = m_oActiveDevices.Unk7F013378();
    while (it != m_oActiveDevices.Unk7F013378()) {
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

TBOOL TUnk801956A0::Unk7F027F20(TUINT a_uiIndex) const
{
    if (a_uiIndex > 3 || !m_apCommands[a_uiIndex])
        return TFALSE;
    return m_apCommands[a_uiIndex]->m_uiFlags & 1;
}

void TUnk801956A0::Unk7F027F50(TINT a_iUnk, TUINT a_uiIndex)
{
    if (a_uiIndex <= 3 && m_apCommands[a_uiIndex])
        m_apCommands[a_uiIndex]->Unk7F2ABFA4(a_iUnk);
}

TInputDevice *TUnk801956A0::Unk7F027F8C() const
{
    TInputDevice *pDevice;
    if (m_oActiveDevices.Unk7F028090())
        pDevice = TNULL;
    else
        pDevice = m_oActiveDevices.Unk7F02815C()->m_pDevice;
    return pDevice;
}

TINT TUnk801956A0::Unk7F027FD4()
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

void TUnk801956A0::DeviceList::Unk7F028064(DeviceNode *a_pNode)
{
    a_pNode->InsertBefore(&m_oRoot);
}

TBOOL TUnk801956A0::DeviceList::Unk7F028090() const
{
    return m_oRoot.m_pNext == &m_oRoot;
}

TUnk801956A0::DeviceNode *TUnk801956A0::DeviceList::Unk7F0280A4()
{
    DeviceNode *pNode = static_cast<DeviceNode *>(m_oRoot.m_pNext);
    pNode->Remove();
    return pNode;
}

void TUnk801956A0::DeviceList::Unk7F0280D8()
{
    while (!Unk7F028090()) {
        DeviceNode *pNode = Unk7F0280A4();
        if (pNode)
            TFree(pNode);
    }
}

TUnk801956A0::DeviceNode *TUnk801956A0::DeviceList::Unk7F028128()
{
    DeviceNode *pNode = static_cast<DeviceNode *>(m_oRoot.m_pPrev);
    pNode->Remove();
    return pNode;
}

TUnk801956A0::DeviceNode *TUnk801956A0::DeviceList::Unk7F02815C() const
{
    return static_cast<DeviceNode *>(m_oRoot.m_pPrev);
}
