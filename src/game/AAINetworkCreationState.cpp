// Unit 0x7F1B1768-0x7F1B4744: AAINetworkCreationState, the AI network
// editor (include/game/AAINetworkCreationState.h).
#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AAINetworkCreationState.h"
#include "game/AAINetwork.h"
#include "game/AAINode.h"
#include "game/AApplication.h"
#include "game/AFreeCamera.h"
#include "game/AGoddardSaveState.h"
#include "game/ANTEntityManager.h"
#include "game/ANTWorldEntity.h"
#include "game/AElektronFont.h"
#include "game/ACollisionManager2.h"
#include "game/AGUISystemView.h"
#include "game/ALevelPieceManager.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceKeyboard.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TKernelInterface.h"
#include "toshi/TMath.h"
#include "toshi/TMatrix44.h"
#include "toshi/TQuaternion.h"
#include "toshi/TScheduler.h"
#include "toshi/TMemory.h"
#include "toshi/TPString8.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"
#include "toshi/TVector2.h"

extern T2GlobalAllocator g_oGlobalAllocator;
void *Unk7F0060D4(void *a_pUnk) __asm__("Top__t6TStack2ZP16TGUIInputManageri8");

TDEFINE_CLASS(AAINetworkCreationState, AGameState, 0x10000, 16);

TINT AAINetworkCreationState::ms_iNumInstances = 0;
// The free camera's speed and turn speed.
static TFLOAT s_fCameraSpeed = 6.0f;
static TFLOAT s_fCameraTurnSpeed = 2.0f;
// The pointer is on a node closer than this, else on the link it points
// along (the cosine of the largest angle).
static TFLOAT s_fNodePickDistance = 0.3f;
static TFLOAT s_fLinkPickCos = 0.9f;

// The link move types' button names. External, so it is written here, before
// the functions' strings, as in the original.
struct AAIMoveTypeName {
    const TWCHAR *wszName;
    AAILink::MOVETYPE eMoveType;
};
extern const AAIMoveTypeName s_aAINetworkMoveTypes[] = {
    { TS16_LITERAL("\000W\000a\000l\000k\000"), AAILink::MOVETYPE_Walk },
    { TS16_LITERAL("\000J\000u\000m\000p\000"), AAILink::MOVETYPE_Jump },
};

AAINetworkCreationState::AAINetworkCreationState()
    : m_iMode(MODE_SELECT), m_pCamera(TNULL), m_vCameraForward(TVector4::VEC_POSZ), m_pHoverNode(TNULL),
      m_pHoverLink(TNULL), m_pSelectedNode(TNULL), m_pSelectedLink(TNULL), m_iOldNetworkShow(0),
      m_bSnapToGrid(TFALSE), m_bFreeCamera(TFALSE), m_bEntitiesHidden(TFALSE), m_oHiddenEntities(&g_oGlobalAllocator, 0x40, 0x40),
      m_bBuildAll(TFALSE), m_bQuit(TFALSE)
{
    ms_iNumInstances++;
    void *pInputMap = AInputMapManagerView::ms_pSingleton->GetInputMap(TPString8::Create(TStringPools::GetTPString8Pool(), "ANetworkEditState"));
    m_pInputMap = pInputMap;
    TUtil::MemClear(m_apButtons, sizeof(m_apButtons));
    m_pSelf = this;
}

AAINetworkCreationState::~AAINetworkCreationState()
{
    ms_iNumInstances--;
}

TBOOL AAINetworkCreationState::OnUpdate(TFLOAT a_fDeltaTime)
{
    if (m_bQuit) {
        RemoveSelf();
    } else {
        ALevelPieceManager::ms_pSingleton->Update(ACameraManager::GetSingleton()->GetCurrentCamera());
        if (m_iMode == MODE_SELECT || m_iMode == MODE_NEW_LINK) {
            if (!m_bFreeCamera)
                UpdateHover();
        }
        if (!m_bFreeCamera) {
            TVector4 vUnused;
            PickGround(vUnused, TNULL, TNULL);
        }
        AAINetwork::GetSingleton()->Unk7F1AFBB8(a_fDeltaTime);

        for (TINT i = 0; i < 2; i++) {
            if (m_aPointerButtons[i].m_bHeld)
                m_aPointerButtons[i].m_fTime += a_fDeltaTime;
            else
                m_aPointerButtons[i].m_fTime = 0.0f;
        }

        T2SList<ANTWorldEntity>::Iterator it = ANTEntityManager::ms_pSingleton->m_oEntities.Begin();
        T2SList<ANTWorldEntity>::Iterator end = ANTEntityManager::ms_pSingleton->m_oEntities.End();
        for (; it != end; it++)
            it->UpdateNetworkEdit(a_fDeltaTime);
    }
    return TTRUE;
}

