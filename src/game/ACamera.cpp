// Unit 0x7F01CAE0-0x7F01FB44: ACamera (include/game/ACamera.h) and the
// HUD elements defined beside it. Most of them are the walk-bar and
// shadow bars of individual bosses; only ACamera has a TClass.

#include <new>
#include "game/ACamera.h"
#include "game/ANTCharEntity.h"
#include "game/ALoadingScreenState.h"

TDEFINE_CLASS_NORUNTIME(ACamera, TObject, 0x10001, 1);

// The camera's static tuning data. The original's initialiser computes
// lbl_80196B64 from the two constants after the class name in .rodata.
TFLOAT s_afCameraTuning[4] = { 0.5f, -1.0f, 1.0f, -1.0f };
TVector4 s_oCameraDirection(1.0f, 0.5f, 1.0f, -1.0f);
TFLOAT lbl_80196B64 = 60.0f * -10.0f;


ACamera::ACamera()
{
}

ACamera::~ACamera()
{
}

// ---- "Plankton" ----------------------------------------------------------

TUnk7F01CAE0::TUnk7F01CAE0(void *a_pUnk)
    : TUnk7F017890(a_pUnk)
{
    TUnk24 oRecord;
    TUnk8019565C00 *pUnk = TUnk8019565C::ms_pSingleton->m_pUnk10;
    oRecord.m_p1C = pUnk->m_pUnk20;
    oRecord.m_p20 = pUnk->m_pUnk24;
    oRecord.m_p0C = pUnk->m_pUnk08;
    oRecord.m_p10 = pUnk->m_pUnk0C;
    oRecord.m_p14 = pUnk->m_pUnk10;
    oRecord.m_p18 = pUnk->m_pUnk14;
    oRecord.m_p08 = TUnk801956C4::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xEC);
    oRecord.m_p04 = "Plankton";
    m_p8C = pUnk->m_pUnk00;
    m_p90 = pUnk->m_pUnk04;
    Unk7F018998(oRecord);
}

TUnk7F01CAE0::~TUnk7F01CAE0()
{
}

// ---- "ScrewBit"/"WireBit" -------------------------------------------------

TUnk7F01CC28::TUnk7F01CC28()
    : AHudElement(2)
{
    for (TINT i = 0; i < 6; i++) {
        m_apElements[i] = new TUnk7F204B5C("ScrewBit");
        m_apElements[i]->m_uiFlags &= ~1;
    }
    m_pElement = new TUnk7F204B5C("WireBit");
    TUnk8019565C00 *pUnk = TUnk8019565C::ms_pSingleton->m_pUnk00;
    m_apElements[0]->m_oTransform.m_aVectors[0].y = pUnk->m_fUnk1E0;
    m_apElements[0]->m_oTransform.m_aVectors[1].x = pUnk->m_fUnk1E4;
    m_apElements[1]->m_oTransform.m_aVectors[0].y = pUnk->m_fUnk1E8;
    m_apElements[1]->m_oTransform.m_aVectors[1].x = pUnk->m_fUnk1EC;
    m_apElements[2]->m_oTransform.m_aVectors[0].y = pUnk->m_fUnk1F0;
    m_apElements[2]->m_oTransform.m_aVectors[1].x = pUnk->m_fUnk1F4;
    m_apElements[3]->m_oTransform.m_aVectors[0].y = pUnk->m_fUnk1F8;
    m_apElements[3]->m_oTransform.m_aVectors[1].x = pUnk->m_fUnk1FC;
    m_apElements[4]->m_oTransform.m_aVectors[0].y = pUnk->m_fUnk200;
    m_apElements[4]->m_oTransform.m_aVectors[1].x = pUnk->m_fUnk204;
    m_apElements[5]->m_oTransform.m_aVectors[0].y = pUnk->m_fUnk208;
    m_apElements[5]->m_oTransform.m_aVectors[1].x = pUnk->m_fUnk20C;
    m_pElement->m_oTransform.m_aVectors[0].y = pUnk->m_fUnk210;
    m_pElement->m_oTransform.m_aVectors[1].x = pUnk->m_fUnk214;
    Unk7F01CF48();
    Unk7F01CFA8();
}

TUnk7F01CC28::~TUnk7F01CC28()
{
}

TBOOL TUnk7F01CC28::OnAttach()
{
    return TTRUE;
}

void TUnk7F01CC28::OnDetach()
{
    TUnkGUIElement **pp = (TUnkGUIElement **)&m_apElements[0];
    TINT n = 6;
    do {
        TUnkGUIElement *pElem = *pp;
        if (pElem != TNULL) {
            pElem->Unk7F2AC218();
            pElem->m_pParent = TNULL;
            delete pElem;
        }
        *pp = TNULL;
        pp++;
    } while (--n);
    TUnkGUIElement *pElem = m_pElement;
    if (pElem != TNULL) {
        pElem->Unk7F2AC218();
        pElem->m_pParent = TNULL;
        delete pElem;
        m_pElement = TNULL;
    }
}

