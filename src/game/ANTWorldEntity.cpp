// Unit 0x7F081F8C-0x7F0848B4 (was game/ANTWorldEntity.cpp): ANTWorldEntity,
// the base of the game's world entities (include/game/ANTWorldEntity.h):
// its components, its sequence commands, its markers, its level of
// detail, and the map of named entities.
#include <new>

// The "" and "[ERROR] %s is to long" strings in .rodata come from this
// header.
#include "toshi/TRenderName.h"
#include "game/ANTWorldEntity.h"
#include "game/AApplication.h"
#include "game/ACamera.h"
#include "game/AEntityHash.h"
#include "game/AFreeCamera.h"
#include "game/ANTCharEntity.h"
#include "game/ASSeq.h"
#include "game/ASSeqController.h"
#include "game/AEntityParams.h"
#include "game/ATargetMarker.h"
#include "game/TMathAngleBetweenXZ.h"
#include "game/AGameplayData.h"
#include "game/ACollisionObject.h"
#include "toshi/T2GlobalAllocator.h"
#include "toshi/TStringManager.h"

extern T2GlobalAllocator g_oGlobalAllocator;
// The identity quaternion and (0, 0, 1, 1) (src/toshi/TQuaternion.cpp).
extern const TQuaternion g_oIdentityQuat __asm__("g_oIdentityQuat");
extern const TVector4 g_vQuatForward __asm__("g_vQuatForward");
extern const TFLOAT g_fPi __asm__("g_fPi");
extern const TFLOAT g_fMaxFloat __asm__("g_fMaxFloat");
// The square root (in the maths code at the end of .vmtext).
TFLOAT sqrtf(TFLOAT a_fValue) __asm__("__ieee754_sqrtf");

// The base's constructor and destructor: inline here, as the original's (the
// destructor's out-of-line copy is in game/ASSeqController.cpp).
inline ASSeqActor::ASSeqActor() : m_iUnk00(0), m_iEntityId(-1), m_strActorName("") {}
inline ASSeqActor::~ASSeqActor() {}

TClass *ANTWorldEntity::GetClass() const { return &ms_oClass; }
TObject *ANTWorldEntity::CreateTObject() { return new ANTWorldEntity(); }
TObject *ANTWorldEntity::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ANTWorldEntity(); }
void ANTWorldEntity::InitialiseClass() {}
void ANTWorldEntity::DeinitialiseClass() {}

ANTWorldEntity::ANTWorldEntity()
    : m_pCollision(TNULL), m_iCollisionFlags(0x41), m_pActorSlot(TNULL), m_fCameraDistanceSq(g_fMaxFloat), m_pIceCube(TNULL),
      m_pMarker(TNULL), m_pMarker2(TNULL), m_qRotation(g_oIdentityQuat), m_vTranslation(TVector4::VEC_ZERO),
      m_vEntityHalfSize(TVector4::VEC_ZERO), m_fEntityRadius(0.0f), m_iEntityState(2), m_fTimeInState(0.0f), m_fStateDuration(-1.0f), m_uiQueryStamp(0),
      m_pHashRefs(TNULL), m_ucEntityBits(4), m_pSeeThroughNode(TNULL), m_fTurnTime(0.0f), m_iTouchKnockback(0), m_iTouchDamage(0), m_iLOD(2)
{
    AEntityHash::ms_pSingleton->InsertEntity(this, 0);
}

ANTWorldEntity::~ANTWorldEntity()
{
    if (m_pMarker)
        delete m_pMarker;
    if (m_pMarker2)
        delete m_pMarker2;
    AEntityHash::ms_pSingleton->RemoveEntity(this);
    m_oComponentList.DeleteAll();
    NameMap::Iterator it = ms_oNameMap.Begin();
    NameMap::Iterator end = ms_oNameMap.End();
    while (it != end) {
        if (it->m_Second == this) {
            ms_oNameMap.Remove(it);
            break;
        }
        ++it;
    }
}