void AAINetworkCreationState::CreateButtons()
{
    static const struct {
        const TWCHAR *wszText;
        void (*pfnCallback)(ADebugButton *a_pButton, CallbackData *a_pData);
    } s_aButtons[NUM_BUTTONS] = {
        { TS16_LITERAL("\000Q\000u\000i\000t\000"), OnQuitButton },
        { TS16_LITERAL("\000D\000e\000l\000e\000t\000e\000 \000L\000i\000n\000k\000"), OnDeleteLinkButton },
        { TS16_LITERAL("\000D\000e\000l\000e\000t\000e\000 \000N\000o\000d\000e\000"), OnDeleteNodeButton },
        { TS16_LITERAL("\000T\000e\000l\000e\000p\000o\000r\000t\000 \000N\000o\000d\000e\000"), OnTeleportNodeButton },
        { TS16_LITERAL("\000N\000e\000w\000 \000N\000o\000d\000e\000"), OnNewNodeButton },
        { TS16_LITERAL("\000N\000e\000w\000 \000L\000i\000n\000k\000"), OnNewLinkButton },
        { TS16_LITERAL("\000S\000a\000v\000e\000"), OnSaveButton },
        { TS16_LITERAL("\000A\000u\000t\000o\000 \000B\000u\000i\000l\000d\000"), OnAutoBuildButton },
        { TS16_LITERAL("\000C\000l\000e\000a\000r\000 \000A\000u\000t\000o\000 \000L\000i\000n\000k\000s\000"), OnClearAutoLinksButton },
        { TS16_LITERAL("\000C\000l\000e\000a\000r\000 \000L\000i\000n\000k\000s\000"), OnClearLinksButton },
        { TS16_LITERAL("\000D\000e\000l\000e\000t\000e\000 \000A\000l\000l\000 \000N\000o\000d\000e\000s\000"), OnDeleteAllNodesButton },
        { TS16_LITERAL("\000C\000l\000e\000a\000r\000 \000A\000u\000t\000o\000 \000N\000o\000d\000e\000s\000"), OnClearAutoNodesButton },
        { TS16_LITERAL("\000F\000l\000o\000o\000d\000 \000C\000h\000e\000c\000k\000"), OnFloodCheckButton },
        { TS16_LITERAL("\000A\000u\000t\000o\000 \000P\000l\000a\000c\000e\000 \000N\000o\000d\000e\000s\000"), OnAutoPlaceNodesButton },
        { TS16_LITERAL("\000T\000o\000g\000g\000l\000e\000 \000E\000n\000t\000i\000t\000y\000 \000V\000i\000s\000"), OnToggleEntityVisButton },
        { TS16_LITERAL("\000S\000n\000a\000p\000 \000T\000o\000 \000G\000r\000i\000d\000"), OnSnapToGridButton },
        { TS16_LITERAL("\000A\000u\000t\000o\000 \000B\000u\000i\000l\000t\000"), OnAutoBuiltButton },
        { TS16_LITERAL("\000W\000a\000l\000k\000a\000b\000l\000e\000 \000L\000i\000n\000k\000"), OnWalkableLinkButton },
    };

    TFLOAT fX = 0.0f;
    TFLOAT fY = 0.0f;
    TFLOAT fMaxWidth = 0.0f;
    for (TINT i = 0; i < NUM_BUTTONS; i++) {
        m_apButtons[i] = new ADebugButton(&g_oDebugButtonStyle, ADebugFont::ms_pSingleton);
        m_apButtons[i]->SetVisible(TTRUE);
        m_apButtons[i]->SetText(s_aButtons[i].wszText);
        m_apButtons[i]->SetCallback((ADebugButton::t_Callback)s_aButtons[i].pfnCallback, &m_pSelf);
        m_apButtons[i]->SetAttachment(0, 0);
        m_apButtons[i]->SetTransform(fX, fY, 0.0f);
        TFLOAT fWidth, fHeight;
        m_apButtons[i]->GetDimensions(fWidth, fHeight);
        fY += fHeight;
        fMaxWidth = TMath::Max(fMaxWidth, fWidth);
        AGUISystemView::ms_pSingleton->GetRootElement()->AddChildTail(m_apButtons[i]);
    }
    for (TINT i = 0; i < NUM_BUTTONS; i++) {
        m_apButtons[i]->GetDimensions(fX, fY);
        m_apButtons[i]->SetDimensions(fMaxWidth, fY);
    }
}

void AAINetworkCreationState::DestroyButtons()
{
    for (TINT i = 0; i < NUM_BUTTONS; i++) {
        ADebugButton *pButton = m_apButtons[i];
        pButton->RemoveFromParent();
        delete m_apButtons[i];
        m_apButtons[i] = TNULL;
    }
}

void AAINetworkCreationState::OnInsertion()
{
    CreateButtons();
    m_apButtons[BUTTON_DELETE_LINK]->SetVisible(TFALSE);
    m_apButtons[BUTTON_DELETE_NODE]->SetVisible(TFALSE);
    m_apButtons[BUTTON_FLOOD_CHECK]->SetVisible(TFALSE);
    m_apButtons[BUTTON_TELEPORT_NODE]->SetVisible(TFALSE);
    m_apButtons[BUTTON_WALKABLE_LINK]->m_uiFlags &= ~1;
    m_apButtons[BUTTON_AUTO_BUILT]->m_uiFlags &= ~1;
    AGameState::OnInsertion();
}

void AAINetworkCreationState::OnRemoval()
{
    DestroyButtons();
    AGameState::OnRemoval();
}

void AAINetworkCreationState::OnActivate()
{
    AGameState::OnActivate();
    m_pCamera = ACameraManager::GetSingleton()->GetCurrentCamera();
    m_vCameraForward = m_pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    m_vCameraForward.NormaliseXZ();
    m_iOldNetworkShow = AAINetwork::GetSingleton()->m_oShow.GetInt();
    AAINetwork::GetSingleton()->m_oShow.SetInt(1);
    TUtil::MemSet(m_aPointerButtons, 0, sizeof(m_aPointerButtons));
    ((TGUIScreen *)AGUISystemView::ms_pSingleton->m_pUnk4)->SetPointerVisible(TTRUE);

    T2SList<ANTWorldEntity>::Iterator it = ANTEntityManager::ms_pSingleton->m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = ANTEntityManager::ms_pSingleton->m_oEntities.End();
    for (; it != end; it++)
        it->RemoveNetworkNodes();
}

