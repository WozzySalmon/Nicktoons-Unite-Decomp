#include <new>
#include "game/AInputMap.h"
#include "game/AGoddardSaveState.h"
#include "game/AApplication.h"
#include "game/ANickToonsWorldState.h"
#include "game/TUnk7F028174.h"
#include "game/TUnk80195698.h"
#include "game/TUnk801956BC.h"
#include "game/TUnk7F02FA7C.h"
#include "game/TUnk801956D8.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk80195D1C.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TUtil.h"

// The cheat that opens every level (game/Unk7F00C614.cpp).
void Unk7F00D3BC();
void Unk7F0A0CD4(TINT a_iValue) __asm__("fn_7F0A0CD4");
void Unk7F2ABFA4(void *a_pCommand) __asm__("Unk7F2ABFA4__17TUnk7F2ABEBCEntryi");

void Unk7F027188();
void Unk7F0271FC();
void Unk7F027268();
void Unk7F0272D4();
void Unk7F027340();
void Unk7F0273AC();
void Unk7F0273D0();
void Unk7F0273F8();
void Unk7F027420();
void Unk7F027448();
void Unk7F02746C();
void Unk7F027490();
void Unk7F0274B8();

static const TUnk80195698Sequence s_aTUnk80195698Sequences[] = {
    {{16, 17, 17, 17, 2, 2, 0, 0, 0, 0}, 6, Unk7F027188},
    {{2, 17, 18, 18, 33, 1, 0, 0, 0, 0}, 6, Unk7F0271FC},
    {{2, 17, 18, 18, 31, 1, 0, 0, 0, 0}, 6, Unk7F0272D4},
    {{2, 17, 18, 18, 2, 1, 0, 0, 0, 0}, 6, Unk7F027268},
    {{2, 17, 18, 18, 1, 1, 0, 0, 0, 0}, 6, Unk7F027340},
    {{16, 16, 16, 2, 2, 33, 0, 0, 0, 0}, 6, Unk7F0273AC},
    {{2, 16, 16, 17, 33, 2, 0, 0, 0, 0}, 6, Unk7F0273D0},
    {{2, 16, 16, 17, 31, 2, 0, 0, 0, 0}, 6, Unk7F0273F8},
    {{2, 16, 16, 17, 1, 2, 0, 0, 0, 0}, 6, Unk7F027420},
    {{2, 2, 16, 17, 16, 2, 0, 0, 0, 0}, 6, Unk7F027448},
    {{2, 2, 18, 19, 17, 31, 0, 0, 0, 0}, 6, Unk7F02746C},
    {{2, 18, 2, 19, 2, 18, 0, 0, 0, 0}, 6, Unk7F027490},
};

static const TUnk80195698Sequence s_aTUnk80195698Sequence = {
    {2, 2, 2, 16, 16, 16, 0, 0, 0, 0}, 6, Unk7F0274B8
};

TUnk80195698 *TUnk80195698::ms_pSingleton;

TUnk80195698::TUnk80195698()
{
    ms_pSingleton = this;
    m_iSequenceLength = 0;
    m_iEnabled = 0;
    m_iMode = 1;
    Unk7F027148();
}

TUnk80195698::~TUnk80195698()
{
    ms_pSingleton = TNULL;
}

void TUnk80195698::Unk7F026EB8(TINT a_iEnabled, TINT a_iMode)
{
    if (m_iEnabled == 0 && a_iEnabled != 0)
        Unk7F027148();
    m_iEnabled = a_iEnabled;
    m_iMode = a_iMode;
}

void TUnk80195698::Unk7F026F08(const TInputInterface::InputEvent &a_rEvent)
{
    if (m_iEnabled == 0)
        return;
    TINT iType = a_rEvent.m_eEventType;
    if (iType != TInputInterface::EVENT_TYPE_GONE_DOWN)
        return;

    TINT iDoodad = Unk7F026F80(a_rEvent.m_iDoodad);
    TINT iIndex = m_iSequenceLength++;
    m_aSequence[iIndex] = iDoodad;
    if (m_iSequenceLength > 9)
        m_iSequenceLength = iType;
    Unk7F027054();
}