void ANTWorldEntity::SetInHash(TBOOL a_bSet)
{
    if (!a_bSet) {
        AEntityHash::ms_pSingleton->RemoveEntity(this);
    } else {
        if (!TestEntityBits(4))
            AEntityHash::ms_pSingleton->InsertEntity(this, 0);
    }
    if (a_bSet)
        m_ucEntityBits |= 4;
    else
        m_ucEntityBits &= ~4;
}

void ANTWorldEntity::UpdateComponentTimers(TFLOAT a_fDeltaTime)
{
    T2SList<ANTEntityComponent>::Iterator end = m_oComponentList.End();
    for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.Begin(); it != end; it++) {
        ANTEntityComponent *pComponent = it;
        if (pComponent->m_iEnabled == 1) {
            pComponent->m_fTimeSinceTick += a_fDeltaTime;
            if (pComponent->m_fTimeSinceTick >= pComponent->m_fTickInterval) {
                pComponent->Tick(pComponent->m_fTimeSinceTick);
                pComponent->m_fTimeSinceTick = 0.0f;
            }
        }
    }
}

TINT ANTWorldEntity::TurnToDirection(const TVector4 &a_rcDirection, TFLOAT a_fDeltaTime, TFLOAT &a_rfOut,
                                 TFLOAT a_f1, TFLOAT a_f2, TFLOAT a_f3, TFLOAT a_f4, TFLOAT a_f5)
{
    TVector4 vForward = GetTransform().AsBasisVector4(BASISVECTOR_FORWARD);
    TFLOAT fAngle = TMath_AngleBetweenXZ(vForward, a_rcDirection);
    if (GetState() == 0x10 && fAngle < -a_f1)
        fAngle = g_fPi - fAngle;
    if (TMath::Abs(fAngle) > 0.08f && a_rfOut < a_f2)
        a_rfOut = a_f4 * a_fDeltaTime + a_rfOut;
    else if (TMath::Abs(fAngle) <= 0.3f && a_rfOut > a_f3)
        a_rfOut = a_rfOut - a_f5 * a_fDeltaTime;
    if (a_rfOut < a_f3)
        a_rfOut = a_f3;
    if (a_rfOut > a_f2)
        a_rfOut = a_f2;
    TFLOAT fSpeed = a_rfOut;
    if (fAngle > a_f1) {
        TFLOAT fTurn = g_fPi * fSpeed * a_fDeltaTime;
        if (fTurn > fAngle)
            fTurn = fAngle;
        m_qRotation.RotateAroundAxis(TVector4::VEC_POSY, fTurn);
    } else if (fAngle < -a_f1) {
        TFLOAT fTurn = -g_fPi * fSpeed * a_fDeltaTime;
        if (fTurn < fAngle)
            fTurn = fAngle;
        m_qRotation.RotateAroundAxis(TVector4::VEC_POSY, fTurn);
    } else {
        return 1;
    }
    return 0;
}

void ANTWorldEntity::ResetComponents()
{
    T2SList<ANTEntityComponent>::Iterator end = m_oComponentList.End();
    for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.Begin(); it != end; it++)
        it->ResetComponent();
}

void ANTWorldEntity::UpdateRadius()
{
    TVector4 vSize = *GetHalfSize();
    m_fEntityRadius = vSize.Magnitude();
}

void ANTWorldEntity::OnVisibilityChanged(TBOOL a_bOn)
{
    T2SList<ANTEntityComponent>::Iterator end = m_oComponentList.End();
    for (T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.Begin(); it != end; it++)
        it->OnVisibilityChanged(a_bOn);
    if (a_bOn)
        m_ucEntityBits |= 0x10;
    else
        m_ucEntityBits &= ~0x10;
}