void AAINetworkCreationState::OnDeactivate()
{
    m_pCamera = TNULL;
    AGameState::OnDeactivate();
    AAINetwork::GetSingleton()->m_oShow.m_iValue = m_iOldNetworkShow;

    T2SList<ANTWorldEntity>::Iterator it = ANTEntityManager::ms_pSingleton->m_oEntities.Begin();
    T2SList<ANTWorldEntity>::Iterator end = ANTEntityManager::ms_pSingleton->m_oEntities.End();
    for (; it != end; it++)
        it->AddNetworkNodes();
}

TBOOL AAINetworkCreationState::ProcessInput(const TInputInterface::InputEvent *a_pInputEvent)
{
    TBOOL bHandled = TTRUE;
    TGUIScreen *pScreen = (TGUIScreen *)AGUISystemView::ms_pSingleton->m_pUnk4;
    if (!pScreen->m_bRolloverUpdated)
        (*(TGUIInputManager **)Unk7F0060D4(&pScreen->m_iInputManagerTop))->DoRolloverUpdate();

    if (pScreen == pScreen->m_pWidgetUnderPointer) {
        if (m_bFreeCamera && m_pCamera->HandleSticks((AStickEventView *)a_pInputEvent))
            return TTRUE;

        for (TINT i = 0; i < NUM_BUTTONS; i++) {
            if (m_apButtons[i]->m_bPressed)
                return AGameState::ProcessInput(a_pInputEvent);
        }

        switch (a_pInputEvent->m_iDoodad) {
        case TInputDeviceMouse::BUTTON_1:
            switch (a_pInputEvent->m_eEventType) {
            case TInputInterface::EVENT_TYPE_GONE_DOWN:
                m_aPointerButtons[0].m_bHeld = TTRUE;
                OnPointerButtonDown(0);
                a_pInputEvent->StartRepeat();
                break;
            case TInputInterface::EVENT_TYPE_REPEAT:
                OnPointerButtonHeld(0);
                break;
            case TInputInterface::EVENT_TYPE_GONE_UP:
                m_aPointerButtons[0].m_bHeld = TFALSE;
                OnPointerButtonUp(0);
                break;
            default:
                bHandled = TFALSE;
            }
            break;
        case TInputDeviceMouse::BUTTON_2:
            switch (a_pInputEvent->m_eEventType) {
            case TInputInterface::EVENT_TYPE_GONE_DOWN:
                m_aPointerButtons[1].m_bHeld = TTRUE;
                OnPointerButtonDown(1);
                a_pInputEvent->StartRepeat();
                break;
            case TInputInterface::EVENT_TYPE_REPEAT:
                OnPointerButtonHeld(1);
                break;
            case TInputInterface::EVENT_TYPE_GONE_UP:
                m_aPointerButtons[1].m_bHeld = TFALSE;
                OnPointerButtonUp(1);
                break;
            default:
                bHandled = TFALSE;
            }
            break;
        case TInputDeviceKeyboard::KEY_DECIMAL:
            if (m_iMode == MODE_SELECT)
                OnDeleteNode(TNULL, TNULL);
            else
                bHandled = TFALSE;
            break;
        case TInputDeviceKeyboard::KEY_C:
            if (a_pInputEvent->m_eEventType == TInputInterface::EVENT_TYPE_GONE_DOWN) {
                TBOOL bFreeCamera = m_bFreeCamera;
                m_bFreeCamera = bFreeCamera ^ 1;
                ((TGUIScreen *)AGUISystemView::ms_pSingleton->m_pUnk4)->SetPointerVisible(bFreeCamera);
                if (!m_bFreeCamera) {
                    m_vCameraForward = m_pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
                    m_vCameraForward.NormaliseXZ();
                }
                bHandled = TTRUE;
            }
            break;
        default:
            bHandled = TFALSE;
        }
        if (bHandled)
            return bHandled;
    }
    return AGameState::ProcessInput(a_pInputEvent);
}

// The identity quaternion (in .bss, set by the quaternion unit).
extern const TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");

