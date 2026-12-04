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
    : TObject()
{
    const TMatrix44 &id = TMatrix44::IDENTITY;
    m_vUnk10 = id.AsBasisVector4(BASISVECTOR_RIGHT);
    m_vUnk20 = id.AsBasisVector4(BASISVECTOR_UP);
    m_vPosition = id.AsBasisVector4(BASISVECTOR_FORWARD);
    m_vUnk40 = id.AsBasisVector4(BASISVECTOR_TRANSLATION);
    m_vUnk50 = id.AsBasisVector4(BASISVECTOR_RIGHT);
    m_vUnk60 = id.AsBasisVector4(BASISVECTOR_UP);
    m_vUnk70 = id.AsBasisVector4(BASISVECTOR_FORWARD);
    m_vUnk80 = id.AsBasisVector4(BASISVECTOR_TRANSLATION);
    m_f90 = 1.0f;
    m_f98 = lbl_80196B64;
    m_f94 = 200.0f;
    m_fA0 = 0.5f;
    m_f9C = 0.5f;
    for (TINT i = 0; i < 6; i++) {
    }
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
    m_oListener.Connect(&TUnk801956D8::ms_pSingleton->m_pUnk4->m_oUnkC0, this, (TGenericListener::t_Callback)&TUnk7F01CC28::Unk7F01D084, 0);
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

TUnk7F01D234::TUnk7F01D234(TINT a_i0, const TUnk24 &a_roRecord, const TVector4 &a_rcPos,
                           TINT a_i4, TINT a_i5, TINT a_i6, TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2)
    : AHudElement(2), m_pElement(TNULL)
{
    TUnkGUIElement *pRoot = TUnk80195DE0::ms_pSingleton->m_pUnk24;
    m_pElement = new TUnk7F204E20(a_i0, a_roRecord, a_i4, a_i5, a_i6, a_f0, a_f1, a_f2);
    m_pElement->m_iUnk30 = 0;
    m_pElement->m_iUnk2C = 0;
    m_pElement->AddChildTail(pRoot);
    m_pElement->m_uiFlags &= ~1;
    m_pElement->m_oTransform.m_aVectors[0].y = a_rcPos.x;
    m_pElement->m_oTransform.m_aVectors[1].x = a_rcPos.y;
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

void TUnk7F01D234::Unk7F01D570()
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F2058F4();
}

void TUnk7F01D234::Unk7F01D59C()
{
    if (m_pElement != TNULL)
        m_pElement->Unk7F205918();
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
    m_oListener.Connect(&TUnk801956D8::ms_pSingleton->m_pUnk4->m_oUnkC0, this, (TGenericListener::t_Callback)&TUnk7F01D5E0::Unk7F01D928, 0);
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

inline void ACamera::Unk7F01F518(const TVector4 &a_rcPosition, const TVector4 &a_rcTarget)
{
    TVector4 vDir(a_rcTarget.x - a_rcPosition.x, a_rcTarget.y - a_rcPosition.y,
                  a_rcTarget.z - a_rcPosition.z, a_rcTarget.w);
    vDir.Normalise();
    Unk7F01F5D4(vDir);
    m_vUnk40 = a_rcTarget;
}

inline void ACamera::Unk7F01F5D4(const TVector4 &a_rcVec)
{
    ((TMatrix44 *)&m_vUnk10)->Unk7F2933F8(a_rcVec, s_oCameraDirection);
}

inline void ACamera::Unk7F01F600(TFLOAT a_fValue)
{
    Unk7F01F7BC(s_oCameraDirection);
}

inline void ACamera::Unk7F01F628(TFLOAT a_f0, TFLOAT a_f1)
{
    TVector4 vDir(m_vPosition.x, m_vPosition.y, m_vPosition.z, 1.0f);
    TVector4 vAxis;
    TQuaternion oQuat;
    vAxis.CrossProduct(vDir, s_oCameraDirection);
    vAxis.Normalise();
    oQuat.SetRotation(vAxis.AsVector3(), a_f0);
    TQuaternion::RotateVector(vDir, oQuat, vDir);
    TFLOAT fDot = vDir.Unk7F299154(s_oCameraDirection);
    if (fDot < 1.0f - a_f1) {
        oQuat.SetRotation(vAxis.AsVector3(), -Unk7F311134());
        TQuaternion::RotateVector(vDir, oQuat, s_oCameraDirection);
    } else if (fDot > a_f1 - 1.0f) {
        TVector4 vNeg(-s_oCameraDirection.x, -s_oCameraDirection.y, -s_oCameraDirection.z, s_oCameraDirection.w);
        oQuat.SetRotation(vAxis.AsVector3(), -Unk7F311134());
        TQuaternion::RotateVector(vDir, oQuat, vNeg);
    }
    Unk7F01F5D4(vDir);
}

inline void ACamera::Unk7F01F7BC(const TVector4 &a_rcVec)
{
    TVector4 vDir(m_vPosition.x, m_vPosition.y, m_vPosition.z, 1.0f);
    TQuaternion oQuat;
    oQuat.SetRotation(s_oCameraDirection.AsVector3(), vDir.w);
    TQuaternion::RotateVector(vDir, oQuat, vDir);
    Unk7F01F5D4(vDir);
}

inline void ACamera::Unk7F01F848(const TVector4 &a_rcVec)
{
    TUINT32 *pDst = (TUINT32 *)&m_vUnk10;
    const TUINT32 *pSrc = (const TUINT32 *)&a_rcVec;
    TUINT32 i = 0x30;
    TUINT32 t;
    do {
        t = pSrc[0]; pDst[0] = t;
        t = pSrc[1]; pDst[1] = t;
        t = pSrc[2]; pDst[2] = t;
        t = pSrc[3]; pDst[3] = t;
        t = pSrc[4]; pDst[4] = t;
        t = pSrc[5]; pDst[5] = t;
        pSrc += 6;
        pDst += 6;
        i -= 0x18;
    } while (i != 0);
    t = pSrc[0]; pDst[0] = t;
    t = pSrc[1]; pDst[1] = t;
    t = pSrc[2]; pDst[2] = t;
    t = pSrc[3]; pDst[3] = t;
}

inline void ACamera::Unk7F01F8B4(const TVector4 &a_rcVec)
{
    TUINT32 *pDst = (TUINT32 *)&m_vUnk50;
    const TUINT32 *pSrc = (const TUINT32 *)&a_rcVec;
    TUINT32 i = 0x30;
    TUINT32 t;
    do {
        t = pSrc[0]; pDst[0] = t;
        t = pSrc[1]; pDst[1] = t;
        t = pSrc[2]; pDst[2] = t;
        t = pSrc[3]; pDst[3] = t;
        t = pSrc[4]; pDst[4] = t;
        t = pSrc[5]; pDst[5] = t;
        pSrc += 6;
        pDst += 6;
        i -= 0x18;
    } while (i != 0);
    t = pSrc[0]; pDst[0] = t;
    t = pSrc[1]; pDst[1] = t;
    t = pSrc[2]; pDst[2] = t;
    t = pSrc[3]; pDst[3] = t;
}

inline void ACamera::Unk7F01F920(const TVector4 *a_pVec, TINT a_iCount)
{
    if (a_iCount > 0) {
        for (TINT i = 0; i < 6; i++) {
            m_afUnkB0[i * 4 + 0] = *(const TFLOAT *)&a_pVec[i].x;
            m_afUnkB0[i * 4 + 1] = *(const TFLOAT *)&a_pVec[i].y;
            m_afUnkB0[i * 4 + 2] = *(const TFLOAT *)&a_pVec[i].z;
            m_afUnkB0[i * 4 + 3] = a_pVec[i].w;
            if (i + 1 >= a_iCount)
                return;
        }
    }
}

inline TBOOL ACamera::Unk7F01F974(const void *a_pData)
{
    const TFLOAT *pf = (const TFLOAT *)a_pData;
    for (TINT i = 0; i < 6; i++) {
        TFLOAT f = m_afUnkB0[i * 4 + 0] * pf[0] + m_afUnkB0[i * 4 + 1] * pf[1] +
                   m_afUnkB0[i * 4 + 2] * pf[2] - m_afUnkB0[i * 4 + 3];
        if (!(f > 0.0f))
            return TFALSE;
    }
    return TTRUE;
}

// ---- overlay-shadow helpers -----------------------------------------------

TUnk7F01DBCC::TUnk7F01DBCC(TINT a_iUnk)
    : AHudElement(2)
{
    m_fUnk1C = 0.0f;
    m_iUnk24 = a_iUnk;
    m_iUnk50 = 1;
    m_iUnk4C = 0;
    m_iUnk18 = 0;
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
    m_pElement28 = new TUnk7F20E4B0();
    TUnk7F038C88 *p44 = new TUnk7F038C88();
    TUnk7F038C88 *p48 = new TUnk7F038C88();
    m_pElement44 = p44;
    m_pElement48 = p48;
    m_pUnk58 = TUnk801956CC::ms_pSingleton;
    TINT iZero = 0;
    TUnk801956CC::ms_pSingleton->Unk7F20E544(&iZero, 0.0f);
    m_pElement28->m_iUnk30 = 4;
    m_pElement28->m_iUnk2C = 0;
    m_pElement28->m_uiUnk44 |= 1;
    TUINT32 uiColour = ((TUINT32)(TINT)(TUnk8019599C::ms_pSingleton->GetUnk0C()->m_fUnk34 * 255.0f) << 24) |
                       ((TUINT32)(TINT)(TUnk8019599C::ms_pSingleton->GetUnk0C()->m_fUnk38 * 255.0f) << 16) |
                       ((TUINT32)(TINT)(TUnk8019599C::ms_pSingleton->GetUnk0C()->m_fUnk30 * 255.0f) << 8) | 0xFF;
    m_pElement28->m_uiUnkF4 = uiColour;
    TUnk80195DE0::ms_pSingleton->m_pUnk24->AddChildTail(static_cast<TUnkGUIElement *>(m_pElement28));
    p44->Unk16(1);
    p48->Unk16(1);
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TUnkGUIElement *pElem = static_cast<TUnkGUIElement *>(p44);
    pElem->Unk7F2AC218();
    pElem->m_pParent = TNULL;
    pElem->m_iUnk30 = 0;
    pElem->m_iUnk2C = 0;
    pElem = static_cast<TUnkGUIElement *>(p48);
    pElem->Unk7F2AC218();
    pElem->m_pParent = TNULL;
    pElem->m_iUnk30 = 0;
    pElem->m_iUnk2C = 0;
    pRoot->AddChildTail(pElem);
    pRoot->AddChildTail(static_cast<TUnkGUIElement *>(p44));
    pRoot->AddChildTail(static_cast<TUnkGUIElement *>(m_pElement28));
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
    if (a_iUnk != 1 || Unk7F20A7EC(TUnk80195DE0::ms_pSingleton) != 1)
        Unk7F01E7E4(a_iUnk);
}

void TUnk7F01DBCC::Unk7F01E048(TINT a_iUnk, TFLOAT a_fUnk)
{
    m_fUnk1C = a_fUnk;
    m_iUnk24 = a_iUnk;
}

void TUnk7F01DBCC::Unk7F01E054(TFLOAT a_fDeltaTime)
{
    TFLOAT fValue = 0.0f;
    if (m_iUnk30 == 1) {
        fValue = Unk7F209F18(m_pElement28->m_pText);
    } else if (m_iUnk34 == 1) {
        fValue = (TFLOAT)(TUINT8)m_pElement44->m_iUnk94;
        fValue -= a_fDeltaTime * TUnk8019599C::ms_pSingleton->GetUnk0C()->m_fUnk2C;
        TMath::Clip(fValue, 0.0f, 1.0f);
        if (m_iUnk30 == 1)
            Unk7F209E5C(m_pElement28->m_pText, fValue);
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

void TUnk7F01DBCC::Unk7F01E2D4(TINT a_iUnk)
{
    if (m_pElement28 != TNULL) {
        TUnk7F20E4B0Text *p = m_pElement28->m_pText;
        p->m_iUnk4C = a_iUnk;
        p->m_iUnk5C = 1;
        TFLOAT fWidth = Unk7F2AD250((void *)TUnk801956CC::ms_pSingleton, p, 1.0f);
        Unk7F2AE9EC(p, 1, fWidth, (TFLOAT)Unk7F2AD1B8(TUnk801956CC::ms_pSingleton));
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
    Unk7F209E5C(m_pElement28->m_pText, 1.0f);
    Unk7F01E048(1, TUnk8019599C::ms_pSingleton->m_pUnk00->m_fUnk00);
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

void TUnk7F01DBCC::Unk7F01E8F4(TFLOAT a_f0, TFLOAT a_f1, TFLOAT a_f2)
{
    TINT iX = (TINT)a_f0;
    TINT iY = (TINT)a_f1;
    if (m_pElement44 != TNULL && (void *)m_pUnk3C != TNULL) {
        TUnkGUIElement *p = m_pUnk3C;
        TINT iLeft = p->m_iUnk38;
        TINT iOffset = m_iUnk4C;
        iY = iY - iOffset;
        TFLOAT fW = (TFLOAT)(p->m_uiFlags - iLeft);
        iX = iX + iLeft;
        iY = iY + iOffset;
        m_pElement44->Unk7F2AC944((TFLOAT)iX, (TFLOAT)iY, 0.0f);
        iY = (TINT)a_f1 - iOffset;
        m_pElement48->Unk7F2AC944((TFLOAT)iX, (TFLOAT)iY, 0.0f);
    }
    if (m_pElement48 != TNULL && (void *)m_pUnk40 != TNULL) {
        TUnkGUIElement *p = m_pUnk40;
        iX = (TINT)a_f0;
        m_pElement48->Unk7F2AC944((TFLOAT)iX, (TFLOAT)iY, 0.0f);
        iY += m_iUnk50;
        m_pElement48->Unk7F2AC944((TFLOAT)iX, (TFLOAT)iY, 0.0f);
    }
}

void TUnk7F01DBCC::Unk7F01EC5C(TFLOAT a_fUnk)
{
    TINT iValue = (TINT)(a_fUnk * 255.0f);
    if (m_pElement44 != TNULL)
        m_pElement44->m_iUnk94 = iValue | 0xFFFFFF00;
    if (m_pElement48 != TNULL)
        m_pElement48->m_iUnk94 = iValue | 0xFFFFFF00;
}

void TUnk7F01DBCC::Unk7F01ECC8(TINT &a_rValue, TFLOAT a_fUnk)
{
    TINT iDelta = (TINT)((TFLOAT)TFALSE * a_fUnk);
    switch (m_iUnk50) {
    case 0:
        m_iUnk54 -= iDelta;
        break;
    case 1:
        m_iUnk54 += iDelta;
        break;
    }
    a_rValue += m_iUnk54;
    TUnk8019599C::ms_pSingleton->GetUnk0C()->m_fUnk08 = 0.0f;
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
    if (iValue + iStep > iWidth - lbl_801956E4)
        *a_pValue = iWidth - lbl_801956E4 - iStep;
    else if (iValue - iStep < lbl_801956E0)
        *a_pValue = lbl_801956E0 + iStep;
    else
        return TTRUE;
    return TTRUE;
}

TBOOL TUnk7F01DBCC::Unk7F01EF0C(TINT *a_pValue, TINT a_iUnk)
{
    TUnkGUIElement *pRoot = TUnk801956D8::ms_pSingleton->GetRootElement();
    TFLOAT f0, f1;
    pRoot->GetDimensions(f0, f1);
    TINT iValue = *a_pValue;
    TINT iStep = (TINT)((TFLOAT)a_iUnk * 0.5f);
    if (iValue < 0 || iValue > (TINT)f1)
        return TFALSE;
    if (iValue - iStep < 0)
        return (TBOOL)(*a_pValue <= iStep);
    *a_pValue = lbl_801956DC + iStep;
    return TTRUE;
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