void ANTWorldEntity::ProcessParams(AEntityParams *a_pProperties)
{
    if (a_pProperties->GetString(m_strEntityName, "Name")) {
        if (m_strEntityName.GetString8().Length() != 0)
            ms_oNameMap.Insert(m_strEntityName, this);
    }
    TPString8 strActorID;
    if (a_pProperties->GetString(strActorID, "ActorID") == TTRUE)
        m_strActorName = *(const TString8 *)strActorID;
    TBOOL bCameraFade;
    if (a_pProperties->GetIntAsBool(bCameraFade, "CameraFade")) {
        if (bCameraFade)
            m_ucEntityBits |= 2;
        else
            m_ucEntityBits &= ~2;
    }
    a_pProperties->GetInt(m_iTouchDamage, "Damage");
    TPString8 strKnockback;
    a_pProperties->GetString(strKnockback, "Knockback");
    m_iTouchKnockback = GetKnockbackType(strKnockback.GetString());
}

// The knockback names, in the order of their indices.
static const TCHAR *s_apKnockbackNames[10] = {
    "kb_none",       "kb_flinch",      "kb_knockback",    "kb_knockdown",    "kb_smashnormal",
    "kb_smashshort", "kb_smashlong",   "kb_runsmashnormal", "kb_runsmashshort", "kb_runsmashlong",
};

TINT ANTWorldEntity::GetKnockbackType(const TCHAR *a_szName)
{
    for (TINT i = 0; i < 10; i++) {
        if (TStringManager::String8CompareNoCase(s_apKnockbackNames[i], a_szName, -1) == 0)
            return i;
    }
    return 0;
}

void ANTWorldEntity::SetHalfSize(const TVector4 &a_rcColour)
{
    m_vEntityHalfSize = a_rcColour;
    if (m_fEntityRadius <= 0.0f)
        UpdateRadius();
}

void ANTWorldEntity::Tick(TFLOAT a_fDeltaTime)
{
    NormaliseRotation();
    UpdateComponentTimers(a_fDeltaTime);
    m_fTimeInState += a_fDeltaTime;
    if (m_fStateDuration >= 0.0f && m_fTimeInState >= m_fStateDuration) {
        m_fStateDuration = -1.0f;
        OnStateTimedOut();
        m_ucEntityBits |= 1;
    }
    if (m_pMarker)
        m_pMarker->Update(a_fDeltaTime);
    if (m_pMarker2)
        m_pMarker2->Update(a_fDeltaTime);
}

TVector4 ANTWorldEntity::GetEyePosition()
{
    TVector4 vPos = m_vTranslation;
    vPos.y -= GetEyeHeight();
    return vPos;
}

TFLOAT ANTWorldEntity::GetEyeHeight() { return m_vEntityHalfSize.y * 1.9f; }

TBOOL ANTWorldEntity::StartSeqCommand(TINT a_iType, void *a_pCommand)
{
    if (!IsIdle())
        return TFALSE;
    switch (a_iType) {
        case ASSeq::COMMAND_SPAWN: {
            ASSeq::SpawnCommand *pPlace = (ASSeq::SpawnCommand *)a_pCommand;
            TVector4 vPos(pPlace->m_fX, pPlace->m_fY, pPlace->m_fZ, 1.0f);
            vPos.Multiply(-1.0f);
            vPos.x = -vPos.x;
            SetMatrix(TMatrix44::IDENTITY);
            SetPosition(vPos);
            TMatrix44 mTransform = GetTransform();
            mTransform.RotateY2(pPlace->m_fDir * 0.017453294f);
            SetMatrix(mTransform);
            m_iSeqAction = a_iType;
            break;
        }
        case ASSeq::COMMAND_CUSTOM: {
            ASSeq::CustomCommand *pCommand = (ASSeq::CustomCommand *)a_pCommand;
            if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "Hide", -1) == 0)
                SetVisible(0);
            else if (TStringManager::String8CompareNoCase(pCommand->m_szCommand, "show", -1) == 0)
                SetVisible(1);
            m_iSeqAction = SEQACTION_NONE;
            break;
        }
        case ASSeq::COMMAND_ROTATE:
            m_iSeqAction = SEQACTION_TURN;
            m_fTurnTime = 0.0f;
            break;
        case ASSeq::COMMAND_GOTO: {
            ASSeq::GotoCommand *pGoto = (ASSeq::GotoCommand *)a_pCommand;
            TVector4 vPos(pGoto->m_fX, pGoto->m_fY, pGoto->m_fZ, 1.0f);
            vPos.Multiply(-1.0f);
            m_iSeqAction = SEQACTION_MOVE;
            vPos.x = -vPos.x;
            break;
        }
        default:
            m_iSeqAction = SEQACTION_NONE;
            break;
    }
    return TTRUE;
}