// Unless the free camera has the input, the commands move the camera
// (repeated while the key is held) and the selected node up and down.
TBOOL AAINetworkCreationState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_bFreeCamera)
        return AGameState::ProcessCommand(a_iCommand, a_pInputEvent);
    TFLOAT fDeltaTime = g_pKernel->m_pScheduler->m_DeltaTime;
    switch (a_iCommand) {
    case 0x1A:
        m_pCamera->SetTranslation(m_pCamera->GetMatrix().GetTranslation() + TVector4::VEC_NEGY * fDeltaTime * s_fCameraSpeed);
        a_pInputEvent->StartRepeat();
        break;
    case 0x1B:
        m_pCamera->SetTranslation(m_pCamera->GetMatrix().GetTranslation() + TVector4::VEC_POSY * fDeltaTime * s_fCameraSpeed);
        a_pInputEvent->StartRepeat();
        break;
    case 0x14:
        m_pCamera->SetTranslation(m_pCamera->GetMatrix().GetTranslation() + m_vCameraForward * fDeltaTime * s_fCameraSpeed);
        a_pInputEvent->StartRepeat();
        break;
    case 0x16:
        m_pCamera->SetTranslation(m_pCamera->GetMatrix().GetTranslation() - m_vCameraForward * fDeltaTime * s_fCameraSpeed);
        a_pInputEvent->StartRepeat();
        break;
    case 0x12: {
        TVector4 vSide;
        vSide.CrossProduct(TVector4::VEC_POSY, m_vCameraForward);
        TVector4 vNew;
        TVector4 vPosition = m_pCamera->GetMatrix().GetTranslation() - vSide * fDeltaTime * s_fCameraSpeed;
        vNew = vPosition;
        m_pCamera->SetTranslation(vNew);
        a_pInputEvent->StartRepeat();
        break;
    }
    case 0x13: {
        TVector4 vSide;
        vSide.CrossProduct(TVector4::VEC_POSY, m_vCameraForward);
        TVector4 vNew;
        TVector4 vPosition = m_pCamera->GetMatrix().GetTranslation() + vSide * fDeltaTime * s_fCameraSpeed;
        vNew = vPosition;
        m_pCamera->SetTranslation(vNew);
        a_pInputEvent->StartRepeat();
        break;
    }
    case 0x1C: {
        TQuaternion qRotation = g_oIdentityQuat;
        qRotation.RotateAroundAxis(TVector4::VEC_POSY, -fDeltaTime * s_fCameraTurnSpeed);
        TMatrix44 mCamera = m_pCamera->GetMatrix();
        TVector4 vTranslation;
        TMatrix44 mRotation;
        mRotation.SetFromQuaternion(qRotation);
        mCamera.GetTranslation(vTranslation);
        mCamera.GetTranslation() = TVector4::VEC_ZERO;
        mRotation.Multiply(mCamera);
        mRotation.SetTranslation(vTranslation);
        m_pCamera->SetMatrix(mRotation);
        m_vCameraForward = mRotation.AsBasisVector4(BASISVECTOR_FORWARD);
        m_vCameraForward.NormaliseXZ();
        a_pInputEvent->StartRepeat();
        break;
    }
    case 0x1D: {
        TQuaternion qRotation = g_oIdentityQuat;
        qRotation.RotateAroundAxis(TVector4::VEC_POSY, fDeltaTime * s_fCameraTurnSpeed);
        TMatrix44 mCamera = m_pCamera->GetMatrix();
        TMatrix44 mRotation;
        mRotation.SetFromQuaternion(qRotation);
        TVector4 vTranslation = mCamera.GetTranslation();
        mCamera.GetTranslation() = TVector4::VEC_ZERO;
        mRotation.Multiply(mCamera);
        mRotation.SetTranslation(vTranslation);
        m_pCamera->SetMatrix(mRotation);
        m_vCameraForward = mRotation.AsBasisVector4(BASISVECTOR_FORWARD);
        m_vCameraForward.NormaliseXZ();
        a_pInputEvent->StartRepeat();
        break;
    }
    case 0x32:
        if (m_pSelectedNode) {
            TVector4 vPosition = m_pSelectedNode->m_vPosition;
            vPosition.y += 0.05f;
            m_pSelectedNode->m_vPosition = vPosition;
        }
        break;
    case 0x33:
        if (m_pSelectedNode) {
            TVector4 vPosition = m_pSelectedNode->m_vPosition;
            vPosition.y -= 0.05f;
            m_pSelectedNode->m_vPosition = vPosition;
        }
        break;
    }
    return AGameState::ProcessCommand(a_iCommand, a_pInputEvent);
}

void AAINetworkCreationState::SetMode(TINT a_iMode)
{
    if (m_iMode == MODE_FLOOD_CHECK)
        AAINetwork::GetSingleton()->m_oShow.m_iValue = 1;

    switch (a_iMode) {
    case MODE_NEW_LINK:
    case MODE_NEW_NODE:
        for (TINT i = 0; i < NUM_BUTTONS; i++)
            m_apButtons[i]->SetVisible(TFALSE);
        break;
    case MODE_FLOOD_CHECK:
        for (TINT i = 0; i < NUM_BUTTONS; i++)
            m_apButtons[i]->SetVisible(TFALSE);
        AAINetwork::GetSingleton()->m_oShow.SetInt(0);
        break;
    case MODE_SELECT:
        for (TINT i = 0; i < NUM_BUTTONS; i++)
            m_apButtons[i]->SetVisible(TTRUE);
        m_apButtons[BUTTON_DELETE_LINK]->SetVisible(m_pSelectedLink != TNULL);
        m_apButtons[BUTTON_DELETE_NODE]->SetVisible(m_pSelectedNode != TNULL);
        m_apButtons[BUTTON_FLOOD_CHECK]->SetVisible(m_pSelectedNode != TNULL);
        m_apButtons[BUTTON_TELEPORT_NODE]->SetVisible(m_pSelectedNode != TNULL);
        break;
    default:
        for (TINT i = 0; i < NUM_BUTTONS; i++)
            m_apButtons[i]->SetVisible(TFALSE);
    }
    m_iMode = a_iMode;
}

void AAINetworkCreationState::OnQuitButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnQuit(a_pButton, a_pData);
}

