// Unit 0x7F06FAC0-0x7F07496C: the camera controller (TUnk80195960), an
// ANTWorldEntityAnimated that drives the game camera and its shakes.

#include <new>
#include "game/TUnk80195960.h"
#include "game/ACamera.h"
#include "game/AAnimatableObject.h"
#include "game/APlayerEntity.h"
#include "game/ANamedAnimationSet.h"
#include "game/ATimmyWeapon.h"
#include "toshi/TRef.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "toshi/TTransformObject.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F2A7624.h"
#include "toshi/TMemory.h"
#include "game/ARandom.h"
#include "game/TUnk801956B8.h"
#include "toshi/TMath.h"
#include "toshi/TString8.h"
#include "toshi/TSkeleton.h"
#include "toshi/TVector3.h"
#include "game/AApplication.h"
#include "toshi/T2GlobalAllocator.h"
#include "game/TUnk80195D14.h"
#include "game/TUnk801958E8.h"
#include "toshi/TGUIScreen.h"

extern "C" TFLOAT fn_7F3125F4(TFLOAT a_fValue);

// The GUI system (AGUISystem, the object in lbl_801956D8); its 0x4 is the screen.
class TUnk801956D8Local {
public:
    TUINT8 m_aUnk00[4];
    TGUIScreen *m_pScreen; // 0x4
};
extern TUnk801956D8Local *lbl_801956D8 __asm__("_t10TSingleton1Z10AGUISystem.ms_pSingleton");

void Unk7F1C70C4(TUnk80195D14 *a_pPlayers) __asm__("Unk7F1C70C4__12TUnk80195D14");

extern TUnk80195858Local *lbl_80195858;

// ANTWorldEntityAnimated's slot 5, which returns a value here.

extern T2GlobalAllocator lbl_80197624;

extern TFLOAT lbl_80195984;
extern const TFLOAT lbl_801984F0;

// The function-local statics of Unk7F070BCC, with their address names.
extern TVector4 s_vUnk80126A50 __asm__("lbl_80126A50");
extern TVector4 s_vUnk80126A60 __asm__("lbl_80126A60");
extern TINT s_iGuard80197358 __asm__("lbl_80197358");
extern TFLOAT s_fUnk8019735C __asm__("lbl_8019735C");
extern TFLOAT s_fUnk80197360 __asm__("lbl_80197360");
extern TFLOAT s_fUnk80197364 __asm__("lbl_80197364");
extern TINT s_iGuard80197368 __asm__("lbl_80197368");
extern TINT s_iUnk8019736C __asm__("lbl_8019736C");
extern TINT s_iUnk80197370 __asm__("lbl_80197370");
// The object in lbl_80195C50: only the word at 0x50 is written.
class TUnk80195C50Local {
public:
    TUINT8 m_aUnk00[0x50];
    TINT m_iUnk50;
};
extern TUnk80195C50Local *lbl_80195C50;
TINT Unk7F06BE74(TUnk7F06BDA4World *a_pWorld, TVector4 *a_pPosition) __asm__("Unk7F06BE74__12TUnk7F06A114RC8TVector4");

extern TVector4 s_vUnk80126A70 __asm__("lbl_80126A70");
extern TINT s_iGuard8019737C __asm__("lbl_8019737C");

// What fn_7F05BBAC returns: a table of names at 0x3C (a length byte, then the
// characters) and its entry count at 0x8.
class TUnk7F05BBACNames {
public:
    TUINT8 m_aUnk00[0x8];
    TINT16 m_iCount; // 0x8
    TUINT8 m_aUnk0A[0x3C - 0x0A];
    const TUINT8 *const *m_ppNames; // 0x3C
};

extern const TFLOAT lbl_801984EC;

extern "C" TFLOAT fn_7F312088(TFLOAT a_fValue);
// TUnk801956B8::Unk7F02F6F4, which returns the rumble handle.
TINT Unk7F02F6F4Handle(TUnk801956B8 *a_pThis, TINT a_i0, TINT a_i1, TINT a_i2, TINT a_i3, TINT a_i4) __asm__("Unk7F02F6F4__12TUnk801956B8iiiii");

// Float globals of other units.
extern TFLOAT lbl_80195988;
extern TFLOAT lbl_80195980;
extern TFLOAT lbl_80195990;
extern TFLOAT lbl_8019596C;
extern const TFLOAT lbl_801984CC;
extern TFLOAT lbl_80197380;
extern TFLOAT lbl_80197384;
extern TPString8Static s_strUnk80126A80 __asm__("lbl_80126A80");

void TUnk7F06FAC0::Unk7F06FAC0(const TVector4 &a_rcVec, TFLOAT a_fStart, TFLOAT a_fDuration, TINT a_iMode, TFLOAT a_fUnk14, TFLOAT a_fUnk18)
{
    m_vUnk00 = a_rcVec;
    m_fTime = 0.0f;
    m_fStart = a_fStart;
    m_fUnk14 = a_fUnk14;
    m_fUnk1C = a_fUnk18 * a_fUnk18;
    m_fDuration = a_fDuration;
    m_iMode = a_iMode;
    m_fUnk18 = a_fUnk18;
    m_fValue = 0.0f;
}

TBOOL TUnk7F06FAC0::Unk7F06FB10(TFLOAT a_fDeltaTime)
{
    m_fTime += a_fDeltaTime;
    if (!(m_fTime <= m_fDuration))
        return 0;
    if (m_iMode != 0) {
        TFLOAT fRatio = 1.0f - m_fTime / m_fDuration;
        if (m_iMode == 2)
            fRatio = fRatio * fRatio;
        m_fValue = m_fStart * fRatio;
    } else {
        m_fValue = m_fStart;
    }
    return 1;
}

void TUnk80195960::Unk7F070F60(ACamera *a_pCamera)
{
    if (m_pUnk164 != TNULL) {
        m_pUnk164 = (TUnk7F01F518 *)a_pCamera;
        return;
    }
    TVector4 vPosition(-5.0f, 0.0f, 0.0f, 1.0f);
    m_pUnk164 = (TUnk7F01F518 *)a_pCamera;
    TVector4 vTarget(5.0f, 0.0f, 0.0f, 1.0f);
    a_pCamera->LookAtPoint(vPosition, vTarget);
}

void TUnk80195960::Unk7F0710C4(TINT a_iUnk)
{
    m_iUnk16C = a_iUnk;
    if (a_iUnk != 0)
        Unk7F070FF4(2);
}

void TUnk80195960::Unk7F071614(const TVector2 &a_rAxes)
{
    if (m_iUnk160 == 0)
        m_vUnk1B0 = a_rAxes;
}

void TUnk80195960::Unk7F071634(TFLOAT a_fValue)
{
    if (m_pUnk164 != TNULL)
        ((ACamera *)m_pUnk164)->RotateAroundWorldUp(-a_fValue);
}

void TUnk80195960::Unk7F071664(TFLOAT a_fValue)
{
    if (m_pUnk164 != TNULL)
        ((ACamera *)m_pUnk164)->RotateAroundRight(-a_fValue, 0.01f);
}

void TUnk80195960::Unk7F071F60(TINT a_iMode, TFLOAT a_fStart, TFLOAT a_fDuration)
{
    if (m_iUnk3C0 < 10) {
        m_aUnk1E0[m_iUnk3C0].Unk7F06FAC0(TVector4::VEC_ZERO, a_fStart, a_fDuration, a_iMode, 1.8446743e19f, 1.8446743e19f);
        m_iUnk3C0++;
    }
}

const TVector4 *TUnk80195960::Unk7F0729A4() { return &m_vUnk1A0; }
const TVector4 *TUnk80195960::Unk7F073004() { return &m_vUnk1A0; }