TBOOL ANTWorldEntity::SetInSequence(TINT a_iStart, ASSeq *a_pSeq, TINT a_iActor)
{
    if (a_iStart) {
        m_pActorSlot = ASSeqController::ms_pSingleton->TakeSlot();
        if (IsVisible())
            m_ucEntityBits |= 8;
        else
            m_ucEntityBits &= ~8;
        m_pActorSlot->m_oSavedTransform = GetTransform();
        SetState(5, -1.0f);
        m_iSeqAction = SEQACTION_NONE;
        SetVisible(1);
        m_pActorSlot->m_iSavedCollisionFlags = m_iCollisionFlags;
        m_iCollisionFlags = 0x240;
        return TTRUE;
    }
    m_iSeqAction = a_iStart;
    if (!ASSeqController::ms_pSingleton->IsActorFlagSet(a_iActor, ASSeq::ACTOR_FLAG_NORESTOREPOS)) {
        SetMatrix(m_pActorSlot->m_oSavedTransform);
        TVector4 vForward = m_pActorSlot->m_oSavedTransform.AsBasisVector4(BASISVECTOR_FORWARD);
        vForward.w = 1.0f;
        SetFacing(vForward, TVector4::VEC_NEGY);
    }
    SetVisible(TestEntityBits(8));
    SetState(2, -1.0f);
    m_iCollisionFlags = m_pActorSlot->m_iSavedCollisionFlags;
    ASSeqController::ms_pSingleton->FreeSlot(m_pActorSlot);
    return TTRUE;
}

TBOOL ANTWorldEntity::UpdateSeqCommand(TINT a_iType, void *a_pCommand, TFLOAT a_fDeltaTime)
{
    if (a_iType == ASSeq::COMMAND_ROTATE) {
        ASSeq::RotateCommand *pTurn = (ASSeq::RotateCommand *)a_pCommand;
        m_fTurnTime += a_fDeltaTime;
        TMatrix44 mTransform = GetTransform();
        mTransform.RotateY2(pTurn->m_fRotY * 0.017453294f / pTurn->m_fDuration * a_fDeltaTime);
        SetMatrix(mTransform);
        return m_fTurnTime >= pTurn->m_fDuration;
    }
    if (a_iType == ASSeq::COMMAND_GOTO) {
        ASSeq::GotoCommand *pGoto = (ASSeq::GotoCommand *)a_pCommand;
        TVector4 vMove(pGoto->m_fX, pGoto->m_fY, pGoto->m_fZ, 1.0f);
        vMove.Multiply(-1.0f);
        vMove.x = -vMove.x;
        vMove -= GetTranslation();
        if (vMove.MagnitudeSqXZ() < 0.010000001f) {
            m_iSeqAction = SEQACTION_NONE;
            return TTRUE;
        }
        vMove.ClampLength(a_fDeltaTime * 3.0f);
        vMove.Add(GetTranslation());
        SetPosition(vMove);
        return TFALSE;
    }
    return TTRUE;
}

TBOOL ANTWorldEntity::IsIdle() { return m_iSeqAction == SEQACTION_NONE; }

TBOOL ANTWorldEntity::IsInFrustum(const TVector4 *a_pPlanes, TINT a_iCount)
{
    TVector4 vCentre = GetCentre();
    for (TINT i = 0; i < a_iCount; i++) {
        if (TVector3::DotProduct(a_pPlanes[i].AsVector3(), vCentre.AsVector3()) - a_pPlanes[i].w < -m_fEntityRadius)
            return TFALSE;
    }
    return TTRUE;
}