TBOOL TUnk7F01CC28::Show()
{
    m_oListener.Connect(&TUnk801956D8::ms_pSingleton->m_pUnk4->m_oUnkC0, this, (TGenericListener::t_Callback)&TUnk7F01CC28::Unk7F01D064, 0);
    for (TINT i = 0; i < 6; i++)
        m_apElements[i]->m_uiFlags |= 1;
    m_pElement->m_uiFlags |= 1;
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void TUnk7F01CC28::Hide()
{
    m_oListener.Disconnect();
    for (TINT i = 0; i < 6; i++)
        m_apElements[i]->m_uiFlags &= ~1;
    m_pElement->m_uiFlags &= ~1;
    m_bCurrentlyVisible = TFALSE;
}

void TUnk7F01CC28::Unk7F01D064()
{
    Unk7F01D084();
}

TBOOL TUnk7F01CC28::Unk7F01D084()
{
    return TTRUE;
}

void TUnk7F01CC28::Unk7F01D090()
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            m_apElements[i]->Unk7F20DE58();
    }
    if (m_pElement != TNULL)
        m_pElement->Unk7F20DE58();
}

void TUnk7F01CC28::Unk7F01D0EC(TINT a_iUnk)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            m_apElements[i]->Unk7F2AE610(a_iUnk);
    }
    if (m_pElement != TNULL)
        m_pElement->Unk7F2AE610(a_iUnk);
}

void TUnk7F01CC28::Unk7F01D18C(TFLOAT a_fUnk)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            m_apElements[i]->m_fUnk74 = a_fUnk;
    }
    if (m_pElement != TNULL)
        m_pElement->m_fUnk74 = a_fUnk;
}

void TUnk7F01CC28::Unk7F01D1C4(TFLOAT a_fUnk)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            m_apElements[i]->m_fUnk80 = a_fUnk;
    }
    if (m_pElement != TNULL)
        m_pElement->m_fUnk80 = a_fUnk;
}

void TUnk7F01CC28::Unk7F01D1FC(TFLOAT a_fUnk)
{
    for (TINT i = 0; i < 6; i++) {
        if (m_apElements[i] != TNULL)
            m_apElements[i]->m_fUnk84 = a_fUnk;
    }
    if (m_pElement != TNULL)
        m_pElement->m_fUnk84 = a_fUnk;
}

void TUnk7F01CC28::Update(TFLOAT)
{
}

void TUnk7F01CC28::Unk7F01CF48()
{
    TUnkGUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk24;
    TUnkGUIElement **pp = (TUnkGUIElement **)&m_apElements[0];
    TINT n = 6;
    do {
        TUnkGUIElement *pElem = *pp;
        pElem->Unk7F2AC218();
        pElem->m_pParent = TNULL;
        pRoot->AddChildTail(pElem);
        pp++;
    } while (--n);
}

void TUnk7F01CC28::Unk7F01CFA8()
{
    TUnkGUIElement *pElem = m_pElement;
    TUnkGUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk24;
    pElem->Unk7F2AC218();
    pElem->m_pParent = TNULL;
    pRoot->AddChildTail(pElem);
}

// ---- the single-element HUD element ---------------------------------------

TUnk7F01D234::TUnk7F01D234(TINT a_i0, TUnkHudPair a_oPos, TUnkHudPair a_oSize,
                           TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2, TINT a_i4, TINT a_i5, TINT a_i6)
    : AHudElement(2), m_pElement(TNULL)
{
    TUnkGUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk24;
    TUnk7F204E20 *pElement = new TUnk7F204E20(a_i0, a_oSize, a_f0, a_f1, a_f2, a_i4, a_i5, a_i6);
    m_pElement = pElement;
    pElement->m_iUnk2C = 0;
    pElement->m_iUnk30 = 0;
    pRoot->AddChildTail(m_pElement);
    m_pElement->m_uiFlags &= ~1;
    m_pElement->m_oTransform.SetTranslation(a_oPos.x, a_oPos.y);
}

TUnk7F01D234::~TUnk7F01D234()
{
}

TBOOL TUnk7F01D234::OnAttach()
{
    return TTRUE;
}

void TUnk7F01D234::OnDetach()
{
    TUnkGUIElement *pElem = m_pElement;
    if (pElem != TNULL) {
        pElem->Unk7F2AC218();
        pElem->m_pParent = TNULL;
        delete pElem;
        m_pElement = TNULL;
    }
}