// Shows the entities that Toggle Entity Vis hid, and quits.
TBOOL AAINetworkCreationState::OnQuit(ADebugButton *a_pButton, CallbackData *a_pData)
{
    if (m_bEntitiesHidden) {
        for (TINT i = 0; i < m_oHiddenEntities.Size(); i++) {
            m_oHiddenEntities.At(i).m_pEntity->SetVisible(m_oHiddenEntities.At(i).m_iWasVisible);
            m_oHiddenEntities.At(i).m_pEntity->SetInHash(m_oHiddenEntities.At(i).m_bWasInHash);
        }
        m_bEntitiesHidden = TFALSE;
        m_oHiddenEntities.Clear();
    }
    m_bQuit = TTRUE;
    return TTRUE;
}

void AAINetworkCreationState::OnDeleteLinkButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnDeleteLink(a_pButton, a_pData);
}

TBOOL AAINetworkCreationState::OnDeleteLink(ADebugButton *a_pButton, CallbackData *a_pData)
{
    if (m_pSelectedLink) {
        AAINetwork::GetSingleton()->DeleteLink(m_pSelectedLink);
        m_pSelectedLink = TNULL;
        m_apButtons[BUTTON_DELETE_LINK]->SetVisible(TFALSE);
        m_bBuildAll = TTRUE;
    }
    return TTRUE;
}

void AAINetworkCreationState::OnDeleteNodeButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnDeleteNode(a_pButton, a_pData);
}

TBOOL AAINetworkCreationState::OnDeleteNode(ADebugButton *a_pButton, CallbackData *a_pData)
{
    if (m_pSelectedNode) {
        AAINetwork::GetSingleton()->DeleteNode(m_pSelectedNode);
        m_pSelectedNode = TNULL;
        m_apButtons[BUTTON_DELETE_NODE]->SetVisible(TFALSE);
        m_apButtons[BUTTON_FLOOD_CHECK]->SetVisible(TFALSE);
        m_bBuildAll = TTRUE;
    }
    return TTRUE;
}

void AAINetworkCreationState::OnNewNodeButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnNewNode(a_pButton, a_pData);
}

TBOOL AAINetworkCreationState::OnNewNode(ADebugButton *a_pButton, CallbackData *a_pData)
{
    if (m_iMode == MODE_SELECT)
        SetMode(MODE_NEW_NODE);
    return TTRUE;
}

void AAINetworkCreationState::OnNewLinkButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnNewLink(a_pButton, a_pData);
}

TBOOL AAINetworkCreationState::OnNewLink(ADebugButton *a_pButton, CallbackData *a_pData)
{
    if (m_iMode == MODE_SELECT)
        SetMode(MODE_NEW_LINK);
    return TTRUE;
}

void AAINetworkCreationState::OnSaveButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnSave(a_pButton, a_pData);
}

// Saving does nothing.
TBOOL AAINetworkCreationState::OnSave(ADebugButton *a_pButton, CallbackData *a_pData)
{
    return TTRUE;
}

void AAINetworkCreationState::OnAutoBuildButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    AAINetwork::GetSingleton()->AutoBuildLinks();
    (*a_pData)->m_bBuildAll = TFALSE;
}

void AAINetworkCreationState::OnClearAutoLinksButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    AAINetwork::GetSingleton()->DeleteAutoLinks();
    (*a_pData)->m_bBuildAll = TFALSE;
}

void AAINetworkCreationState::OnClearLinksButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    AAINetwork::GetSingleton()->DeleteAllLinks();
    (*a_pData)->m_bBuildAll = TFALSE;
}

void AAINetworkCreationState::OnDeleteAllNodesButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    AAINetwork::GetSingleton()->Clear();
    (*a_pData)->m_bBuildAll = TFALSE;
}

void AAINetworkCreationState::OnClearAutoNodesButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    AAINetwork::GetSingleton()->DeleteAutoNodes();
    (*a_pData)->m_bBuildAll = TFALSE;
}

void AAINetworkCreationState::OnSnapToGridButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->m_bSnapToGrid ^= 1;
}

// Unread strings of a function the linker removed (see the .rodata pool).
static TSTRIPPED const TCHAR *AAINetworkCreationState_StrippedStrings(TBOOL a_bChecked)
{
    return a_bChecked ? "Debug_ButtonChecked" : "Debug_ButtonUnChecked";
}

// Switches the selected link between auto and manual linked (its flag 1).
void AAINetworkCreationState::OnAutoBuiltButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    if ((*a_pData)->m_pSelectedLink) {
        if ((*a_pData)->m_pSelectedLink->IsFlagged(1)) {
            a_pButton->SetText(TS16_LITERAL("\000M\000a\000n\000u\000a\000l\000 \000l\000i\000n\000k\000e\000d\000"));
            (*a_pData)->m_pSelectedLink->ClearFlag(1);
        } else {
            a_pButton->SetText(TS16_LITERAL("\000A\000u\000t\000o\000 \000l\000i\000n\000k\000e\000d\000"));
            (*a_pData)->m_pSelectedLink->SetFlag(1);
        }
    }
}

void AAINetworkCreationState::OnAutoPlaceNodesButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    AAINetwork::GetSingleton()->AutoPlaceNodes();
    (*a_pData)->m_bBuildAll = TTRUE;
}

void AAINetworkCreationState::OnWalkableLinkButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->OnWalkableLink(a_pButton, a_pData);
}

void AAINetworkCreationState::OnFloodCheckButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    (*a_pData)->SetMode(MODE_FLOOD_CHECK);
}