void ANTWorldEntity::UpdateVisibility(void *a_pUnk, TINT a_iCount)
{
    TVector4 vCentre = GetCentre();
    TBOOL bVisible = IsInFrustum((const TVector4 *)a_pUnk, a_iCount);
    TFLOAT fDistSq = TVector4::DistanceSq(ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation(), vCentre);
    m_fCameraDistanceSq = fDistSq;
    if (bVisible)
        SetEntityLOD(0);
    else if (fDistSq < 2500.0f)
        SetEntityLOD(1);
    else
        SetEntityLOD(2);
    if (m_ucEntityBits & 0x10) {
        if (!bVisible) {
            OnVisibilityChanged(TFALSE);
            m_ucEntityBits &= ~0x10;
        }
    } else if (bVisible) {
        OnVisibilityChanged(TTRUE);
        m_ucEntityBits |= 0x10;
    }
    if (IsVisible()) {
        if (bVisible)
            PreRenderUpdate();
        else
            UpdateAttachments();
    }
}

ANTWorldEntity *ANTWorldEntity::FindEntity(const TPString8 &a_rName)
{
    NameMap::Iterator it = ms_oNameMap.Find(a_rName);
    if (it != ms_oNameMap.End())
        return it->m_Second;
    return TNULL;
}

void ANTWorldEntity::OnTouched(TObject &a_rObject, TVector4 *a_pUnk, void *a_pUnk2, void *a_pUnk3)
{
    TClass *pClass = &ANTCharEntity::ms_oClass;
    if (a_rObject.GetClass()->IsA(pClass)) {
        ANTWorldEntity &rOther = static_cast<ANTWorldEntity &>(a_rObject);
        if (m_iTouchKnockback != 0 || m_iTouchDamage > 0)
            rOther.HandleMessage(static_cast<TObject *>(this), 0x69, a_pUnk);
    }
}

void ANTWorldEntity::GetIceCubeSize(TVector4 &a_rOut)
{
    TVector4 v = *GetHalfSize() * 2.0f;
    TFLOAT fScale = AGameplayData::ms_pSingleton->m_pEffects->m_fIceCubeScale;
    a_rOut.Set(fScale * v.x, fScale * v.z, v.y, 1.0f);
}

TINT ANTWorldEntity::AddMarker(ATargetMarker *a_pMarker)
{
    if (m_pMarker == TNULL) {
        m_pMarker = a_pMarker;
        m_pMarker->SetUnk18(1);
        m_pMarker->SetUnk1C((TINT)this);
        return 1;
    }
    if (m_pMarker2 == TNULL && m_pMarker->m_iKind != a_pMarker->m_iKind) {
        m_pMarker2 = a_pMarker;
        m_pMarker->SetUnk14(1);
        m_pMarker2->SetUnk14(1);
        m_pMarker2->SetUnk18(1);
        m_pMarker2->SetUnk1C((TINT)this);
        return 1;
    }
    return 0;
}

TBOOL ANTWorldEntity::HasMarker(TINT a_iKind)
{
    TBOOL bHas = TFALSE;
    if ((m_pMarker && m_pMarker->m_iKind == a_iKind) || (m_pMarker2 && m_pMarker2->m_iKind == a_iKind))
        bHas = TTRUE;
    return bHas;
}

ATargetMarker *ANTWorldEntity::RemoveMarker(TINT a_iKind)
{
    ATargetMarker *pMarker = m_pMarker;
    if (pMarker && pMarker->m_iKind == a_iKind) {
        if (m_pMarker2) {
            m_pMarker = m_pMarker2;
            m_pMarker->SetUnk14(0);
            m_pMarker2 = TNULL;
        } else {
            m_pMarker = m_pMarker2;
        }
        return pMarker;
    }
    pMarker = m_pMarker2;
    if (pMarker && pMarker->m_iKind == a_iKind) {
        m_pMarker2 = TNULL;
        m_pMarker->SetUnk14(0);
        return pMarker;
    }
    return TNULL;
}

TVector4 ANTWorldEntity::GetMarkerPosition()
{
    TVector4 vCentre = GetCentre();
    TVector4 vOffset(0.0f, m_vEntityHalfSize.y + GetMarkerHeight(), 0.0f, 1.0f);
    return vCentre - vOffset;
}