TFLOAT TUnk80195960::Unk7F07293C()
{
    TFLOAT fAngle = ((ACamera *)m_pUnk164)->m_oMatrix.m_fFOV * 0.5f;
    TFLOAT fDistance = TVector4::Distance(m_vUnk190, m_vUnk1A0);
    return fn_7F3125F4(fAngle) * fDistance * lbl_80195988;
}

TFLOAT TUnk80195960::Unk7F07300C()
{
    TFLOAT fAngle = ((ACamera *)m_pUnk164)->m_oMatrix.m_fFOV * 0.5f;
    TFLOAT fDistance = TVector4::Distance(m_vUnk190, m_vUnk1A0);
    return fn_7F3125F4(fAngle) * fDistance * lbl_80195990;
}

TFLOAT TUnk80195960::Unk7F073074()
{
    TFLOAT fAngle = ((ACamera *)m_pUnk164)->m_oMatrix.m_fFOV * 0.5f;
    TFLOAT fDistance = TVector4::Distance(m_vUnk190, m_vUnk1A0);
    return fn_7F3125F4(fAngle) * fDistance;
}

void TUnk80195960::Unk7F0730D4(const TVector4 &a_rcVec)
{
    TINT iIndex = m_iUnk470;
    if (iIndex < 8) {
        TVector4 *pArray = m_aUnk3F0;
        m_iUnk470 = iIndex + 1;
        TVector4 *pDest = pArray + iIndex;
        *pDest = a_rcVec;
    }
}

void TUnk80195960::Unk7F070FF4(TINT a_iMode)
{
    if (m_iUnk160 == a_iMode)
        return;
    if (m_iUnk160 == 0 && m_iUnk1B8 != 0) {
        TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
        m_iUnk1B8 = m_iUnk160;
        m_pUnk1BC = (ANTWorldEntity *)m_iUnk160;
        Unk7F1C70C4(pPlayers);
    }
    m_iUnk160 = a_iMode;
    switch (a_iMode) {
    case 0:
    case 5:
        lbl_801956D8->m_pScreen->SetPointerVisible(0);
        break;
    case 2:
        m_iUnk178 = 1;
        lbl_801956D8->m_pScreen->SetPointerVisible(1);
        break;
    default:
        lbl_801956D8->m_pScreen->SetPointerVisible(1);
        break;
    }
    if (m_iUnk160 != 4)
        m_pUnk51C->Unk7F021188(0);
}

TBOOL TUnk80195960::Unk7F073500(const TPString8 &a_rName)
{
    if (m_iUnk160 != 4)
        return 0;
    return m_pUnk51C->Unk7F020E64(a_rName);
}

TFLOAT TUnk80195960::Unk7F0736D4(const TPString8 &a_rName)
{
    TUnk7F0247A4 *pSet = &m_pUnk51C->m_oUnk18;
    TUnk7F02496C *pAnim = pSet->Unk7F024B3C(pSet->m_llAnimRefs, a_rName);
    if (pAnim == TNULL)
        pAnim = pSet->Unk7F024B3C(pSet->m_llOverlayAnimRefs, a_rName);
    return pAnim->Unk7F024674();
}

void TUnk80195960::Unk7F070878(TFLOAT)
{
    if (m_iUnk1B8 != 0) {
        ANTWorldEntity *pEntity = m_pUnk1BC;
        ACamera *pCamera = (ACamera *)m_pUnk164;
        const TVector4 &rPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        pEntity->Unk7F084118(rPosition + pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD) * 4.0f);
    }
    TMatrix44 oMatrix = ((ACamera *)m_pUnk164)->GetMatrix();
    oMatrix.AsBasisVector4(BASISVECTOR_RIGHT).Normalise();
    oMatrix.AsBasisVector4(BASISVECTOR_UP).Normalise();
    oMatrix.AsBasisVector4(BASISVECTOR_FORWARD).Normalise();
    ((ACamera *)m_pUnk164)->SetMatrix(oMatrix);
}

void TUnk80195960::Unk7F0710F4(TFLOAT a_fValue)
{
    ACamera *pCamera = (ACamera *)m_pUnk164;
    if (pCamera != TNULL) {
        const TVector4 &rPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        TVector4 vDirection = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
        vDirection.w = 1.0f;
        TVector4 vNew = rPosition - (vDirection * lbl_8019596C) * a_fValue;
        ((ACamera *)m_pUnk164)->m_oMatrix.m_mMatrix.SetTranslation(vNew);
    }
}

// TPString8Static's constructor, called on the global without the null
// check a placement new would add.
void Unk7F0748A0Construct(TPString8Static *a_pString, const TCHAR *a_szText) __asm__("__15TPString8StaticPCc");

// Called with the id 0xFFFF when the fly-through starts (a_bStart) and stops.
void Unk7F0748A0(TINT a_bStart, TINT a_iId) __asm__("fn_7F0748A0");
void Unk7F0748A0(TINT a_bStart, TINT a_iId)
{
    if (a_iId == 0xFFFF) {
        if (a_bStart != 0) {
            lbl_80197380 = lbl_801984CC;
            lbl_80197384 = lbl_801984CC * 0.75f;
            Unk7F0748A0Construct(&s_strUnk80126A80, "flythru");
        } else {
            s_strUnk80126A80.~TPString8Static();
        }
    }
}

void Unk7F074914() __asm__("fn_7F074914");
void Unk7F074914() { Unk7F0748A0(1, 0xFFFF); }
void Unk7F074940() __asm__("fn_7F074940");
void Unk7F074940() { Unk7F0748A0(0, 0xFFFF); }

static inline TFLOAT Dot3(const TVector4 &a_rcA, const TVector4 &a_rcB)
{
    return a_rcA.x * a_rcB.x + a_rcA.y * a_rcB.y + a_rcA.z * a_rcB.z;
}

void TUnk80195960::Unk7F073968(TINT a_iDirection, TFLOAT a_fDeltaTime, TFLOAT a_fDistance)
{
    ACamera *pCamera = (ACamera *)m_pUnk164;
    const TVector4 &rPlane = pCamera->m_aViewPlanes[1].AsVector4();
    TFLOAT fDot = Dot3(m_vUnk1A0, rPlane);
    TFLOAT fDistance = rPlane.w - fDot;
    if (!(a_fDistance <= fDistance - 1.0f) && a_iDirection == 1)
        m_fUnk54C = a_fDeltaTime * 0.25f + m_fUnk54C;
    else if (!(a_fDistance >= fDistance - 1.5f))
        m_fUnk54C = m_fUnk54C - a_fDeltaTime * 0.25f;
    if (!(m_fUnk54C >= 0.0f))
        m_fUnk54C = 0.0f;
    else if (!(m_fUnk54C <= 1.0f))
        m_fUnk54C = 1.0f;
}

TVector4 TUnk80195960::Unk7F072AA4()
{
    TVector4 vPosition = ((ACamera *)m_pUnk164)->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    TVector4 *pPosition = &vPosition;
    pPosition->w = 1.0f;
    return vPosition;
}

void TUnk80195960::Unk7F071974(void *, void *) {}
void TUnk80195960::Unk7F07196C(void *, void *) {}
void TUnk80195960::Unk7F071970(void *, void *) {}

TBOOL TUnk80195960::Unk7F07186C(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return static_cast<TUnk80195960 *>(a_pCaller)->Unk7F07188C(a_pOwner, static_cast<TUnk7F19D954Data *>(a_pData));
}

TBOOL TUnk80195960::Unk7F07188C(void *a_pOwner, TUnk7F19D954Data *a_pData)
{
    TINT iCount = a_pData->GetCount();
    for (TINT i = 0; i < iCount; i++) {
        TUnk7F19D954Entry *pEntry = &a_pData->m_aEntries[i];
        switch (pEntry->m_iType) {
        case 0:
            Unk7F07196C(a_pOwner, pEntry);
            break;
        case 1:
            Unk7F071970(a_pOwner, pEntry);
            break;
        case 2:
            Unk7F071974(a_pOwner, pEntry->m_pBreakpoint);
            break;
        }
    }
    return 1;
}