TBOOL TUnk7F01D234::Show()
{
    m_pElement->m_uiFlags |= 1;
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void TUnk7F01D234::Hide()
{
    m_pElement->m_uiFlags &= ~1;
    m_bCurrentlyVisible = TFALSE;
}

void TUnk7F01D234::Update(TFLOAT)
{
}

void TUnk7F01D234::Unk7F01D43C()
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F2056E4();
}

void TUnk7F01D234::Unk7F01D468()
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F205708();
}

void TUnk7F01D234::Unk7F01D494()
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F20572C();
}

void TUnk7F01D234::Unk7F01D4C0()
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F205750();
}

void TUnk7F01D234::Unk7F01D4EC()
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F205774();
}

void TUnk7F01D234::Unk7F01D518(TINT a_iFlag)
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F2057BC(a_iFlag);
}

void TUnk7F01D234::Unk7F01D544(TFLOAT a_fValue)
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F205814(a_fValue);
}

void TUnk7F01D234::Unk7F01D570(TINT a_iAnchor, TINT a_iPivot)
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F2058F4(a_iAnchor, a_iPivot);
}

void TUnk7F01D234::Unk7F01D59C(TFLOAT a_fScale)
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F205918(a_fScale);
}

TINT TUnk7F01D234::Unk7F01D5C8()
{
    return m_pElement->m_iUnk64;
}

TINT TUnk7F01D234::Unk7F01D5D4()
{
    return m_pElement->m_iUnk58;
}

// ---- the listener and one-element HUD element ------------------------------

TUnk7F01D5E0::TUnk7F01D5E0(TVector4 *a_p0, TFLOAT a_f0, TFLOAT a_f1)
    : AHudElement(2), m_pElement(TNULL)
{
    TUnk8019565C00 *pUnk = TUnk8019565C::ms_pSingleton->m_pUnk00;
    TUnkGUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk24;
    m_pElement = new TUnk7F20A894();
    m_pElement->m_iUnk30 = 0;
    m_pElement->m_iUnk2C = 0;
    pRoot->AddChildTail(m_pElement);
    m_pElement->m_uiFlags &= ~1;
    m_pElement->SetDimensions(a_f0, a_f1);
    TFLOAT af[6];
    Unk7F2AF1E8((TVector4 *)af);
    af[0] = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk188;
    af[4] = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk188;
    af[1] = 0.0f;
    af[2] = 0.0f;
    af[3] = 0.0f;
    af[5] = 0.0f;
    Unk7F2AF228(&m_pElement->m_oTransform, af);
    TUINT32 uiColour = ((TUINT32)(TINT)(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk198 * 255.0f) << 24) |
                       ((TUINT32)(TINT)(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk19C * 255.0f) << 16) |
                       ((TUINT32)(TINT)(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk1A0 * 255.0f) << 8) | 0xFF;
    m_pElement->Unk7F20AF38(uiColour);
    m_pElement->m_oTransform.m_aVectors[2].x = a_p0->x;
    m_pElement->m_oTransform.m_aVectors[2].y = a_p0->y;
}

TUnk7F01D5E0::~TUnk7F01D5E0()
{
}

TBOOL TUnk7F01D5E0::OnAttach()
{
    return TTRUE;
}

void TUnk7F01D5E0::OnDetach()
{
    TUnkGUIElement *pElem = m_pElement;
    if (pElem != TNULL) {
        pElem->Unk7F2AC218();
        pElem->m_pParent = TNULL;
        delete pElem;
        m_pElement = TNULL;
    }
}

TBOOL TUnk7F01D5E0::Show()
{
    m_oListener.Connect(&TUnk801956D8::ms_pSingleton->m_pUnk4->m_oUnkC0, this, (TGenericListener::t_Callback)&TUnk7F01D5E0::Unk7F01D908, 0);
    m_pElement->m_uiFlags |= 1;
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void TUnk7F01D5E0::Hide()
{
    m_oListener.Disconnect();
    m_pElement->m_uiFlags &= ~1;
    m_bCurrentlyVisible = TFALSE;
}

void TUnk7F01D5E0::Unk7F01D908()
{
    Unk7F01D928();
}

TBOOL TUnk7F01D5E0::Unk7F01D928()
{
    return TTRUE;
}

void TUnk7F01D5E0::Update(TFLOAT)
{
}

void TUnk7F01D5E0::Unk7F01D934()
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F20AEEC();
}

void TUnk7F01D5E0::Unk7F01D960(TINT a_iFlag)
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F20AE74(a_iFlag);
}

void TUnk7F01D5E0::Unk7F01D98C(TFLOAT a_fValue)
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F20AF24(a_fValue);
}