// Switches the selected node's flag 0x100 (teleport). The label says
// the opposite of the flag.
void AAINetworkCreationState::OnTeleportNodeButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    AAINode *pNode = (*a_pData)->m_pSelectedNode;
    if (pNode) {
        if (!pNode->IsFlagged(0x100))
            pNode->SetFlag(0x100);
        else
            pNode->ClearFlag(0x100);
        (*a_pData)->m_apButtons[BUTTON_TELEPORT_NODE]->SetText((*a_pData)->m_pSelectedNode->IsFlagged(0x100) ? TS16_LITERAL("\000T\000e\000l\000e\000p\000o\000r\000t\000=\000f\000a\000l\000s\000e\000")
                                                                                                    : TS16_LITERAL("\000T\000e\000l\000e\000p\000o\000r\000t\000=\000t\000r\000u\000e\000"));
    }
}

// Gives the selected link the next move type, and shows its name.
TBOOL AAINetworkCreationState::OnWalkableLink(ADebugButton *a_pButton, CallbackData *a_pData)
{
    if (!m_pSelectedLink)
        return TFALSE;

    TINT i;
    for (i = 0; i < 2; i++) {
        if (TStringManager::String16CompareNoCase(s_aAINetworkMoveTypes[i].wszName, a_pButton->m_strText.GetString()) == 0)
            break;
    }
    if (i == 2)
        i = -1;
    i++;
    if (i > 1)
        i = 0;
    a_pButton->SetText(s_aAINetworkMoveTypes[i].wszName);
    m_pSelectedLink->SetMoveType(s_aAINetworkMoveTypes[i].eMoveType);
    return TTRUE;
}

// Hides every entity, or shows those it hid.
void AAINetworkCreationState::OnToggleEntityVisButton(ADebugButton *a_pButton, CallbackData *a_pData)
{
    if ((*a_pData)->m_bEntitiesHidden) {
        for (TINT i = 0; i < (*a_pData)->m_oHiddenEntities.Size(); i++) {
            (*a_pData)->m_oHiddenEntities.At(i).m_pEntity->SetVisible((*a_pData)->m_oHiddenEntities.At(i).m_iWasVisible);
            (*a_pData)->m_oHiddenEntities.At(i).m_pEntity->SetInHash((*a_pData)->m_oHiddenEntities.At(i).m_bWasInHash);
        }
        (*a_pData)->m_bEntitiesHidden = TFALSE;
        (*a_pData)->m_oHiddenEntities.Clear();
        a_pButton->SetText(TS16_LITERAL("\000H\000i\000d\000e\000 \000E\000n\000t\000i\000t\000i\000e\000s\000"));
    } else {
        a_pButton->SetText(TS16_LITERAL("\000S\000h\000o\000w\000 \000E\000n\000t\000i\000t\000i\000e\000s\000"));
        T2SList<ANTWorldEntity>::Iterator it = ANTEntityManager::ms_pSingleton->m_oEntities.Begin();
        T2SList<ANTWorldEntity>::Iterator end = ANTEntityManager::ms_pSingleton->m_oEntities.End();
        for (; it != end; it++) {
            ANTWorldEntity *pEntity = it;
            HiddenEntity oHidden;
            oHidden.m_pEntity = pEntity;
            oHidden.m_bWasInHash = (pEntity->m_ucEntityBits >> 2) & 1;
            oHidden.m_iWasVisible = pEntity->IsVisible();
            (*a_pData)->m_oHiddenEntities.PushBack(oHidden);
            pEntity->SetInHash(TFALSE);
            pEntity->SetVisible(0);
        }
        (*a_pData)->m_bEntitiesHidden = TTRUE;
    }
}

void AAINetworkCreationState::SelectLink(AAILink *a_pLink)
{
    m_pSelectedLink = a_pLink;
    if (a_pLink) {
        const TWCHAR *wszAutoBuilt = TS16_LITERAL("\000A\000u\000t\000o\000 \000l\000i\000n\000k\000e\000d\000");
        m_apButtons[BUTTON_AUTO_BUILT]->SetText(wszAutoBuilt);
        m_apButtons[BUTTON_AUTO_BUILT]->Show();
        for (TINT i = 0; i < 2; i++) {
            if (m_pSelectedLink->m_iMoveType == s_aAINetworkMoveTypes[i].eMoveType) {
                m_apButtons[BUTTON_WALKABLE_LINK]->SetText(s_aAINetworkMoveTypes[i].wszName);
                m_apButtons[BUTTON_WALKABLE_LINK]->Show();
                return;
            }
        }
    } else {
        m_apButtons[BUTTON_WALKABLE_LINK]->m_uiFlags &= ~1;
        m_apButtons[BUTTON_AUTO_BUILT]->m_uiFlags &= ~1;
    }
}