TBOOL TUnk80195960::Unk5(TINT a_iType, void *a_pCommand)
{
    if (a_iType == 10) {
        TUnk7F0729ACCommand *pCommand = (TUnk7F0729ACCommand *)a_pCommand;
        if (TStringManager::String8CompareNoCase(pCommand->m_szName, "changeFOV", -1) == 0) {
            TFLOAT fAngle = TStringManager::String8ToFloat(pCommand->m_szValue1);
            if (!(fAngle >= 180.0f) && !(fAngle <= 0.0f))
                ((ACamera *)m_pUnk164)->m_oMatrix.m_fFOV = fAngle * 0.017453294f;
            return 1;
        }
        if (TStringManager::String8CompareNoCase(pCommand->m_szName, "clip", -1) == 0) {
            TFLOAT fNear = TStringManager::String8ToFloat(pCommand->m_szValue1);
            lbl_80195858->m_fUnk14 = TStringManager::String8ToFloat(pCommand->m_szValue2);
            ((ACamera *)m_pUnk164)->m_oMatrix.m_fNear = fNear;
        }
    }
    return ANTWorldEntityAnimated::Unk5(a_iType, a_pCommand);
}

TUnk80195960::~TUnk80195960()
{
    m_oUnk3DC.DeleteAll();
    m_oUnk3C4.DeleteAll();
    m_oUnk3CC.DeleteAll();
    m_oUnk3D4.DeleteAll();
    m_oListener1C0.Disconnect();
    if (m_pUnk51C) {
        {
            TRef<ANamedAnimationSet> oSet;
            oSet = m_pUnk51C->m_oUnk18.m_pNamedAnimationSet;
            oSet->Unk7F023B6C(m_pUnk520);
        }
        TUnk80195678::ms_pSingleton->Unk7F0218E8(m_pUnk51C);
    }
    if (m_pUnk520)
        delete m_pUnk520;
}

TUnk80195960::TUnk80195960(TUnk7F06BDA4World *a_pWorld)
    : m_iUnk160(0),
      m_pUnk164(TNULL),
      m_pUnk168(a_pWorld),
      m_iUnk16C(0),
      m_iUnk178(1),
      m_fUnk17C(1.0f),
      m_fUnk180(0.0f),
      m_fUnk184(4.5f),
      m_vUnk190(TVector4::VEC_ZERO),
      m_vUnk1A0(TVector4::VEC_ZERO),
      m_vUnk1B0(TVector2::VEC_ZERO),
      m_iUnk1B8(0),
      m_pUnk1BC(TNULL),
      m_iUnk3C0(0),
      m_iUnk470(0),
      m_iUnk480(-1),
      m_iUnk4B0(-1),
      m_fUnk4E0(3.0f),
      m_iUnk514(-1),
      m_oConsoleVar540("time_90", 0.6f),
      m_fUnk54C(0.0f)
{
    TPString8 oName;
    if (g_oTheApp.m_unkBC == 1)
        oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "ss_cam_pr", TNULL);
    else
        oName = TPString8::Create(TUnk80196050::GetTPString8Pool(), "ss_cam", TNULL);

    TUnk80195678 *pTable = TUnk80195678::ms_pSingleton;
    void *pFound = pTable->Unk7F021938(&oName);
    if (pFound == TNULL) {
        const TString8 *pString = oName.m_pPtr ? &oName.m_pPtr->m_oString : &TPString8::ms_sEmpty;
        m_pAnimD0 = pTable->Unk7F021524(pString->m_pBuffer, (TINT)this, 0);
        if (m_pAnimD0 != TNULL) {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
            m_oListenerD4.Connect(&oModel->m_oEmitter8, this, Unk7F084F6C, 0);
        }
    } else {
        m_pAnimD0 = pTable->Unk7F02149C(pFound, (TINT)this, 0);
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        m_oListenerD4.Connect(&oModel->m_oEmitter8, this, Unk7F084F6C, 0);
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelInstance());
        TVector3 vEuler(lbl_801984CC, 0.0f, 0.0f);
        oModel->m_pUnk04->SetEuler(vEuler);
    }
    m_oListener1C0.Connect(&m_pAnimD0->m_oEmitter44, this, Unk7F07186C, 0);
    for (TINT i = 20; i != 0; i--) {
        TUnk7F06FAC0Node *pNode = new TUnk7F06FAC0Node();
        m_oUnk3DC.PushBack(pNode);
    }
    {
        TRef<AModelInstance> oModel;
        oModel = m_pAnimD0->GetModelInstance();
        TString8 oBone("ss_cam", TNULL);
        m_iUnk174 = oModel->Unk7F05C1C0(oBone);
    }

    if (pTable->Unk7F021938(&s_strUnk80126A80.m_oString) == TNULL) {
        const TString8 *pString = s_strUnk80126A80.m_oString.m_pPtr ? &s_strUnk80126A80.m_oString.m_pPtr->m_oString : &TPString8::ms_sEmpty;
        m_pUnk51C = pTable->Unk7F021524((const TCHAR *)*pString, (TINT)this, 0);
    } else {
        m_pUnk51C = pTable->Unk7F02149C(this, TNULL, 0);
    }
    {
        TRef<AModelInstance> oModel;
        oModel = m_pUnk51C->GetModelInstance();
        TString8 oBone("ss_cam", TNULL);
        m_iUnk518 = oModel->Unk7F05C1C0(oBone);
    }
    m_pUnk51C->Unk7F021188(0);
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel;
        oModel = m_pUnk51C->GetModelInstance();
        oModel->Unk7F05BDBC(oMatrix);
    }
    oMatrix.Unk7F293218(-lbl_801984CC);
    {
        TRef<AModelInstance> oModel;
        oModel = m_pUnk51C->GetModelInstance();
        oModel->Unk7F05BBDC(oMatrix);
    }
    m_pUnk520 = new TUnk7F022F6C(&lbl_80197624);
    m_fUnk524 = 0.0f;
    m_iUnk528 = 0;
    m_vUnk530.Set(TVector3::VEC_ZERO);
    for (TINT i = 3; i >= 0; i--)
        m_aiUnk550[i] = -1;
}

void TUnk80195960::Unk7F073538(TFLOAT a_fDeltaTime)
{
    m_fUnk524 = m_fUnk524 + a_fDeltaTime;
    m_pUnk51C->Update(a_fDeltaTime);
    m_pUnk51C->GetModelRef()->Unk7F05BBC0()->UpdateState();
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel = m_pUnk51C->GetModelRef();
        oModel->Unk7F05C25C(m_iUnk518, oMatrix);
    }
    ((ACamera *)m_pUnk164)->SetMatrix(oMatrix);
}

void TUnk80195960::Unk7F070DB4(TFLOAT a_fDeltaTime)
{
    ANTWorldEntityAnimated::Unk7F082B5C(a_fDeltaTime);
    m_pAnimD0->GetModelRef()->Unk7F05BBC0()->UpdateState();
    TBOOL bAnimating = m_pAnimD0->m_oUnk18.Unk7F024BC8() != TNULL ? 1 : 0;
    if (bAnimating) {
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
            oModel->Unk7F05C25C(m_iUnk174, oMatrix);
        }
        ((ACamera *)m_pUnk164)->SetMatrix(oMatrix);
    }
}

static inline TFLOAT DegToRad(TFLOAT a_fDegrees)
{
    return a_fDegrees * 0.017453294f;
}