// ---- "Sandy" ---------------------------------------------------------------

TUnk7F01D9B8::TUnk7F01D9B8(void *a_pUnk)
    : TUnk7F016E88(a_pUnk)
{
    TUnk24 oRecord;
    TUnk8019565C20 *pUnk = TUnk8019565C::ms_pSingleton->m_pUnk20;
    oRecord.m_p1C = pUnk->m_pUnk20;
    oRecord.m_p20 = pUnk->m_pUnk24;
    oRecord.m_p0C = pUnk->m_pUnk08;
    oRecord.m_p10 = pUnk->m_pUnk0C;
    oRecord.m_p14 = pUnk->m_pUnk10;
    oRecord.m_p18 = pUnk->m_pUnk14;
    oRecord.m_p08 = TUnk801956C4::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xE8);
    oRecord.m_p04 = "Sandy";
    Unk7F018998(oRecord);
    m_oRectA8.m_iX = (TINT)pUnk->m_pUnk00;
    m_oRectA8.m_iY = (TINT)pUnk->m_pUnk04;
    m_oRectA8.m_iWidth = (TINT)pUnk->m_pUnk18;
    m_oRectA8.m_iHeight = (TINT)pUnk->m_pUnk14;
}

TUnk7F01D9B8::~TUnk7F01D9B8()
{
}

// ---- the overlay-shadow element -------------------------------------------

TUnk7F01DBCC::~TUnk7F01DBCC()
{
}

// ---- "Vlad" ----------------------------------------------------------------

TUnk7F01F00C::TUnk7F01F00C(void *a_pUnk)
    : TUnk7F017890(a_pUnk)
{
    TUnk24 oRecord;
    TUnk8019565C00 *pUnk = TUnk8019565C::ms_pSingleton->m_pUnk08;
    oRecord.m_p1C = pUnk->m_pUnk20;
    oRecord.m_p20 = pUnk->m_pUnk24;
    oRecord.m_p0C = pUnk->m_pUnk08;
    oRecord.m_p10 = pUnk->m_pUnk0C;
    oRecord.m_p14 = pUnk->m_pUnk10;
    oRecord.m_p18 = pUnk->m_pUnk14;
    oRecord.m_p08 = TUnk801956C4::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xEA);
    oRecord.m_p04 = "Vlad";
    m_p8C = pUnk->m_pUnk00;
    m_p90 = pUnk->m_pUnk04;
    Unk7F018998(oRecord);
}

TUnk7F01F00C::~TUnk7F01F00C()
{
}

// ---- "Walker" --------------------------------------------------------------

TUnk7F01F154::TUnk7F01F154(void *a_pUnk)
    : TUnk7F016E88(a_pUnk)
{
    TUnk24 oRecord;
    TUnk8019565C00 *pUnk = TUnk8019565C::ms_pSingleton->m_pUnk04;
    oRecord.m_p1C = pUnk->m_pUnk28;
    oRecord.m_p20 = pUnk->m_pUnk2C;
    oRecord.m_p0C = pUnk->m_pUnk08;
    oRecord.m_p10 = pUnk->m_pUnk0C;
    oRecord.m_p14 = pUnk->m_pUnk10;
    oRecord.m_p18 = pUnk->m_pUnk14;
    oRecord.m_p08 = TUnk801956C4::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xE9);
    oRecord.m_p04 = "Walker";
    Unk7F018998(oRecord);
    m_oRectA8.m_iX = (TINT)pUnk->m_pUnk00;
    m_oRectA8.m_iY = (TINT)pUnk->m_pUnk04;
    m_oRectA8.m_iWidth = (TINT)pUnk->m_pUnk18;
    m_oRectA8.m_iHeight = (TINT)pUnk->m_pUnk14;
}

TUnk7F01F154::~TUnk7F01F154()
{
}

// ---- ACamera's inline members ---------------------------------------------

inline void ACamera::LookAtPoint(const TVector4 &a_rcEye, const TVector4 &a_rcTarget)
{
    TVector4 vDir = a_rcTarget - a_rcEye;
    vDir.Normalise();
    LookAtDirection(vDir);
    m_oMatrix.m_mMatrix.SetTranslation(a_rcEye);
}

inline void ACamera::RotateAroundWorldUp(TFLOAT a_fRotation)
{
    RotateAroundAxis(s_oCameraDirection, a_fRotation);
}

