// Unit 0x7F06FAC0-0x7F07496C: the camera controller (TUnk80195960), an
// ANTWorldEntityAnimated that drives the game camera and its shakes.

#include <new>
#include "game/TUnk80195960.h"
#include "game/ACamera.h"
#include "game/AAnimatableObject.h"
#include "toshi/TPString8Static.h"
#include "game/TUnk80195D14.h"
#include "toshi/TGUIScreen.h"

extern "C" TFLOAT fn_7F3125F4(TFLOAT a_fValue);

// The GUI manager (the object in lbl_801956D8); its 0x4 is the screen.
class TUnk801956D8Local {
public:
    TUINT8 m_aUnk00[4];
    TGUIScreen *m_pScreen; // 0x4
};
extern TUnk801956D8Local *lbl_801956D8;
extern TUnk80195D14 *lbl_80195D14;
void Unk7F1C70C4(TUnk80195D14 *a_pPlayers) __asm__("fn_7F1C70C4");

// Float globals of other units.
extern TFLOAT lbl_80195988;
extern TFLOAT lbl_80195990;
extern TFLOAT lbl_8019596C;
extern const TFLOAT lbl_801984CC;
extern TFLOAT lbl_80197380;
extern TFLOAT lbl_80197384;
extern TPString8Static s_strUnk80126A80 __asm__("lbl_80126A80");

void TUnk7F06FAC0::Unk7F06FAC0(const TVector4 &a_rcVec, TFLOAT a_fStart, TFLOAT a_fDuration, TINT a_iMode, TFLOAT a_fUnk14, TFLOAT a_fUnk18)
{
    m_fValue = 0.0f;
    m_vUnk00 = a_rcVec;
    m_fStart = a_fStart;
    m_fUnk14 = a_fUnk14;
    m_fUnk1C = a_fUnk18 * a_fUnk18;
    m_fDuration = a_fDuration;
    m_iMode = a_iMode;
    m_fUnk18 = a_fUnk18;
    m_fTime = 0.0f;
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
    a_pCamera->Unk7F01F518(vPosition, vTarget);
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
        ((ACamera *)m_pUnk164)->Unk7F01F600(-a_fValue);
}

void TUnk80195960::Unk7F071664(TFLOAT a_fValue)
{
    if (m_pUnk164 != TNULL)
        ((ACamera *)m_pUnk164)->Unk7F01F628(-a_fValue, 0.01f);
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
    TFLOAT fAngle = ((ACamera *)m_pUnk164)->m_f98 * 0.5f;
    TFLOAT fDistance = TVector4::Distance(m_vUnk190, m_vUnk1A0);
    return fn_7F3125F4(fAngle) * fDistance * lbl_80195988;
}

TFLOAT TUnk80195960::Unk7F07300C()
{
    TFLOAT fAngle = ((ACamera *)m_pUnk164)->m_f98 * 0.5f;
    TFLOAT fDistance = TVector4::Distance(m_vUnk190, m_vUnk1A0);
    return fn_7F3125F4(fAngle) * fDistance * lbl_80195990;
}

TFLOAT TUnk80195960::Unk7F073074()
{
    TFLOAT fAngle = ((ACamera *)m_pUnk164)->m_f98 * 0.5f;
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
        TUnk80195D14 *pPlayers = lbl_80195D14;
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
    TUnk7F02496C *pAnim = pSet->Unk7F024B3C(pSet, &a_rName);
    if (pAnim == TNULL)
        pAnim = pSet->Unk7F024B3C(&pSet->m_oList08, &a_rName);
    return pAnim->Unk7F024674();
}

void TUnk80195960::Unk7F070878()
{
    if (m_iUnk1B8 != 0) {
        ANTWorldEntity *pEntity = m_pUnk1BC;
        ACamera *pCamera = (ACamera *)m_pUnk164;
        pEntity->Unk7F084118(pCamera->m_vUnk40 + pCamera->m_vPosition * 4.0f);
    }
    ACamera *pCamera = (ACamera *)m_pUnk164;
    TMatrix44 oMatrix = pCamera->GetMatrix();
    oMatrix.AsBasisVector4(BASISVECTOR_RIGHT).Normalise();
    oMatrix.AsBasisVector4(BASISVECTOR_UP).Normalise();
    oMatrix.AsBasisVector4(BASISVECTOR_FORWARD).Normalise();
    pCamera->Unk7F01F848(*(TVector4 *)&oMatrix);
}

void TUnk80195960::Unk7F0710F4(TFLOAT a_fValue)
{
    ACamera *pCamera = (ACamera *)m_pUnk164;
    if (pCamera != TNULL) {
        TVector4 vDirection = pCamera->m_vPosition;
        vDirection.w = 1.0f;
        TVector4 vStep = vDirection * lbl_8019596C;
        TVector4 vMove = vStep * a_fValue;
        TVector4 vResult = pCamera->m_vUnk40 - vMove;
        ((ACamera *)m_pUnk164)->m_vUnk40 = vResult;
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
    const TVector4 &rPlane = *(const TVector4 *)&pCamera->m_afUnkB0[4];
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
    TVector4 vPosition = ((ACamera *)m_pUnk164)->m_vPosition;
    vPosition.w = 1.0f;
    return vPosition;
}

void TUnk80195960::Unk7F071974() {}
void TUnk80195960::Unk7F07196C() {}
void TUnk80195960::Unk7F071970() {}