TBOOL TUnk80195960::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    static TFLOAT s_fSavedFOV = DegToRad(60.0f);
    TBOOL bResult = ANTWorldEntityAnimated::Unk6(a_iUnk1, a_pUnk2, a_iUnk3);
    if (a_iUnk1 != 0) {
        Unk7F070FF4(3);
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.RotateY(DegToRad(180.0f));
        Unk7F083FF4(oMatrix);
        Unk7F08461C(0);
        ACamera *pCamera = (ACamera *)m_pUnk164;
        lbl_80195984 = lbl_80195858->m_fUnk14;
        s_fSavedFOV = pCamera->m_oMatrix.m_fFOV;
        pCamera->m_oMatrix.m_fFOV = DegToRad(60.0f);
    } else {
        lbl_80195858->m_fUnk14 = lbl_80195984;
        ((ACamera *)m_pUnk164)->m_oMatrix.m_fNear = 1.0f;
        Unk7F070FF4(2);
        m_iUnk178 = 1;
        Unk7F08461C(0);
        ((ACamera *)m_pUnk164)->m_oMatrix.m_fFOV = s_fSavedFOV;
    }
    return bResult;
}

void TUnk80195960::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    switch (m_iUnk160) {
    case 1:
        Unk7F070A08(a_fDeltaTime);
        break;
    case 0:
        Unk7F070878(a_fDeltaTime);
        // fall through
    case 2: {
        TVector4 vOldPosition = m_vUnk1A0;
        Unk7F070BCC(a_fDeltaTime);
        if (m_iUnk160 == 2) {
            TVector4 vMove = m_vUnk1A0 - vOldPosition;
            if (!(vMove.MagnitudeSq() < lbl_801984F0)) {
                for (TINT i = 0; i < m_iUnk470; i++) {
                    TFLOAT fDot = TVector4::DotProduct3(vMove, m_aUnk3F0[i]);
                    if (!(fDot > 0.0f)) {
                        TVector4 vPush = m_aUnk3F0[i] * -fDot;
                        m_vUnk1A0.Add(vPush);
                    }
                }
            }
        }
        break;
    }
    case 3:
        Unk7F070DB4(a_fDeltaTime);
        break;
    case 4:
        Unk7F073538(a_fDeltaTime);
        break;
    case 5:
        break;
    }

    for (TINT i = 0; i < m_iUnk3C0; i++) {
        if (m_aUnk1E0[i].Unk7F06FB10(a_fDeltaTime) == 0) {
            if (i < m_iUnk3C0 - 1) {
                m_aUnk1E0[i] = m_aUnk1E0[m_iUnk3C0 - 1];
                i--;
            }
            m_iUnk3C0--;
        }
    }
    Unk7F071FC8();
    Unk7F072400(a_fDeltaTime);
    m_iUnk470 = 0;
}

static inline TBOOL IsNotId4(APlayerEntity *a_pPlayer)
{
    TBOOL bResult = 1;
    if (a_pPlayer->m_iUnk314 == 4)
        bResult = 0;
    return bResult;
}

void TUnk80195960::Unk7F070A08(TFLOAT)
{
    if (m_pUnk164 == TNULL)
        return;
    TVector4 vSum = TVector4::VEC_ZERO;
    TVector4 vTarget = TVector4::VEC_ZERO;
    TUINT iCount = 0;
    for (TUINT i = 0; i <= 3; i++) {
        APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
        if (pPlayer != TNULL) {
            if (pPlayer->Unk7F080388() != 0 || (pPlayer->Unk7F084688() != 0 && IsNotId4(pPlayer) == 1)) {
                iCount++;
                vSum.Add(pPlayer->m_vTranslation);
            }
        }
    }
    vSum.Divide((TFLOAT)iCount);
    vTarget = vSum;
    vTarget.z -= lbl_80195980;
    vTarget.y -= lbl_80195980;
    ((ACamera *)m_pUnk164)->LookAtPoint(vTarget, vSum);
}

void TUnk80195960::Unk7F070BCC(TFLOAT a_fDeltaTime)
{
    if (m_pUnk164 == TNULL)
        return;
    if (s_iGuard80197358 == 0) {
        s_vUnk80126A50 = ((ACamera *)m_pUnk164)->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        s_iGuard80197358 = 1;
    }
    if (s_iGuard80197368 == 0)
        s_iGuard80197368 = 1;
    TINT iResult = Unk7F073A44(a_fDeltaTime, &s_vUnk80126A60, &s_fUnk80197364);
    TINT iIndex = Unk7F06BE74(m_pUnk168, &s_vUnk80126A60);
    if (iIndex != -1) {
        Unk7F073F6C(a_fDeltaTime, iIndex, &s_fUnk8019735C);
    } else {
        TINT *piFirst = &s_iUnk8019736C;
        TINT *piSecond = &s_iUnk80197370;
        *piFirst = iIndex;
        *piSecond = iIndex;
        m_iUnk514 = iIndex;
        TINT iKind = Unk7F071978(&m_vUnk1A0, piFirst, &s_fUnk80197360);
        if (iKind == 2)
            Unk7F074348(a_fDeltaTime, s_fUnk80197364, *piFirst, *piSecond, iResult, &s_fUnk8019735C, s_fUnk80197360);
        else if (iKind == 1)
            Unk7F0740C4(a_fDeltaTime, s_fUnk80197364, *piFirst, iResult, &s_fUnk8019735C);
    }
    if (m_iUnk178 == 0) {
        Unk7F073CFC(a_fDeltaTime, &s_vUnk80126A50, &s_fUnk8019735C);
    } else {
        s_vUnk80126A50 = m_vUnk190;
        m_iUnk178 = 0;
        lbl_80195C50->m_iUnk50 = 0;
    }
    if (m_iUnk160 == 2) {
        ((ACamera *)m_pUnk164)->LookAtPoint(m_vUnk190, m_vUnk1A0);
        ((ACamera *)m_pUnk164)->m_oMatrix.m_fFOV = s_fUnk8019735C;
    }
}

void TUnk80195960::Unk7F073730(TVector4 *a_pPosition, const TVector4 *a_pTarget, TVector4 *a_pVelocity, TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    TFLOAT fRatio = (a_fUnk2 * 3.75f) / a_fUnk1;
    if (!(fRatio < 1.0f)) {
        *a_pPosition = *a_pTarget;
        a_pVelocity->Set(0.0f, 0.0f, 0.0f, 1.0f);
        return;
    }
    TVector4 vDelta = *a_pTarget - *a_pPosition;
    TVector4 vAccel = vDelta - *a_pVelocity * 2.0f;
    a_pPosition->Add(*a_pVelocity * fRatio);
    a_pVelocity->Add(vAccel * fRatio);
}

void TUnk80195960::Unk7F073F6C(TFLOAT a_fDeltaTime, TINT a_iIndex, TFLOAT *a_pfOut)
{
    TUnk7F06BDA4Area *pArea = &m_pUnk168->m_pAreas[a_iIndex];
    if (m_iUnk514 != pArea->m_iId) {
        m_iUnk514 = pArea->m_iId;
        m_fUnk4E8 = 1.0f;
        m_vUnk4F0 = m_vUnk190;
        m_vUnk500 = m_vUnk1A0;
        m_fUnk510 = ((ACamera *)m_pUnk164)->m_oMatrix.m_fFOV;
    }
    m_fUnk4E8 = m_fUnk4E8 - a_fDeltaTime;
    if (m_fUnk4E8 < 0.0f || m_iUnk178 != 0)
        m_fUnk4E8 = 0.0f;
    m_vUnk190.Lerp3(m_pUnk168->Unk7F06CDB0(m_iUnk514, 0)->m_vLookAt, m_vUnk4F0, m_fUnk4E8);
    m_vUnk1A0.Lerp3(m_pUnk168->Unk7F06CDB0(m_iUnk514, 0)->m_vPosition, m_vUnk500, m_fUnk4E8);
    *a_pfOut = TMath::Lerp(m_pUnk168->Unk7F06CDB0(m_iUnk514, 0)->m_fFOV, m_fUnk510, m_fUnk4E8);
}