inline void ACamera::RotateAroundRight(TFLOAT a_fRotation, TFLOAT a_fLimit)
{
    TVector4 vDir = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vDir.AsArray()[3] = 1.0f;
    TVector4 vAxis;
    TQuaternion oQuat;
    vAxis.CrossProduct(vDir, s_oCameraDirection);
    vAxis.Normalise();
    oQuat.SetRotation(vAxis.AsVector3(), a_fRotation);
    TQuaternion::RotateVector(vDir, oQuat, vDir);
    TFLOAT fDot = vDir.Unk7F299154(s_oCameraDirection);
    TFLOAT fLimit = 1.0f - a_fLimit;
    if (!(fDot <= fLimit)) {
        oQuat.SetRotation(vAxis.AsVector3(), -Unk7F311134(fLimit));
        TQuaternion::RotateVector(vDir, oQuat, s_oCameraDirection);
    } else if (!(fDot >= a_fLimit + -1.0f)) {
        TVector4 vDown = s_oCameraDirection;
        vDown.Negate3();
        oQuat.SetRotation(vAxis.AsVector3(), Unk7F311134(fLimit));
        TQuaternion::RotateVector(vDir, oQuat, vDown);
    }
    LookAtDirection(vDir);
}

// a_rcAxis isn't used: the rotation is always around the world up (de
// Blob's retail code does the same).
inline void ACamera::RotateAroundAxis(const TVector4 &a_rcAxis, TFLOAT a_fRotation)
{
    TVector4 vDir = m_oMatrix.m_mMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
    vDir.AsArray()[3] = 1.0f;
    TQuaternion oQuat;
    oQuat.SetRotation(s_oCameraDirection.AsVector3(), a_fRotation);
    TQuaternion::RotateVector(vDir, oQuat, vDir);
    LookAtDirection(vDir);
}

inline void ACamera::SetMatrix(const TMatrix44 &a_rcMatrix)
{
    m_oMatrix.m_mMatrix = a_rcMatrix;
}

inline void ACamera::SetShakeMatrix(const TMatrix44 &a_rcShakeMatrix)
{
    m_oMatrix.m_mShakeMatrix = a_rcShakeMatrix;
}

inline void ACamera::SetViewPlanes(const TPlane *a_pPlanes, TINT a_iNumPlanes)
{
    for (TINT i = 0; i < a_iNumPlanes && i < 6; i++)
        m_aViewPlanes[i] = a_pPlanes[i];
}

inline TBOOL ACamera::IsPointInsideFrustum(const TVector4 &a_rcPoint)
{
    for (TINT i = 0; i < 6; i++) {
        const TPlane &rPlane = m_aViewPlanes[i];
        if (!(rPlane.m_Normal.x * a_rcPoint.x + rPlane.m_Normal.y * a_rcPoint.y + rPlane.m_Normal.z * a_rcPoint.z - rPlane.m_fDistance <= 0.0f))
            return TFALSE;
    }
    return TTRUE;
}

// Defined after its callers, so they call it (the original never inlines it).
inline void ACamera::LookAtDirection(const TVector4 &a_rcVec)
{
    m_oMatrix.m_mMatrix.Unk7F2933F8(a_rcVec, s_oCameraDirection);
}

// ---- overlay-shadow helpers -----------------------------------------------

TUnk7F01DBCC::TUnk7F01DBCC(TINT a_iUnk)
    : AHudElement(2)
{
    m_fUnk1C = 0.0f;
    m_iUnk24 = a_iUnk;
    m_iUnk50 = 1;
    m_pElement48 = TNULL;
    m_iUnk18 = 0;
    m_pElement28 = TNULL;
    m_iUnk2C = 0;
    m_iUnk30 = 0;
    m_iUnk34 = 0;
    m_iUnk38 = 1;
    m_iUnk54 = 0;
    m_pUnk3C = TNULL;
    m_pUnk40 = TNULL;
    m_pElement44 = TNULL;
}

TBOOL TUnk7F01DBCC::OnAttach()
{
    m_pUnk58 = TUnk801956CC::ms_pSingleton;
    m_pElement28 = new TUnk7F20E4B0();
    m_pElement28->Unk7F20E544((TINT)m_pUnk58, (const TWCHAR *)L"", 0.0f);
    m_pElement28->SetAttachment(0, 4);
    m_pElement28->m_uiUnk44 = 1;
    m_pElement28->SetFlag(1, TFALSE);
    TUINT32 uiColour = ((TUINT32)(TINT)(TUnk8019599C::ms_pSingleton->GetUnk0C()->m_fUnk30 * 255.0f) << 24) |
                       ((TUINT32)(TINT)(TUnk8019599C::ms_pSingleton->GetUnk0C()->m_fUnk34 * 255.0f) << 16) |
                       ((TUINT32)(TINT)(TUnk8019599C::ms_pSingleton->GetUnk0C()->m_fUnk38 * 255.0f) << 8) | 0xFF;
    m_pElement28->m_oText.m_uiColour = uiColour;
    Unk7F01E2D4((const TWCHAR *)L"");
    m_pElement44 = new TUnk7F038C88();
    m_pElement48 = new TUnk7F038C88();
    m_pElement44->SetEnabled(TTRUE);
    m_pElement48->SetEnabled(TTRUE);
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    m_pElement44->RemoveFromParent();
    m_pElement44->SetAttachment(0, 0);
    m_pElement48->RemoveFromParent();
    m_pElement48->SetAttachment(0, 0);
    pRoot->AddChildTail(m_pElement48);
    pRoot->AddChildTail(m_pElement44);
    pRoot->AddChildTail(m_pElement28);
    return TTRUE;
}