TINT TUnk80195698::Unk7F026F80(const TInputDevice::Doodad &a_rDoodad)
{
    switch (a_rDoodad) {
    case TInputDeviceController::BUTTON_DPAD_UP: return 16;
    case TInputDeviceController::BUTTON_DPAD_DOWN: return 17;
    case TInputDeviceController::BUTTON_DPAD_LEFT: return 18;
    case TInputDeviceController::BUTTON_DPAD_RIGHT: return 19;
    case TInputDeviceController::BUTTON_CONTEXT_1: return 31;
    case TInputDeviceController::BUTTON_CONTEXT_2: return 2;
    case TInputDeviceController::BUTTON_CONTEXT_3: return 1;
    case TInputDeviceController::BUTTON_CONTEXT_4: return 33;
    default: return -1;
    }
}

void TUnk80195698::Unk7F027054()
{
    const TUnk80195698Sequence *pSequences = s_aTUnk80195698Sequences;
    TINT iNumSequences = 12;
    if (m_iMode == 0) {
        pSequences = &s_aTUnk80195698Sequence;
        iNumSequences = 1;
    }

    for (TINT i = 0; i < iNumSequences; i++, pSequences++) {
        const TUnk80195698Sequence &rSequence = *pSequences;
        TINT iLength = m_iSequenceLength;
        TINT iHistory = iLength - 1;
        TINT iButton = rSequence.m_iCount - 1;
        TINT iMatches = 1;
        while (iHistory != iLength && iButton >= 0) {
            if (iHistory < 0)
                iHistory = 9;
            if (m_aSequence[iHistory] != rSequence.m_aDoodads[iButton]) {
                iMatches = 0;
                break;
            } else {
                iHistory--;
                iButton--;
            }
        }
        if (iMatches) {
            rSequence.m_pCallback();
            Unk7F027148();
            return;
        }
    }
}

void TUnk80195698::Unk7F027148()
{
    TUtil::MemSet(m_aSequence, 0, sizeof(m_aSequence));
    m_iSequenceLength = 0;
}

void Unk7F027188()
{
    TUnk80195D1C *pSingleton = TUnk80195D1C::ms_pSingleton;
    TBOOL bCreated = TTRUE;
    if (pSingleton == TNULL)
        bCreated = TFALSE;
    if (bCreated) {
        TUnk80195D1C::ms_pSingleton->Unk7F1C7740(0, 999);
        TUnk80195D1C::ms_pSingleton->Unk7F1C7740(1, 999);
        TUnk80195D1C::ms_pSingleton->Unk7F1C7740(2, 999);
        TUnk80195D1C::ms_pSingleton->Unk7F1C7740(3, 999);
    }
}