void TUnk80195960::Unk7F073CFC(TFLOAT a_fDeltaTime, TVector4 *a_pPosition, TFLOAT *a_pfFOV)
{
    if (s_iGuard8019737C == 0)
        s_iGuard8019737C = 1;
    {
        TVector4 vTemp = m_vUnk190 - *a_pPosition;
        s_vUnk80126A70.Set(vTemp.AsVector3());
    }
    TFLOAT fLength = s_vUnk80126A70.Magnitude();
    if (!(fLength <= m_fUnk4E0 * a_fDeltaTime))
        m_fUnk4E0 = a_fDeltaTime * 0.75f + m_fUnk4E0;
    else if (!(fLength >= m_fUnk4E0 * a_fDeltaTime))
        m_fUnk4E0 = m_fUnk4E0 - 2.0f * a_fDeltaTime;
    if (m_fUnk4E0 > 7.0f)
        m_fUnk4E0 = 7.0f;
    else if (!(m_fUnk4E0 >= 3.0f))
        m_fUnk4E0 = 3.0f;
    s_vUnk80126A70.ClampLength(m_fUnk4E0 * a_fDeltaTime);
    {
        TVector4 vTemp = *a_pPosition + s_vUnk80126A70;
        m_vUnk190 = vTemp;
    }
    *a_pPosition = m_vUnk190;
    TFLOAT fFOV = ((ACamera *)m_pUnk164)->m_oMatrix.m_fFOV;
    TFLOAT fDiff = *a_pfFOV - fFOV;
    if (!(fDiff >= 0.0f)) {
        TFLOAT fLimit = -(a_fDeltaTime * DegToRad(15.0f));
        if (!(fDiff >= fLimit))
            fDiff = fLimit;
    } else {
        TFLOAT fLimit = a_fDeltaTime * DegToRad(15.0f);
        if (!(fDiff <= fLimit))
            fDiff = fLimit;
    }
    *a_pfFOV = fFOV + fDiff;
}

void TUnk80195960::Unk7F0740C4(TFLOAT a_fDeltaTime, TFLOAT a_fDistance, TINT a_iNode, TINT a_iOther, TFLOAT *a_pfOut)
{
    TINT iDirection = 0;
    TBOOL bLinked = 1;
    if (m_pUnk168->m_pLinks[a_iNode].m_iUnk30 == 0)
        bLinked = 0;
    if (bLinked != 0 && a_iOther != 0)
        iDirection = 1;
    Unk7F073968(iDirection, a_fDeltaTime, a_fDistance);
    if (m_pUnk168->Unk7F06CDB0(a_iNode, 0)->m_iUnk24 == 2 || m_pUnk168->Unk7F06CDB0(a_iNode, 0)->m_iUnk24 == 4) {
        TVector4 *pDirection = &m_vUnk190;
        Unk7F072B04(a_iNode, -1);
        pDirection->Set(m_vUnk4C0.AsVector3());
        pDirection->Normalise();
        m_vUnk190.x = -m_vUnk190.x;
        pDirection->y = -pDirection->y;
        pDirection->z = -pDirection->z;
        pDirection->Multiply(m_fUnk4D4);
        const TVector4 *pEye = &m_vUnk1A0;
        m_vUnk190.x = m_vUnk190.x + m_vUnk1A0.x;
        pDirection->y = pDirection->y + pEye->y;
        pDirection->z = pDirection->z + pEye->z;
        *a_pfOut = m_pUnk168->Unk7F06CDB0(a_iNode, a_iOther)->m_fFOV;
        return;
    }
    TBOOL bLinked2 = 1;
    if (m_pUnk168->m_pLinks[a_iNode].m_iUnk30 == 0)
        bLinked2 = 0;
    if (bLinked2 != 0 && a_iOther != 0) {
        TVector4 *pFrom = &m_pUnk168->Unk7F06CDB0(a_iNode, 0)->m_vLookAt;
        m_vUnk190.Lerp3(*pFrom, m_pUnk168->Unk7F06CDB0(a_iNode, a_iOther)->m_vLookAt, m_fUnk54C);
        TFLOAT fFrom = m_pUnk168->Unk7F06CDB0(a_iNode, 0)->m_fFOV;
        *a_pfOut = TMath::Lerp(fFrom, m_pUnk168->Unk7F06CDB0(a_iNode, a_iOther)->m_fFOV, m_fUnk54C);
    } else {
        TUnk7F06BDA4Node *pNode = m_pUnk168->Unk7F06CDB0(a_iNode, 0);
        m_vUnk190 = pNode->m_vLookAt;
        *a_pfOut = m_pUnk168->Unk7F06CDB0(a_iNode, 0)->m_fFOV;
    }
    Unk7F072B04(-1, -1);
}

// The four camera pans: move the camera along its direction (0x30 or 0x10) by a_fValue.
void TUnk80195960::Unk7F07123C(TFLOAT a_fValue)
{
    ACamera *pCamera = (ACamera *)m_pUnk164;
    if (pCamera != TNULL) {
        const TVector4 &rPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        TVector4 vDirection = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
        vDirection.w = 1.0f;
        TVector4 vNew = rPosition + (vDirection * lbl_8019596C) * a_fValue;
        ((ACamera *)m_pUnk164)->m_oMatrix.m_mMatrix.SetTranslation(vNew);
    }
}

void TUnk80195960::Unk7F071384(TFLOAT a_fValue)
{
    ACamera *pCamera = (ACamera *)m_pUnk164;
    if (pCamera != TNULL) {
        const TVector4 &rPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        TVector4 vDirection = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
        vDirection.w = 1.0f;
        TVector4 vNew = rPosition - (vDirection * lbl_8019596C) * a_fValue;
        ((ACamera *)m_pUnk164)->m_oMatrix.m_mMatrix.SetTranslation(vNew);
    }
}

void TUnk80195960::Unk7F0714CC(TFLOAT a_fValue)
{
    ACamera *pCamera = (ACamera *)m_pUnk164;
    if (pCamera != TNULL) {
        const TVector4 &rPosition = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        TVector4 vDirection = pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
        vDirection.w = 1.0f;
        TVector4 vNew = rPosition + (vDirection * lbl_8019596C) * a_fValue;
        ((ACamera *)m_pUnk164)->m_oMatrix.m_mMatrix.SetTranslation(vNew);
    }
}

extern TUINT8 lbl_800E8B40[] __asm__("lbl_800E8B40");