void TUnk7F01DBCC::OnDetach()
{
    TUnkGUIElement *pElem = static_cast<TUnkGUIElement *>(m_pElement28);
    if (pElem != TNULL) {
        pElem->Unk7F2AC218();
        pElem->m_pParent = TNULL;
        delete pElem;
        m_pElement28 = TNULL;
    }
    pElem = static_cast<TUnkGUIElement *>(m_pElement44);
    if (pElem != TNULL) {
        pElem->Unk7F2AC218();
        pElem->m_pParent = TNULL;
        delete pElem;
        m_pElement44 = TNULL;
    }
    pElem = static_cast<TUnkGUIElement *>(m_pElement48);
    if (pElem != TNULL) {
        pElem->Unk7F2AC218();
        pElem->m_pParent = TNULL;
        delete pElem;
        m_pElement48 = TNULL;
    }
}

TBOOL TUnk7F01DBCC::Show()
{
    Unk7F01DFF4(1);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void TUnk7F01DBCC::Hide()
{
    Unk7F01DFF4(0);
    m_bCurrentlyVisible = TFALSE;
}

void TUnk7F01DBCC::Unk7F01DFF4(TINT a_iUnk)
{
    m_iUnk2C = a_iUnk;
    if (a_iUnk != 1 || TUnk80195DE0::ms_pSingleton->Unk7F20A7EC() != 1)
        Unk7F01E7E4(a_iUnk);
}

void TUnk7F01DBCC::Unk7F01E048(TINT a_iUnk, TFLOAT a_fUnk)
{
    m_iUnk18 = a_iUnk;
    m_fUnk1C = a_fUnk;
}

void TUnk7F01DBCC::Unk7F01E054(TFLOAT a_fDeltaTime)
{
    TFLOAT fValue = 0.0f;
    if (m_iUnk30 == 1) {
        fValue = Unk7F209F18(&m_pElement28->m_oText);
    } else if (m_iUnk34 == 1) {
        fValue = (TFLOAT)(TUINT8)m_pElement44->m_iUnk94;
        fValue -= a_fDeltaTime * TUnk8019599C::ms_pSingleton->GetUnk0C()->m_fUnk2C;
        TMath::Clip(fValue, 0.0f, 1.0f);
        if (m_iUnk30 == 1)
            Unk7F209E5C(&m_pElement28->m_oText, fValue);
        if (m_iUnk34 == 1)
            Unk7F01EC5C(fValue);
        if (!(fValue > 0.0f)) {
            m_iUnk24 = 0;
            Unk7F01E7E4(0);
            Unk7F01E840(0);
        }
    }
}

void TUnk7F01DBCC::Unk7F01E18C(TINT a_iUnk)
{
    TFLOAT fX, fY;
    TUnkGUIElement *p = static_cast<TUnkGUIElement *>(m_pElement28);
    p->GetDimensions(fX, fY);
    TINT iValue = a_iUnk;
    Unk7F01EE08(&iValue, (TINT)fX);
    *(int *)&m_pElement28->m_oTransform.m_aVectors[2].x = iValue ^ 0x80000000;
}

void TUnk7F01DBCC::Unk7F01E22C(TINT a_iUnk)
{
    TFLOAT fX, fY;
    TUnkGUIElement *p = static_cast<TUnkGUIElement *>(m_pElement28);
    p->GetDimensions(fX, fY);
    TINT iValue = a_iUnk;
    Unk7F01EF0C(&iValue, (TINT)fY);
    *(int *)&m_pElement28->m_oTransform.m_aVectors[2].y = iValue ^ 0x80000000;
}

TINT TUnk7F01DBCC::Unk7F01E2CC()
{
    return m_iUnk2C;
}

void TUnk7F01DBCC::Unk7F01E2D4(const TWCHAR *a_wszText)
{
    if (m_pElement28 != TNULL) {
        TUnk7F20E4B0Text *pText = &m_pElement28->m_oText;
        pText->m_wszText = a_wszText;
        pText->m_iUnk5C = 1;
        Unk7F2AE9EC(&m_pElement28->m_oText, 1, Unk7F2AD250(m_pUnk58, a_wszText, 1.0f), Unk7F2AD1B8(m_pUnk58));
    }
}

void TUnk7F01DBCC::Unk7F01E560(TVector4 &a_rOut)
{
    TUnkGUIElement *p = m_pElement28->m_pUnk60;
    TVector4 vPos(p->m_oTransform.m_aVectors[0].x, p->m_oTransform.m_aVectors[0].y, p->m_oTransform.m_aVectors[1].x, p->m_oTransform.m_aVectors[1].y);
    TVector4 vAxis;
    vAxis.Multiply(TVector4::VEC_NEGY, vPos.w);
    TVector4 vSum = vPos + vAxis;
    TVector4 vZero(0.0f, 0.0f, 0.0f, 0.0f);
    if (Unk7F056B20((TINT)TUnk7F055728::ms_pSingleton, &vSum, &vZero, 0.0f, 0.0f, 0.0f, 0.0f) == 0)
        Unk7F01E7E4(1);
    else
        Unk7F01E7E4(0);
    TFLOAT f0, f1;
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    pRoot->GetDimensions(f0, f1);
    a_rOut.x = vSum.x * f0;
    a_rOut.y = vSum.y * f1;
}

void TUnk7F01DBCC::Unk7F01E788()
{
    Unk7F01E7E4(1);
    Unk7F209E5C(&m_pElement28->m_oText, 1.0f);
    Unk7F01E048(1, TUnk8019599C::ms_pSingleton->m_pUnk0C->m_fUnk00);
}

void TUnk7F01DBCC::Unk7F01E7E4(TINT a_iUnk)
{
    m_iUnk30 = a_iUnk;
    if (a_iUnk == 1) {
        Unk7F01E840(0);
        m_pElement28->m_uiFlags |= 1;
    } else {
        m_pElement28->m_uiFlags &= ~1;
    }
}

void TUnk7F01DBCC::Unk7F01E840(TINT a_iUnk)
{
    m_iUnk34 = a_iUnk;
    TUnk7F038C88 *p44 = m_pElement44;
    if (p44 != TNULL) {
        TUINT32 uiFlag = a_iUnk == 1 ? 1 : 0;
        if (uiFlag)
            p44->m_uiFlags |= uiFlag;
        else
            p44->m_uiFlags &= ~1;
        if (a_iUnk == 1) {
            Unk7F01E7E4(0);
            p44->m_iUnk94 = -1;
        }
    }
    TUnk7F038C88 *p48 = m_pElement48;
    if (p48 != TNULL) {
        if (a_iUnk == 1)
            p48->m_uiFlags |= 1;
        else
            p48->m_uiFlags &= ~1;
        if (a_iUnk == 1)
            p48->m_iUnk94 = -1;
    }
}

void TUnk7F01DBCC::Unk7F01E8F4(TFLOAT a_fX, TFLOAT a_fY, TFLOAT a_fDeltaTime)
{
    TINT iX = (TINT)a_fX;
    TINT iY = (TINT)a_fY;
    if (m_pElement44 != TNULL && m_pUnk3C != TNULL) {
        iY -= m_piUnk4C[0];
        if (Unk7F01EE08(&iX, m_pUnk3C->GetWidth()) == TTRUE)
            m_pElement44->Unk7F2AC944((TFLOAT)iX, (TFLOAT)iY, 0.0f);
        if (Unk7F01EF0C(&iY, m_pUnk3C->GetHeight()) == TTRUE)
            m_pElement44->Unk7F2AC944((TFLOAT)iX, (TFLOAT)iY, 0.0f);
    }
    if (m_pElement48 != TNULL && m_pUnk40 != TNULL) {
        iX = (TINT)a_fX;
        if (Unk7F01EE08(&iX, m_pUnk40->GetWidth()) == TTRUE)
            m_pElement48->Unk7F2AC944((TFLOAT)iX, (TFLOAT)iY, 0.0f);
        iY += m_piUnk4C[1];
        Unk7F01ECC8(iY, a_fDeltaTime);
        if (Unk7F01EF0C(&iY, m_pUnk40->GetHeight()) == TTRUE)
            m_pElement48->Unk7F2AC944((TFLOAT)iX, (TFLOAT)iY, 0.0f);
    }
}

// A colour from its channels, as 0xRRGGBBAA (see game/Unk7F1D0750.cpp).
static inline TUINT32 MakeColour(TINT a_iR, TINT a_iG, TINT a_iB, TINT a_iA)
{
    return (a_iR << 24) | (a_iG << 16) | (a_iB << 8) | a_iA;
}

void TUnk7F01DBCC::Unk7F01EC5C(TFLOAT a_fUnk)
{
    if (m_pElement44 != TNULL)
        m_pElement44->m_iUnk94 = MakeColour(0xFF, 0xFF, 0xFF, (TINT)(a_fUnk * 255.0f));
    if (m_pElement48 != TNULL)
        m_pElement48->m_iUnk94 = MakeColour(0xFF, 0xFF, 0xFF, (TINT)(a_fUnk * 255.0f));
}

void TUnk7F01DBCC::Unk7F01ECC8(TINT &a_rValue, TFLOAT a_fUnk)
{
    switch (m_iUnk50) {
    case 0:
        m_iUnk54 -= (TINT)((TFLOAT)TUnk8019565C::ms_pSingleton->m_pUnk28->m_iUnk0C * a_fUnk);
        break;
    case 1:
        m_iUnk54 += (TINT)((TFLOAT)TUnk8019565C::ms_pSingleton->m_pUnk28->m_iUnk0C * a_fUnk);
        break;
    }
    a_rValue += m_iUnk54;
    TMath::Clip(m_iUnk54, 0, m_piUnk4C[2]);
    if (m_iUnk54 == 0)
        m_iUnk50 = 1;
    if (m_piUnk4C[2] == m_iUnk54)
        m_iUnk50 = 0;
}

TBOOL TUnk7F01DBCC::Unk7F01EE08(TINT *a_pValue, TINT a_iUnk)
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TFLOAT f0, f1;
    pRoot->GetDimensions(f0, f1);
    TINT iValue = *a_pValue;
    TINT iWidth = (TINT)f0;
    if (iValue < 0 || iValue > iWidth)
        return TFALSE;
    TINT iStep = (TINT)((TFLOAT)a_iUnk * 0.5f);
    if (iValue + iStep > iWidth - lbl_801956E4) {
        *a_pValue = iWidth - lbl_801956E4 - iStep;
        return TTRUE;
    }
    if (iValue - iStep < lbl_801956E0) {
        *a_pValue = lbl_801956E0 + iStep;
        return TTRUE;
    }
    return TTRUE;
}