// Casts a ray from the pointer into the world; a_rOut is where it hits the
// ground (on the grid when it snaps). The ray isn't made from the pointer
// position: it stays at zero, so nothing is ever hit.
TBOOL AAINetworkCreationState::PickGround(TVector4 &a_rOut, TVector4 *a_pRayStart, TVector4 *a_pRayDirection)
{
    TVector4 vStart = TVector4::VEC_ZERO;
    TVector4 vDirection = TVector4::VEC_ZERO;
    TGUIScreen *pScreen = (TGUIScreen *)AGUISystemView::ms_pSingleton->m_pUnk4;
    TVector2 vPointer(pScreen->m_iPointerX, pScreen->m_iPointerY);

    if (a_pRayStart)
        *a_pRayStart = vStart;
    if (a_pRayDirection)
        *a_pRayDirection = vDirection;

    TFLOAT fDistance = 100.0f;
    ACollisionHitList oHits;
    ACollisionObject *pHit = ACollisionManager2::ms_pSingleton->CollideRay(vStart, vDirection, fDistance, &oHits, TNULL, TNULL, 1, 0x40, 0x2F);
    if (pHit && pHit->m_iOwnerKind == 0) {
        a_rOut = vStart + vDirection * fDistance;
        if (m_bSnapToGrid)
            SnapToGrid(a_rOut);
        return TTRUE;
    }
    return TFALSE;
}

void AAINetworkCreationState::OnPointerButtonDown(TINT a_iButton)
{
    if (a_iButton != 0)
        return;

    switch (m_iMode) {
    case MODE_SELECT:
    case MODE_NEW_LINK:
        if (m_pHoverNode) {
            m_pSelectedNode = m_pHoverNode;
            SelectLink(TNULL);
            if (m_iMode == MODE_SELECT) {
                m_apButtons[BUTTON_DELETE_LINK]->SetVisible(TFALSE);
                m_apButtons[BUTTON_DELETE_NODE]->SetVisible(TTRUE);
                m_apButtons[BUTTON_FLOOD_CHECK]->SetVisible(TTRUE);
                m_apButtons[BUTTON_TELEPORT_NODE]->SetVisible(TTRUE);
                m_apButtons[BUTTON_TELEPORT_NODE]->SetText(m_pSelectedNode->IsFlagged(0x100) ? TS16_LITERAL("\000T\000e\000l\000e\000p\000o\000r\000t\000=\000f\000a\000l\000s\000e\000")
                                                                                         : TS16_LITERAL("\000T\000e\000l\000e\000p\000o\000r\000t\000=\000t\000r\000u\000e\000"));
            }
        } else if (m_pHoverLink && m_iMode != MODE_NEW_LINK) {
            m_pSelectedNode = TNULL;
            SelectLink(m_pHoverLink);
            if (m_iMode == MODE_SELECT) {
                m_apButtons[BUTTON_DELETE_LINK]->SetVisible(TTRUE);
                m_apButtons[BUTTON_DELETE_NODE]->SetVisible(TFALSE);
                m_apButtons[BUTTON_FLOOD_CHECK]->SetVisible(TFALSE);
            }
        } else {
            m_pSelectedNode = TNULL;
            SelectLink(TNULL);
            m_apButtons[BUTTON_DELETE_LINK]->SetVisible(TFALSE);
            m_apButtons[BUTTON_DELETE_NODE]->SetVisible(TFALSE);
            m_apButtons[BUTTON_FLOOD_CHECK]->SetVisible(TFALSE);
            m_apButtons[BUTTON_TELEPORT_NODE]->SetVisible(TFALSE);
        }
        break;
    case MODE_NEW_NODE: {
        TVector4 vPosition;
        if (PickGround(vPosition, TNULL, TNULL)) {
            AAINode *pNode = AAINetwork::GetSingleton()->CreateNode();
            pNode->m_vPosition = vPosition;
            AAINodeHash::GetSingleton()->Hash(pNode);
            m_bBuildAll = TTRUE;
        }
        break;
    }
    case MODE_FLOOD_CHECK: {
        TVector4 vPosition;
        if (PickGround(vPosition, TNULL, TNULL)) {
            T2DynamicVector<AAINode *> oPath(&g_oGlobalAllocator, 0x40, 0x40);
            AAINode *pGoal = AAINetwork::GetSingleton()->GetClosestNode(vPosition, 10.0f, TNULL, 0);
            AAINetwork::GetSingleton()->FindPath(m_pSelectedNode, pGoal, &oPath, TNULL, -1, 1, TNULL);
        }
        break;
    }
    }
}

void AAINetworkCreationState::OnPointerButtonHeld(TINT a_iButton)
{
    if (a_iButton != 0)
        return;

    switch (m_iMode) {
    case MODE_SELECT:
        // Held long enough on the selected node: drag it.
        if (m_pSelectedNode && m_aPointerButtons[a_iButton].m_fTime > 0.2f)
            SetMode(MODE_DRAG);
        break;
    case MODE_DRAG: {
        TVector4 vPosition;
        if (PickGround(vPosition, TNULL, TNULL)) {
            m_pSelectedNode->m_vPosition = vPosition;
            AAINodeHash::GetSingleton()->Release(m_pSelectedNode);
            AAINodeHash::GetSingleton()->Hash(m_pSelectedNode);
        }
        break;
    }
    case MODE_NEW_LINK: {
        TVector4 vPosition;
        if (PickGround(vPosition, TNULL, TNULL) && m_pSelectedNode && m_pHoverNode && m_pHoverNode != m_pSelectedNode)
            m_pSelectedNode->GetLinkTo(m_pHoverNode);
        break;
    }
    }
}