TINT TUnk80195960::Unk7F073118(const TPString8 &a_rName)
{
    ANamedAnimationSet *pSet;
    {
        TRef<ANamedAnimationSet> oSet;
        oSet = m_pUnk51C->m_oUnk18.m_pNamedAnimationSet;
        pSet = oSet.Get();
    }
    TBOOL bHasAnimation = 0;
    TINT iCount = pSet->Unk7F024040();
    for (TINT i = 0; i < iCount; i++) {
        if (pSet->Unk7F0240C8(i)->m_oName.m_pPtr == a_rName.m_pPtr)
            bHasAnimation = 1;
    }
    if (bHasAnimation == 0) {
        TBOOL bFoundName = 0;
        TINT16 iNames;
        {
            TRef<AModelInstance> oModel;
            oModel = m_pUnk51C->GetModelInstance();
            iNames = ((TUnk7F05BBACNames *)oModel->Unk7F05BBAC())->m_iCount;
        }
        for (TINT i = 0; i < iNames; i++) {
            TBOOL bMatch;
            TRef<AModelInstance> oModel;
            oModel = m_pUnk51C->GetModelInstance();
            const TUINT8 *pEntry = ((TUnk7F05BBACNames *)oModel->Unk7F05BBAC())->m_ppNames[i];
            const TString8 *pString = a_rName.m_pPtr ? &a_rName.m_pPtr->m_oString : &TPString8::ms_sEmpty;
            const TCHAR *szName = pString->m_pBuffer;
            if (pEntry[0] == (TUINT8)TStringManager::String8Length(szName))
                bMatch = TStringManager::String8CompareNoCase((const TCHAR *)pEntry + 1, szName, pEntry[0]) == 0;
            else
                bMatch = 0;
            if (bMatch)
                bFoundName = 1;
        }
        if (bFoundName == 0)
            return 0;
        pSet->Unk7F023B6C(m_pUnk520);
        TUnk7F022F6C *pAnimation = m_pUnk520;
        {
            TRef<AModelInstance> oModel;
            oModel = m_pUnk51C->GetModelInstance();
            pAnimation->Unk7F02322C((TPString8 *)&a_rName, oModel->Unk7F05BBAC(), *(const TUnk7F023748 *)&lbl_800E8B40);
        }
        pSet->Unk7F023B34(m_pUnk520);
    }
    m_pUnk51C->KillAllAnimations();
    if (m_pUnk51C->PlayAnimation(a_rName) == TNULL)
        return 0;
    m_pUnk51C->Unk7F020F98(a_rName);
    m_fUnk524 = 0.0f;
    m_pUnk51C->Unk7F021188(1);
    Unk7F070FF4(4);
    return 1;
}

void TUnk80195960::Unk7F072B04(TINT a_iA, TINT a_iB)
{
    m_iUnk4B0 = a_iA;
    if (a_iA != -1) {
        TBOOL bLinked = 1;
        if (m_pUnk168->m_pLinks[a_iA].m_iUnk30 == 0)
            bLinked = 0;
        if (bLinked != 0) {
            TVector4 vFrom = m_pUnk168->Unk7F06CDB0(a_iA, 0)->m_vPosition - m_pUnk168->Unk7F06CDB0(a_iA, 0)->m_vLookAt;
            TVector4 vTo = m_pUnk168->Unk7F06CDB0(a_iA, 1)->m_vPosition - m_pUnk168->Unk7F06CDB0(a_iA, 1)->m_vLookAt;
            m_vUnk4C0.Lerp3(vFrom, vTo, m_fUnk54C);
            m_fUnk4D4 = m_vUnk4C0.Magnitude();
            TFLOAT fTo = m_pUnk168->Unk7F06CDB0(a_iA, 1)->m_fFOV;
            m_fUnk4D0 = TMath::Lerp(fTo, m_pUnk168->Unk7F06CDB0(a_iA, 0)->m_fFOV, m_fUnk54C);
        } else {
            TVector4 vFrom = m_pUnk168->Unk7F06CDB0(a_iA, 0)->m_vPosition - m_pUnk168->Unk7F06CDB0(a_iA, 0)->m_vLookAt;
            m_vUnk4C0 = vFrom;
            m_fUnk4D4 = m_vUnk4C0.Magnitude();
            m_fUnk4D0 = m_pUnk168->Unk7F06CDB0(a_iA, 0)->m_fFOV;
        }
    }
    m_iUnk480 = a_iB;
    if (a_iB != -1) {
        TBOOL bLinked = 1;
        if (m_pUnk168->m_pLinks[a_iB].m_iUnk30 == 0)
            bLinked = 0;
        if (bLinked != 0) {
            TVector4 vFrom = m_pUnk168->Unk7F06CDB0(a_iB, 0)->m_vPosition - m_pUnk168->Unk7F06CDB0(a_iB, 0)->m_vLookAt;
            TVector4 vTo = m_pUnk168->Unk7F06CDB0(a_iB, 1)->m_vPosition - m_pUnk168->Unk7F06CDB0(a_iB, 1)->m_vLookAt;
            m_vUnk490.Lerp3(vFrom, vTo, m_fUnk54C);
            m_fUnk4A4 = m_vUnk490.Magnitude();
            TFLOAT fTo = m_pUnk168->Unk7F06CDB0(a_iB, 1)->m_fFOV;
            m_fUnk4A0 = TMath::Lerp(fTo, m_pUnk168->Unk7F06CDB0(a_iB, 0)->m_fFOV, m_fUnk54C);
        } else {
            TVector4 vFrom = m_pUnk168->Unk7F06CDB0(a_iB, 0)->m_vPosition - m_pUnk168->Unk7F06CDB0(a_iB, 0)->m_vLookAt;
            m_vUnk490 = vFrom;
            m_fUnk4A4 = m_vUnk490.Magnitude();
            m_fUnk4A0 = m_pUnk168->Unk7F06CDB0(a_iB, 0)->m_fFOV;
        }
    }
}

static inline TBOOL IsLinked(TUnk7F06BDA4World *a_pWorld, TINT a_iIndex)
{
    TBOOL bLinked = 1;
    if (a_pWorld->m_pLinks[a_iIndex].m_iUnk30 == 0)
        bLinked = 0;
    return bLinked;
}

void TUnk80195960::Unk7F074348(TFLOAT a_fDeltaTime, TFLOAT a_fDistance, TINT a_iA, TINT a_iB, TINT a_iOther, TFLOAT *a_pfOut, TFLOAT a_fBlend)
{
    TINT iDirection = 0;
    if ((IsLinked(m_pUnk168, a_iA) != 0 || IsLinked(m_pUnk168, a_iB) != 0) && a_iOther != 0)
        iDirection = 1;
    Unk7F073968(iDirection, a_fDeltaTime, a_fDistance);
    if ((m_pUnk168->Unk7F06CDB0(a_iA, a_iOther)->m_iUnk24 == 2 || m_pUnk168->Unk7F06CDB0(a_iA, a_iOther)->m_iUnk24 == 4)
        && (m_pUnk168->Unk7F06CDB0(a_iB, a_iOther)->m_iUnk24 == 2 || m_pUnk168->Unk7F06CDB0(a_iB, a_iOther)->m_iUnk24 == 4)) {
        TVector4 *pDirection = &m_vUnk190;
        Unk7F072B04(a_iA, a_iB);
        *a_pfOut = TMath::Lerp(m_fUnk4A0, m_fUnk4D0, a_fBlend);
        TFLOAT fDistanceBlend = TMath::Lerp(m_fUnk4A4, m_fUnk4D4, a_fBlend);
        TVector4 vBlend;
        vBlend.Lerp3(m_vUnk490, m_vUnk4C0, a_fBlend);
        vBlend.Normalise();
        pDirection->Set(vBlend.AsVector3());
        m_vUnk190.x = -m_vUnk190.x;
        pDirection->y = -pDirection->y;
        pDirection->z = -pDirection->z;
        pDirection->Multiply(fDistanceBlend);
        const TVector4 *pEye = &m_vUnk1A0;
        m_vUnk190.x = m_vUnk190.x + m_vUnk1A0.x;
        pDirection->y = pDirection->y + pEye->y;
        pDirection->z = pDirection->z + pEye->z;
        return;
    }
    TFLOAT fRest = 1.0f - a_fBlend;
    TVector4 vFirst;
    TFLOAT fFirstFOV;
    if (IsLinked(m_pUnk168, a_iA) != 0 && a_iOther != 0) {
        TVector4 *pFrom = &m_pUnk168->Unk7F06CDB0(a_iA, 0)->m_vLookAt;
        vFirst.Lerp3(*pFrom, m_pUnk168->Unk7F06CDB0(a_iA, a_iOther)->m_vLookAt, m_fUnk54C);
        TFLOAT fFrom = m_pUnk168->Unk7F06CDB0(a_iA, 0)->m_fFOV;
        fFirstFOV = TMath::Lerp(fFrom, m_pUnk168->Unk7F06CDB0(a_iA, a_iOther)->m_fFOV, m_fUnk54C);
    } else {
        TUnk7F06BDA4Node *pNode = m_pUnk168->Unk7F06CDB0(a_iA, 0);
        vFirst = pNode->m_vLookAt;
        fFirstFOV = m_pUnk168->Unk7F06CDB0(a_iA, 0)->m_fFOV;
    }
    TVector4 vSecond;
    TFLOAT fSecondFOV;
    if (IsLinked(m_pUnk168, a_iB) != 0 && a_iOther != 0) {
        TVector4 *pFrom = &m_pUnk168->Unk7F06CDB0(a_iB, 0)->m_vLookAt;
        vSecond.Lerp3(*pFrom, m_pUnk168->Unk7F06CDB0(a_iB, a_iOther)->m_vLookAt, m_fUnk54C);
        TFLOAT fFrom = m_pUnk168->Unk7F06CDB0(a_iB, 0)->m_fFOV;
        fSecondFOV = TMath::Lerp(fFrom, m_pUnk168->Unk7F06CDB0(a_iB, a_iOther)->m_fFOV, m_fUnk54C);
    } else {
        TUnk7F06BDA4Node *pNode = m_pUnk168->Unk7F06CDB0(a_iB, 0);
        vSecond = pNode->m_vLookAt;
        fSecondFOV = m_pUnk168->Unk7F06CDB0(a_iB, 0)->m_fFOV;
    }
    m_vUnk190.Lerp3(vFirst, vSecond, fRest);
    *a_pfOut = TMath::Lerp(fFirstFOV, fSecondFOV, fRest);
    Unk7F072B04(-1, -1);
}