void Unk7F0271FC()
{
    TUnk80195C40::ms_pSingleton->Unk7F194F78(1, 3, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(2, 3, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(3, 3, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(0, 3, 1);
}

void Unk7F027268()
{
    TUnk80195C40::ms_pSingleton->Unk7F194F78(14, 1, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(15, 1, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(13, 1, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(6, 1, 1);
}

void Unk7F0272D4()
{
    TUnk80195C40::ms_pSingleton->Unk7F194F78(9, 0, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(10, 0, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(11, 0, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(8, 0, 1);
}

void Unk7F027340()
{
    TUnk80195C40::ms_pSingleton->Unk7F194F78(5, 2, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(6, 2, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(7, 2, 1);
    TUnk80195C40::ms_pSingleton->Unk7F194F78(4, 2, 1);
}

void Unk7F0273AC() { TUnk80195C40::ms_pSingleton->Unk7F196138(); }
void Unk7F0273D0() { TUnk80195C40::ms_pSingleton->Unk7F196180(0); }
void Unk7F0273F8() { TUnk80195C40::ms_pSingleton->Unk7F196180(1); }
void Unk7F027420() { TUnk80195C40::ms_pSingleton->Unk7F196180(2); }
void Unk7F027448() { Unk7F0A0CD4(0); }
void Unk7F02746C() { ANickToonsWorldState::Unk7F06E9E4(0); }
void Unk7F027490() { TUnk80195D0C::ms_pSingleton->Unk7F1C549C(1); }
void Unk7F0274B8() { Unk7F00D3BC(); }

TUnk801956A0 *TUnk801956A0::ms_pSingleton;
TINT TUnk801956A0::ms_iUnk00;
TINT TUnk801956A0::ms_iUnk04;

TUnk801956A0::TUnk801956A0()
    : m_pMouse(TNULL), m_pKeyboard(TNULL), m_oInputListener(), m_oDeviceStatusListener(), m_iUnk48(0),
      m_oEmitter(this), m_fUnk68(0.0f)
{
    ms_pSingleton = this;
    ms_iUnk00 = 0;
    ms_iUnk04 = 0;

    {
        TString8 sInterface("TInputGCInterface");
        TKernelInterface::GetSingleton()->LoadInterface(sInterface);
    }
    const TClass *pClass = TClass::Find("TInputGCInterface", TNULL);
    TObject *pInterface = pClass->CreateObject();
    if (pInterface)
        pInterface->GetClass()->IsA(&TInputInterface::ms_oClass);

    for (TINT i = 0; i < 10; i++) {
        DeviceNode *pNode = static_cast<DeviceNode *>(TMalloc(sizeof(DeviceNode), TNULL, TNULL, -1));
        pNode->m_pNext = pNode;
        pNode->m_pPrev = pNode;
        pNode->m_pDevice = TNULL;
        pNode->m_iFlag = 0;
        m_oFreeNodes.Unk7F028064(pNode);
    }
    TUtil::MemSet(m_apCommands, 0, sizeof(m_apCommands));
}

TUnk801956A0::~TUnk801956A0()
{
    m_oFreeNodes.Unk7F0280D8();
    m_oActiveDevices.Unk7F0280D8();
    delete TInputInterface::GetSingleton();
    ms_pSingleton = TNULL;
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
        it++;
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
    DeviceEvent oEvent = {bFound, a_pDevice};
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
        it++;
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
    TInputInterface::DeviceStatusEvent *pStatus = a_pEvent;
    TUnk801956A0 *pThis = a_pCaller;
    TInputDevice *pDevice = pStatus->pDevice;
    if (pStatus->eStatus == TInputInterface::DEVICESTATUS_DISCONNECTED) {
        if (pThis->Unk7F02783C(pDevice)) {
            pThis->Unk7F027944(pDevice);
            pDevice->GetClass()->IsA(&TInputDeviceController::ms_oClass);
        }
    } else if (pStatus->eStatus == TInputInterface::DEVICESTATUS_CONNECTED) {
        if (pDevice->GetClass()->IsA(&TInputDeviceController::ms_oClass)) {
            pThis->Unk7F0278CC(pDevice);
            TUnkCommand oCommand = pThis->Unk7F027BF4(pDevice);
            if (!pThis->Unk7F027D18(pDevice)) {
                TUnkCommand oCommandCopy = oCommand;
                pThis->Unk7F027CD8(pDevice, pThis->Unk7F027D10(oCommandCopy));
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
        return TUnk7F0115C4::ms_pSingleton->Unk7F011F7C(pEvent);
    }
    if (TUnk801956D8::ms_pSingleton->Unk7F0365DC(pEvent) != 1)
        TUnk7F0115C4::ms_pSingleton->Unk7F011E78(pEvent);
    return TTRUE;
}

TUnkCommand TUnk801956A0::Unk7F027BF4(TInputDevice *a_pDevice)
{
    TUnkCommand oCommand;
    oCommand.m_iUnk00 = -1;
    oCommand.m_iUnk04 = -1;
    oCommand.m_iCommand = 7;
    oCommand.m_pUnk0C = TNULL;
    if (!a_pDevice)
        return oCommand;

    TBOOL bEnabled = TFALSE;
    if (a_pDevice->GetClass()->IsA(&TInputGCDeviceController::ms_oClass) == 1)
        bEnabled = static_cast<TInputGCDeviceController *>(a_pDevice)->Unknown2();
    oCommand.m_iUnk00 = bEnabled;
    oCommand.m_iUnk04 = -1;
    oCommand.m_iCommand = 7;
    oCommand.m_pUnk0C = a_pDevice;
    return oCommand;
}

void TUnk801956A0::Unk7F027CD8(TInputDevice *a_pDevice, TINT a_iIndex)
{
    m_apCommands[a_iIndex] = static_cast<TUnk801956BC *>(TUnk7F02FA7C::ms_pSingleton->Unk7F02FDA0());
}

TINT TUnk801956A0::Unk7F027D10(const TUnkCommand &a_rCommand)
{
    return a_rCommand.m_iUnk00;
}

TUnk801956BC *TUnk801956A0::Unk7F027D18(TInputDevice *a_pDevice)
{
    TUnkCommand oCommand = Unk7F027BF4(a_pDevice);
    TUnkCommand oCommandCopy = oCommand;
    TINT iIndex = Unk7F027D10(oCommandCopy);
    if (iIndex == -1)
        return TNULL;
    return m_apCommands[iIndex];
}

TINT TUnk801956A0::Unk7F027DA0() { return -1; }

TINT TUnk801956A0::Unk7F027DA8(TInputDevice *a_pDevice)
{
    TINT iResult = -1;
    if (a_pDevice && a_pDevice->GetClass()->IsA(&TInputGCDeviceController::ms_oClass) == 1)
        iResult = static_cast<TInputGCDeviceController *>(a_pDevice)->Unknown2();
    return iResult;
}

TInputDevice *TUnk801956A0::Unk7F027E24(TBOOL a_bEnabled)
{
    DeviceList::Iterator it = m_oActiveDevices.Unk7F013368();
    while (it != m_oActiveDevices.Unk7F013378()) {
        TInputDevice *pDevice = it->m_pDevice;
        pDevice->GetClass()->IsA(&TInputGCDeviceController::ms_oClass);
        if (pDevice->GetClass()->IsA(&TInputGCDeviceController::ms_oClass) == 1 &&
            static_cast<TInputGCDeviceController *>(pDevice)->Unknown2() == a_bEnabled)
            return pDevice;
        it++;
    }
    return TNULL;
}

TBOOL TUnk801956A0::Unk7F027F20(TUINT a_uiIndex) const
{
    if (a_uiIndex > 3 || !m_apCommands[a_uiIndex])
        return TFALSE;
    return m_apCommands[a_uiIndex]->m_iUnk00 & 1;
}

void TUnk801956A0::Unk7F027F50(TINT a_iUnk, TUINT a_uiIndex)
{
    if (a_uiIndex <= 3 && m_apCommands[a_uiIndex])
        Unk7F2ABFA4(m_apCommands[a_uiIndex]);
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
    if (&TInputGCDeviceController::ms_oClass == TNULL)
        return 1;
    TINT iCount = 0;
    TUINT i = 0;
    while (TTRUE) {
        TInputDevice *pDevice = pInterface->GetDeviceByIndex(&TInputGCDeviceController::ms_oClass, i++);
        if (!pDevice)
            return iCount;
        if (static_cast<TInputGCDeviceController *>(pDevice)->IsEnabled())
            iCount++;
    }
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

TBOOL TUnk7F028174::Unk7F028164() { return TTRUE; }
void TUnk7F028174::Unk7F02816C() {}
void TUnk7F028174::Unk7F028170() {}
TUnk7F028174::~TUnk7F028174() {}

TDEFINE_CLASS_NORUNTIME(AInputMap, TObject, 0x10000, 1);

AInputMap::AInputMap(const TPString8 &a_rName)
    : m_Name(a_rName), m_DoodadToCommandMap(&lbl_80197624)
{
}

AInputMap::~AInputMap()
{
    m_DoodadToCommandMap.Clear();
}

TBOOL AInputMap::LoadFromProperties(PProperties &a_rProperties)
{
    m_DoodadToCommandMap.Clear();
    TDList<PProperty> &rProperties = a_rProperties.GetProperties();
    for (PProperty *pProperty = rProperties.Begin();
         pProperty != static_cast<PProperty *>(rProperties.End());
         pProperty = static_cast<PProperty *>(pProperty->Next())) {
        PPropertyValueArray *pArray = pProperty->GetValue().GetArray();
        TPString8 name = pProperty->GetName().GetName();
        TINT iCommand = TUnk801956AC::ms_pSingleton->GetCommandCode(name);
        for (TINT i = 0; i < pArray->Size(); i++) {
            TPString8 &rKey = pArray->GetValue(i)->GetTPString8();
            TPString8 key = rKey;
            TINT iDoodad = TUnk801956AC::ms_pSingleton->GetDoodadFromKey(key);
            m_DoodadToCommandMap.Insert(iDoodad, iCommand);
        }
    }
    return TTRUE;
}

AInputMap::Doodad AInputMap::GetCommandDoodad(TINT a_iCommand)
{
    CommandMap::Iterator it = m_DoodadToCommandMap.Begin();
    CommandMap::Node *pNode = it.GetNode();
    for (; pNode != m_DoodadToCommandMap.End().GetNode();
         pNode = static_cast<CommandMap::Node *>(T2GenericRedBlackTree::GetSuccessorOf(pNode))) {
        if (a_iCommand == pNode->m_Value.m_iCommand)
            return pNode->m_Value.m_iDoodad;
    }
    return -1;
}

template <> T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::T2RedBlackTree(T2Allocator *a_pAllocator)
    : T2GenericRedBlackTree(a_pAllocator)
{
}

template <> T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::~T2RedBlackTree()
{
}

AInputMap::CommandMap::CommandMap(T2Allocator *a_pAllocator)
    : T2RedBlackTree<Mapping, Comparator>(a_pAllocator)
{
}

AInputMap::CommandMap::~CommandMap() {}

AInputMap::CommandMap::Iterator AInputMap::CommandMap::Begin()
{
    return Iterator(static_cast<Node *>(GetFirstNode()));
}

AInputMap::CommandMap::Iterator AInputMap::CommandMap::End()
{
    return Iterator(static_cast<Node *>(&m_oRoot));
}

template <> void T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::DeleteNodes(Iterator *a_pIt, Iterator *a_pEnd)
{
    Node *pNode = a_pIt->m_pNode;
    while (pNode != a_pEnd->m_pNode) {
        Node *pNext = static_cast<Node *>(GetSuccessorOf(pNode));
        Delete(pNode);
        pNode = pNext;
    }
}

template <> void T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::Clear()
{
    AInputMap::CommandMap *pTree = static_cast<AInputMap::CommandMap *>(this);
    Iterator it = pTree->Begin();
    Iterator end = pTree->End();
    DeleteNodes(&it, &end);
}

template <> T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::Iterator T2RedBlackTree<AInputMap::Mapping, AInputMap::Comparator>::Insert(const AInputMap::Mapping &a_rValue)
{
    Node *pNode = m_pAllocator->template New<Node>(a_rValue);
    pNode->m_pRight = &ms_oNil;
    pNode->m_pLeft = &ms_oNil;

    Node *pCurrent = static_cast<Node *>(m_oRoot.m_pLeft);
    Node *pInsertTo = static_cast<Node *>(&m_oRoot);
    while (pCurrent != &ms_oNil) {
        pInsertTo = pCurrent;
        pCurrent = static_cast<Node *>(
            AInputMap::Comparator::Compare(pCurrent->m_Value, a_rValue) > 0 ? pCurrent->m_pLeft
                                                                           : pCurrent->m_pRight);
    }
    pNode->m_pParent = pInsertTo;
    if (pInsertTo == &m_oRoot || AInputMap::Comparator::Compare(pInsertTo->m_Value, a_rValue) > 0)
        pInsertTo->m_pLeft = pNode;
    else
        pInsertTo->m_pRight = pNode;
    T2GenericRedBlackTree::Insert(pNode);
    return pNode;
}

AInputMap::CommandMap::Iterator AInputMap::CommandMap::Insert(const TINT &a_rDoodad, const TINT &a_rCommand)
{
    Mapping oMapping;
    oMapping.m_iDoodad = a_rDoodad;
    oMapping.m_iCommand = a_rCommand;
    return T2RedBlackTree<Mapping, Comparator>::Insert(oMapping);
}

PPropertyName::~PPropertyName()
{
}