TBOOL TUnk7F01DBCC::Unk7F01EF0C(TINT *a_pValue, TINT a_iUnk)
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TFLOAT f0, f1;
    pRoot->GetDimensions(f0, f1);
    TINT iHeight = (TINT)f1;
    TINT iStep = (TINT)((TFLOAT)a_iUnk * 0.5f);
    TINT iValue = *a_pValue;
    TINT iTop = iValue - iStep;
    if (iValue < 0 || iValue > iHeight)
        return TFALSE;
    if (iTop < 0) {
        *a_pValue = lbl_801956DC + iStep;
        return TTRUE;
    }
    return iTop + a_iUnk <= iHeight - lbl_801956E8;
}

void TUnk7F01DBCC::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT f0, f1;
    TVector4 v0, v1;
    if (m_iUnk30 == 1) {
        Unk7F01E054(a_fDeltaTime);
        if (Unk7F01E2CC() == 1) {
            v0 = reinterpret_cast<ANTCharEntity *>(m_iUnk24)->Unk7F07E9D4();
            f0 = 1.0f;
            f1 = 0.0f;
            TFLOAT fDot = v0.GetAngleBetweenVector(v1);
            TFLOAT fScale = (fabs(fDot * (180.0f / lbl_801984C8)) * 0.011111f) + f0;
            TFLOAT fX = TUnk8019599C::ms_pSingleton->GetUnk0C()->m_fUnk10 * fScale;
            if (m_iUnk34 == 1)
                fX = TUnk8019599C::ms_pSingleton->GetUnk0C()->m_fUnk14 * fScale;
            TFLOAT fPlayer = reinterpret_cast<ANTCharEntity *>(m_iUnk24)->Unk7F07E8F8();
            TUnk8019599CInner *pInner = (TUnk8019599CInner *)TUnk8019599C::ms_pSingleton->GetUnk0C();
            TMath::Clip(fPlayer, pInner->m_fUnk08, pInner->m_fUnk0C);
            m_fUnk20 = ((pInner->m_fUnk1C - pInner->m_fUnk18) * (fPlayer / pInner->m_fUnk0C) + pInner->m_fUnk18 + fX) * 0.5f;
            if (m_iUnk30 == 1) {
                Unk7F01E560(v0);
                Unk7F01E18C((TINT)v0.x);
                Unk7F01E560(v0);
                Unk7F01E22C((TINT)v0.y);
            }
            if (m_iUnk34 == 1) {
                Unk7F01E560(v0);
                Unk7F01E560(v1);
                Unk7F01E8F4(v0.x, v1.x, a_fDeltaTime);
            }
        }
    }
}