static inline TFLOAT DistanceSq3(const TVector4 &a_rcA, const TVector4 &a_rcB)
{
    TFLOAT fDY = a_rcA.y - a_rcB.y;
    TFLOAT fDX = a_rcA.x - a_rcB.x;
    TFLOAT fDZ = a_rcA.z - a_rcB.z;
    return fDZ * fDZ + (fDX * fDX + fDY * fDY);
}

TINT TUnk80195960::Unk7F071978(const TVector4 *a_pPosition, TINT *a_piOut, TFLOAT *a_pfOut)
{
    TFLOAT afBest[2];
    afBest[0] = lbl_801984EC;
    TINT iResult = 0;
    afBest[1] = lbl_801984EC;
    TUINT uiArea = 0;
    TUINT uiAreas = m_pUnk168->m_uiAreaCount;
    while (uiArea < uiAreas) {
        if (m_pUnk168->m_pAreas[uiArea].Unk7F06BDA4(a_pPosition) != 0)
            break;
        uiArea++;
    }
    TINT iNodes;
    if (uiArea >= uiAreas) {
        iNodes = m_pUnk168->m_iNodeCount;
        TINT j;
        for (j = 0; j < iNodes; j++) {
            if (m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk24 != 3
                && ((m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk24 != 4 && m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk24 != 5)
                    || m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk28 == 0)) {
                TFLOAT fD = DistanceSq3(*a_pPosition, m_pUnk168->Unk7F06CDB0(j, 0)->m_vPosition);
                if (!(fD >= afBest[0])) {
                    a_piOut[0] = j;
                    iResult = 1;
                    afBest[0] = fD;
                }
            }
        }
        for (j = 0; j < iNodes; j++) {
            if (j != a_piOut[0] && m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk24 != 3
                && ((m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk24 != 4 && m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk24 != 5)
                    || m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk28 == 0)) {
                TFLOAT fD = DistanceSq3(*a_pPosition, m_pUnk168->Unk7F06CDB0(j, 0)->m_vPosition);
                if (!(fD >= afBest[1])) {
                    a_piOut[1] = j;
                    iResult = 2;
                    afBest[1] = fD;
                }
            }
        }
    } else {
        TUnk7F06BDA4Area *pArea = &m_pUnk168->m_pAreas[uiArea];
        TINT iNeighbours = pArea->m_oNeighbours.GetCount();
        iNodes = m_pUnk168->m_iNodeCount;
        TINT j;
        for (j = 0; j < iNodes; j++) {
            if (m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk28 == pArea->m_iUnk00) {
                TFLOAT fD = DistanceSq3(*a_pPosition, m_pUnk168->Unk7F06CDB0(j, 0)->m_vPosition);
                if (!(fD >= afBest[0])) {
                    a_piOut[0] = j;
                    iResult = 1;
                    afBest[0] = fD;
                }
            }
        }
        for (TINT n = 0; n < iNeighbours; n++) {
            TUnk7F06BDA4Area *pOther = &m_pUnk168->m_pAreas[pArea->m_oNeighbours.m_aiItems[n]];
            for (j = 0; j < iNodes; j++) {
                if (m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk24 != 3 && m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk28 == pOther->m_iUnk00) {
                    TFLOAT fD = DistanceSq3(*a_pPosition, m_pUnk168->Unk7F06CDB0(j, 0)->m_vPosition);
                    if (!(fD >= afBest[0])) {
                        a_piOut[0] = j;
                        iResult = 1;
                        afBest[0] = fD;
                    }
                }
            }
        }
        for (j = 0; j < iNodes; j++) {
            if (j != a_piOut[0] && m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk24 != 3 && m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk28 == pArea->m_iUnk00) {
                TFLOAT fD = DistanceSq3(*a_pPosition, m_pUnk168->Unk7F06CDB0(j, 0)->m_vPosition);
                if (!(fD >= afBest[1])) {
                    a_piOut[1] = j;
                    iResult = 2;
                    afBest[1] = fD;
                }
            }
        }
        for (TINT n = 0; n < iNeighbours; n++) {
            TUnk7F06BDA4Area *pOther = &m_pUnk168->m_pAreas[pArea->m_oNeighbours.m_aiItems[n]];
            for (j = 0; j < iNodes; j++) {
                if (j != a_piOut[0] && m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk24 != 3 && m_pUnk168->Unk7F06CDB0(j, 0)->m_iUnk28 == pOther->m_iUnk00) {
                    TFLOAT fD = DistanceSq3(*a_pPosition, m_pUnk168->Unk7F06CDB0(j, 0)->m_vPosition);
                    if (!(fD >= afBest[1])) {
                        a_piOut[1] = j;
                        iResult = 2;
                        afBest[1] = fD;
                    }
                }
            }
        }
    }
    if (iResult == 2)
        *a_pfOut = 1.0f - afBest[0] / (afBest[0] + afBest[1]);
    return iResult;
}

void TUnk80195960::Unk7F071FC8()
{
    if (m_iUnk3C0 > 0) {
        TVector3 vShake;
        TVector4 vDelta;
        TFLOAT fTotal = 0.0f;
        TVector4 vCamera = ((ACamera *)m_pUnk164)->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION);
        TINT i;
        for (i = 0; i < m_iUnk3C0; i++) {
            TUnk7F06FAC0 *pShake = &m_aUnk1E0[i];
            vDelta = pShake->m_vUnk00;
            vDelta.x = vDelta.x - vCamera.x;
            vDelta.y = vDelta.y - vCamera.y;
            vDelta.z = vDelta.z - vCamera.z;
            TFLOAT fMagnitudeSq = vDelta.MagnitudeSq();
            if (!(fMagnitudeSq >= pShake->m_fUnk1C)) {
                TFLOAT fDistance = fn_7F312088(fMagnitudeSq);
                if (!(fDistance >= pShake->m_fUnk14))
                    fTotal += pShake->m_fValue;
                else
                    fTotal += pShake->m_fValue * fn_7F312088(1.0f - (fDistance - pShake->m_fUnk14) / (pShake->m_fUnk18 - pShake->m_fUnk14));
            }
        }
        TRandom &rRandom = TSingleton<ARandom>::ms_pSingleton->m_oRandom;
        vShake.z = rRandom.GetFloatMinMax(-1.0f, 1.0f) * fTotal * 0.2f;
        vShake.x = rRandom.GetFloatMinMax(-1.0f, 1.0f) * fTotal * 0.2f;
        vShake.y = rRandom.GetFloatMinMax(-1.0f, 1.0f) * fTotal * 0.2f;
        TMatrix44 oMatrix = TMatrix44::IDENTITY;
        oMatrix.Unk7F293218(vShake.x);
        oMatrix.Unk7F293358(vShake.y);
        oMatrix.Unk7F2932B8(-vShake.z);
        ((ACamera *)m_pUnk164)->SetShakeMatrix(oMatrix);
        for (TINT j = 0; j <= 3; j++) {
            if (m_aiUnk550[j] == -1)
                m_aiUnk550[j] = Unk7F02F6F4Handle(TUnk801956B8::ms_pSingleton, j, 2, 2, 1, 1);
        }
        return;
    }
    for (TINT i = 0; i < 4; i++) {
        if (m_aiUnk550[i] != -1) {
            TUnk801956B8::ms_pSingleton->Unk7F02F6A8(m_aiUnk550[i]);
            m_aiUnk550[i] = -1;
        }
    }
}