TVector4 ANTWorldEntity::GetMarkerOffset()
{
    TVector4 vCamera = ACameraManager::ms_pSingleton->GetCurrentCamera()->GetMatrix().GetTranslation();
    TVector4 vToCamera = vCamera - GetTranslation();
    vToCamera.Normalise();
    TFLOAT fDot = TMath::Abs(vToCamera.DotProduct3(TVector4::VEC_POSX));
    TVector4 vOffset(0.0f, 0.0f, 0.0f, 1.0f);
    if (fDot > 0.707f)
        vOffset.z = m_vEntityHalfSize.z;
    else
        vOffset.x = m_vEntityHalfSize.x;
    return vOffset;
}

// Stand-in for a function removed by the linker: its -1.0f is in this
// unit's .rodata (0x80054DD0) but no retained code uses it.
static TSTRIPPED TFLOAT ANTWorldEntityStrippedNegOne() { return -1.0f; }

void ANTWorldEntity::PreRenderUpdate()
{
    if (m_pMarker) {
        if (m_pMarker2 == TNULL)
            m_pMarker->SetPosition(GetMarkerPosition());
        else
            m_pMarker->SetPosition(GetMarkerPosition() - GetMarkerOffset());
        m_pMarker->UpdateModel();
    }
    if (m_pMarker2) {
        m_pMarker2->SetPosition(GetMarkerPosition() + GetMarkerOffset());
        m_pMarker2->UpdateModel();
    }
}

TBOOL ANTWorldEntity::IsCollidable()
{
    return m_pCollision->m_iFlags ? TTRUE : TFALSE;
}

void ANTWorldEntity::UpdateAttachmentsCallback(void *a_pArg) { static_cast<ANTWorldEntity *>(a_pArg)->UpdateAttachments(); }

void ANTWorldEntity::NormaliseRotation()
{
    TQuaternion &rRotation = m_qRotation;
    rRotation /= sqrtf(rRotation.x * rRotation.x + rRotation.y * rRotation.y + rRotation.z * rRotation.z +
                             rRotation.w * rRotation.w);
}

TMatrix44 ANTWorldEntity::GetTransform()
{
    TMatrix44 mTransform;
    mTransform.SetFromQuaternion(m_qRotation);
    mTransform.GetTranslation() = m_vTranslation;
    return mTransform;
}

void ANTWorldEntity::SetMatrix(const TMatrix44 &a_rcTransform)
{
    TMatrix44::MatToQuat(m_qRotation, a_rcTransform);
    m_vTranslation = a_rcTransform.GetTranslation();
}

TVector4 ANTWorldEntity::GetFacing() const
{
    TVector4 vOut;
    TVector4 &rOut = vOut;
    TQuaternion::RotateVector(rOut, m_qRotation, g_vQuatForward);
    return rOut;
}

void ANTWorldEntity::SetFacing(const TVector4 &a_rcDirection, const TVector4 &a_rcUp)
{
    TMatrix44 mRotation;
    mRotation.LookAtDirection(a_rcDirection, a_rcUp);
    TMatrix44::MatToQuat(m_qRotation, mRotation);
}

void ANTWorldEntity::GetPosition(TVector4 &a_rOut) { a_rOut = m_vTranslation; }

void ANTWorldEntity::SetPosition(const TVector4 &a_rcPosition) { m_vTranslation = a_rcPosition; }

TClass ANTWorldEntity::ms_oClass("ANTWorldEntity", &TObject::ms_oClass, ANTWorldEntity::CreateTObject,
                                 ANTWorldEntity::CreateTObjectInPlace, ANTWorldEntity::InitialiseClass,
                                 ANTWorldEntity::DeinitialiseClass, 0x10000, sizeof(ANTWorldEntity), 16);
// An unused matrix of the original (a flip of y and z).
// 16-aligned, as every static matrix of the game is (the 4 bytes before this
// file's .bss are the padding).
static __attribute__((aligned(16))) TMatrix44 s_mCameraAxes(1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);

ANTWorldEntity::NameMap ANTWorldEntity::ms_oNameMap(&g_oGlobalAllocator);