void AAINetworkCreationState::OnPointerButtonUp(TINT a_iButton)
{
    switch (a_iButton) {
    case 0:
        switch (m_iMode) {
        case MODE_DRAG:
            SetMode(MODE_SELECT);
            break;
        case MODE_NEW_LINK: {
            // Links the selected node to the node under the pointer.
            TVector4 vPosition;
            if (PickGround(vPosition, TNULL, TNULL) && m_pSelectedNode && m_pHoverNode &&
                !m_pSelectedNode->GetLinkTo(m_pHoverNode) && m_pHoverNode != m_pSelectedNode) {
                AAILink *pLink = AAINetwork::GetSingleton()->CreateLink(m_pSelectedNode, m_pHoverNode);
                pLink->SetFlag(2);
                m_bBuildAll = TTRUE;
            }
            break;
        }
        }
        break;
    case 1:
        // The right button cancels the graph tools.
        switch (m_iMode) {
        case MODE_NEW_LINK:
        case MODE_NEW_NODE:
        case MODE_FLOOD_CHECK:
            SetMode(MODE_SELECT);
            break;
        }
        break;
    }
}

// The grid size, 4.0f, a constant in .sdata2 that the code reads (the
// division isn't folded); this compile can't place it there.
extern const TFLOAT g_fNetworkGridSize __asm__("g_fNetworkGridSize");

void AAINetworkCreationState::SnapToGrid(TVector4 &a_rPosition)
{
    const TFLOAT fGridSize = g_fNetworkGridSize;
    TFLOAT fZ = a_rPosition.z / fGridSize;
    a_rPosition.x = TMath::Round(a_rPosition.x / fGridSize) * fGridSize;
    a_rPosition.z = TMath::Round(fZ) * fGridSize;

    // Onto the ground above, or else below.
    TVector4 vDirection = TVector4::VEC_POSY;
    TFLOAT fDistance = 5.0f;
    if (!ACollisionManager2::ms_pSingleton->CollideRaySolidFast(a_rPosition, vDirection, fDistance, TNULL, TNULL, 1, -0xB1, 0x27)) {
        vDirection = TVector4::VEC_NEGY;
        if (!ACollisionManager2::ms_pSingleton->CollideRaySolidFast(a_rPosition, vDirection, fDistance, TNULL, TNULL, 1, -0xB1, 0x27))
            return;
    }
    a_rPosition.Add(vDirection * fDistance);
}

// Finds what the pointer is on: a node its ray goes through (one of those
// near the camera), else the node under it if it is close enough, else the
// link of that node it points along.
void AAINetworkCreationState::UpdateHover()
{
    m_pHoverNode = TNULL;
    m_pHoverLink = TNULL;

    TVector4 vRayStart, vPosition, vRayDirection;
    TBOOL bOnGround = PickGround(vPosition, &vRayStart, &vRayDirection);

    AFreeCamera *pCamera = m_pCamera;
    AAINetwork::ClosestNodes oNodes;
    AAINetwork::GetSingleton()->GetClosestNodes(pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION) + vRayDirection * 10.0f, oNodes, 500, 20.0f, 0xFF);

    AAINetwork::ClosestNodes::Iterator it;
    AAINetwork::ClosestNodes::Iterator itEnd = oNodes.End();
    for (it = oNodes.Begin(); it != itEnd; ++it) {
        static TVector4 s_vNodeSize(0.12f, 0.12f, 0.12f, 1.0f);
        TFLOAT fDistance = 100.0f;
        if (TMath::RayVsAABB(vRayStart, vRayDirection, it.Value().pNode->m_vPosition, s_vNodeSize, fDistance)) {
            m_pHoverNode = it.Value().pNode;
            return;
        }
    }

    if (!bOnGround)
        return;

    AAINetwork::ClosestNodes oNearNodes;
    AAINode *pNode = AAINetwork::GetSingleton()->GetClosestNode(vPosition, 20.0f, TNULL, 0);
    if (!pNode)
        return;

    TVector4 vToPointer = vPosition - pNode->m_vPosition;
    AAILink *pLink = TNULL;
    TBOOL bOnNode = TTRUE;
    vToPointer.Normalise();
    if (TVector4::Distance(vPosition, pNode->m_vPosition) >= s_fNodePickDistance) {
        bOnNode = TFALSE;
        // Through a reference made before the loop: pNode->m_oLinks in the
        // loop test leaves GCSE inserting &m_oLinks inside the loop's
        // start, and loop.c then skips the loop as "phony".
        T2DynamicVector<AAILink *> &rLinks = pNode->m_oLinks;
        for (TINT i = 0; i < rLinks.Size(); i++) {
            AAILink *pCur = rLinks.At(i);
            AAINode *pOther = (pNode == pCur->m_pNodeA) ? pCur->m_pNodeB : pCur->m_pNodeA;
            TVector4 vLink = pOther->m_vPosition - pNode->m_vPosition;
            vLink.Normalise();
            if (TVector4::DotProduct3(vLink, vToPointer) >= s_fLinkPickCos) {
                pLink = rLinks.At(i);
                break;
            }
        }
    }

    if (pLink) {
        TVector4 vOffset = TVector4::VEC_NEGY * 0.05f;
        TVector4 vStart = pNode->m_vPosition + vOffset;
        AAINode *pOther = (pNode == pLink->m_pNodeA) ? pLink->m_pNodeB : pLink->m_pNodeA;
        TVector4 vEnd = pOther->m_vPosition + vOffset;
        m_pHoverLink = pLink;
    } else if (bOnNode) {
        TVector4 vNode = pNode->m_vPosition;
        m_pHoverNode = pNode;
    }
}

// An unread -1.0f at the end of the original constants.
static TSTRIPPED TFLOAT AAINetworkCreationState_StrippedConstant() { return -1.0f; }