extern TINT lbl_80195978;

static inline TVector4 GetRespawnPos(APlayerEntity *a_pPlayer) { return a_pPlayer->m_vUnk2D0; }

TINT TUnk80195960::Unk7F073A44(TFLOAT a_fDeltaTime, TVector4 *a_pOut, TFLOAT *a_pfOut)
{
    TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
    a_pOut->Set(0.0f, 0.0f, 0.0f, 1.0f);
    TINT iCount = 0;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = pPlayers->m_apPlayers[i];
        if (pPlayer != TNULL) {
            if (lbl_80195978 != 0 || IsNotId4(pPlayer) == 1) {
                if (pPlayer->m_uiFlags528 == 1) {
                    TVector4 vPosition = GetRespawnPos(pPlayer);
                    a_pOut->Add(vPosition);
                } else {
                    a_pOut->Add(pPlayer->m_vTranslation);
                }
                iCount++;
            }
        }
    }
    if (iCount == 0)
        *a_pOut = m_vUnk1A0;
    else
        a_pOut->Divide((TFLOAT)iCount);
    if (m_iUnk178 != 0) {
        m_vUnk1A0 = *a_pOut;
        m_vUnk530.Set(0.0f, 0.0f, 0.0f, 1.0f);
    }
    Unk7F073730(&m_vUnk1A0, a_pOut, &m_vUnk530, m_oConsoleVar540.m_fValue, a_fDeltaTime);
    *a_pfOut = 0.0f;
    for (TINT i = 0; i < 4; i++) {
        APlayerEntity *pPlayer = pPlayers->m_apPlayers[i];
        if (pPlayer != TNULL) {
            if (lbl_80195978 != 0 || IsNotId4(pPlayer) == 1) {
                if (pPlayer->m_uiFlags528 == 0) {
                    TFLOAT fDistance = TVector4::Distance(pPlayer->m_vTranslation, m_vUnk1A0);
                    if (!(fDistance <= *a_pfOut))
                        *a_pfOut = fDistance;
                }
            }
        }
    }
    return iCount > 1;
}

typedef T2DList<TUnk7F06FAC0Node> TFadeList;

// The entities the camera sees through are faded out: the nodes in the lists at
// 0x3C4 (touched, fading to 0.2), 0x3CC (faded) and 0x3D4 (fading back in).
void TUnk80195960::Unk7F072400(TFLOAT a_fDeltaTime)
{
    TFadeList::Iterator itNode;
    TFadeList::Iterator itEnd;
    itNode = m_oUnk3C4.Begin();
    itEnd = m_oUnk3C4.End();
    for (; itNode != itEnd; ++itNode)
        itNode->m_iUnk10 = 0;
    itNode = m_oUnk3CC.Begin();
    itEnd = m_oUnk3CC.End();
    for (; itNode != itEnd; ++itNode)
        itNode->m_iUnk10 = 0;

    TUnk7F063540Hits oHits;
    oHits.m_iCount = 0;
    for (TINT i = 0; i < 0x100; i++) {
        TUnk7F0649Hit *pHit = &oHits.m_aHits[i];
        pHit->m_iUnk0 = 0;
        pHit->m_iUnk4 = -1;
        pHit->m_iUnk8 = -1;
        pHit->m_fUnkC = -1.0f;
        pHit->m_iUnk10 = 0;
    }
    TUnk801958E8 *pWorld = TUnk801958E8::ms_pSingleton;
    TFLOAT fRange = TMath::Max(1.0f, TVector4::Distance(m_vUnk190, m_vUnk1A0));
    TFLOAT fFade = 1.0f;
    ACamera *pCamera = (ACamera *)m_pUnk164;
    pWorld->Unk7F063540(pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_TRANSLATION), pCamera->m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD), fRange, &oHits, TNULL, TNULL, 2, -0xB1, 0x27);
    for (TINT i = 0; i < oHits.Unk7F00FCA4(); i++) {
        ANTWorldEntity *pEntity = (ANTWorldEntity *)oHits.m_aHits[i].m_iUnk10;
        if (pEntity != TNULL && (pEntity->m_ucUnkB8 & 2) != 0) {
            TUnk7F06FAC0Node *pNode = (TUnk7F06FAC0Node *)pEntity->m_pUnkBCList;
            if (pNode == TNULL) {
                if (m_oUnk3DC.IsEmpty())
                    pNode = new TUnk7F06FAC0Node();
                else
                    pNode = m_oUnk3DC.PopBack();
                pEntity->m_pUnkBCList = (TUnk7F0247A4 *)pNode;
                pNode->m_pEntity = pEntity;
                pNode->m_fValue = fFade;
                pNode->m_iUnk10 = 1;
                m_oUnk3C4.PushBack(pNode);
            } else {
                pNode->m_iUnk10 = 1;
                pNode->Remove();
                m_oUnk3C4.PushBack(pNode);
            }
        }
    }

    itNode = m_oUnk3C4.Begin();
    while (itNode != m_oUnk3C4.End()) {
        TUnk7F06FAC0Node *pNode = itNode;
        ++itNode;
        if (pNode->m_iUnk10 == 0) {
            pNode->Remove();
            m_oUnk3D4.PushBack(pNode);
        } else {
            pNode->m_fValue = pNode->m_fValue - a_fDeltaTime * 4.0f;
            if (!(pNode->m_fValue > 0.2f)) {
                pNode->m_fValue = 0.2f;
                pNode->Remove();
                m_oUnk3CC.PushBack(pNode);
            }
            pNode->m_pEntity->Unk7F084620(pNode->m_fValue);
        }
    }

    itNode = m_oUnk3CC.Begin();
    while (itNode != m_oUnk3CC.End()) {
        TUnk7F06FAC0Node *pNode = itNode;
        ++itNode;
        if (pNode->m_iUnk10 == 0) {
            pNode->Remove();
            m_oUnk3D4.PushBack(pNode);
        }
        pNode->m_pEntity->Unk7F084620(pNode->m_fValue);
    }

    itNode = m_oUnk3D4.Begin();
    while (itNode != m_oUnk3D4.End()) {
        TUnk7F06FAC0Node *pNode = itNode;
        ++itNode;
        pNode->m_fValue = pNode->m_fValue + a_fDeltaTime;
        if (!(pNode->m_fValue < 1.0f)) {
            pNode->m_pEntity->Unk7F084620(1.0f);
            pNode->m_pEntity->m_pUnkBCList = TNULL;
            pNode->Remove();
            m_oUnk3DC.PushBack(pNode);
        } else {
            pNode->m_pEntity->Unk7F084620(pNode->m_fValue);
        }
    }
}
