// Unit 0x7F193344-0x7F193C9C (was game/Unk7F193344.cpp): AWeaponGhostFist.

#include <new>
#include "game/AWeaponGhostFist.h"
#include "game/TUnk8019599C.h"

TDEFINE_CLASS(AWeaponGhostFist, TObject, 0x10000, 16);

AWeaponGhostFist::AWeaponGhostFist() : AWeapon()
{
    m_iUnk50 = 0xC1;
    m_fUnk30 = -1.0f;
    m_iUnk34 = 0;
    m_pHit = 0;
}

void AWeaponGhostFist::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    TFLOAT fValue = m_fUnk30;
    if (!(fValue < 0.0f)) {
        TFLOAT fNew = a_fDeltaTime * 3.0f + fValue;
        m_fUnk30 = fNew;
        if (!(fNew <= 1.0f)) {
            m_iUnk34 = 0;
            m_fUnk30 = -1.0f;
        }
    }
}

void AWeaponGhostFist::Unk7F1934CC(const TVector4 &a_rVec, const TVector4 &a_rVec1)
{
    m_unk10.Unk7F1E5320(a_rVec);
    if (TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(0), 0) == 2)
        m_unk20.Unk7F1E5320(a_rVec1);
}

void AWeaponGhostFist::Unk7F18BA1C()
{
    m_unk10.Unk7F1E53A8();
    if (TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(0), 0) == 2)
        m_unk20.Unk7F1E53A8();
}

void AWeaponGhostFist::Unk7F19358C(const TVector4 &a_rVec, const TVector4 &a_rVec1)
{
    m_unk10.Unk7F1E5410(a_rVec);
    if (TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(0), 0) == 2)
        m_unk20.Unk7F1E5410(a_rVec1);
}

void AWeaponGhostFist::Unk7F1935F0(const TVector4 &a_rVec, const TVector4 &a_rVec1, const TVector4 &a_rVec2)
{
    m_vec40 = a_rVec;
    m_unk10.Unk7F1E5410(a_rVec1);
    if (TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(0), 0) == 2)
        m_unk20.Unk7F1E5410(a_rVec2);
}

void AWeaponGhostFist::Unk7F193680(const TVector4 &a_rVec)
{
    m_fUnk30 = 0.0f;
    m_unk10.Unk7F1E53A8();
    TINT iState = TUnk80195C40::ms_pSingleton->Unk7F196290(TUnk80195C40::Unk7F196500(0), 0);
    if (iState == 2)
        m_unk20.Unk7F1E53A8();

    TUnk7F193680Part *pPart = *(TUnk7F193680Part **)((char *)m_pEntity + 0x9C);
    TFLOAT fDamage = pPart->Unk5C();
    TINT iUnk58 = m_iUnk58;
    TFLOAT fAngle;
    TFLOAT fVec;

    if (iUnk58 == 0) {
        if (lbl_8019743C == 0) {
            lbl_80197438 = Unk7F312390(TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk0C * 0.01745329424738884f);
            lbl_8019743C = 1;
        }
        fAngle = lbl_80197438;
        fVec = TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk08;
    }
    else if (iUnk58 == 1) {
        if (lbl_80197444 == 0) {
            lbl_80197440 = Unk7F312390(TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk04 * 0.01745329424738884f);
            lbl_80197444 = iUnk58;
        }
        fAngle = lbl_80197440;
        fVec = TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk00;
    }
    else if (iUnk58 == 2) {
        if (lbl_8019744C == 0) {
            lbl_80197448 = Unk7F312390(TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk14 * 0.01745329424738884f);
            lbl_8019744C = 1;
        }
        fAngle = lbl_80197448;
        fVec = TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk10;
    }
    else if (iUnk58 == 3) {
        if (lbl_80197454 == 0) {
            lbl_80197450 = Unk7F312390(TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk1C * 0.01745329424738884f);
            lbl_80197454 = 1;
        }
        fAngle = lbl_80197450;
        fVec = TUnk8019599C::ms_pSingleton->m_pUnk4C->m_fUnk18;
    }
    else {
        return;
    }

    TINT iAnim;
    if (iState == 2) {
        iAnim = m_iUnk34 ? 0x19 : 0x18;
        fVec *= 1.5f;
    }
    else {
        iAnim = m_iUnk34 ? 0x17 : 0x16;
    }
    Unk7F18B644((void *)&a_rVec, iAnim, fVec, fAngle);

    TVector4 oColour;
    TVector4 oHit;
    TVector4 oVec;
    oVec.Multiply(a_rVec, fDamage + TUnk8019599C::ms_pSingleton->m_pUnk34->m_fUnk13C);
    oHit = oVec;
    m_pHit = (AProjectileGhostFist *)TUnk80195C20::ms_pSingleton->Unk7F16D5C4(0xD, m_vec40, oHit);
    if (m_pHit != 0) {
        m_pHit->Unk7F1842F0(m_pEntity, m_iUnk50, m_iUnk34);
        if (m_iUnk34 == 1)
            Unk7F18B8E0(1, 2, 4);
    }

    switch (m_iUnk58) {
    case 0: {
        oColour.Set(0.0f, 0.75f, 0.5f, 1.0f);
        m_pHit->Unk7F184C44(0);
        m_pHit->Unk7F184C70(oColour);
        m_pHit->Unk7F184C4C(lbl_801984C8 * 0.125f);
        m_pHit->Unk7F184CD4(lbl_801984C8 * 0.25f, lbl_801984C8 * 1.75f);
        break;
    }
    case 1: {
        oColour.Set(0.0f, 0.74f, 0.5f, 1.0f);
        m_pHit->Unk7F184C44(1);
        m_pHit->Unk7F184C70(oColour);
        m_pHit->Unk7F184C4C(-lbl_801984C8 * 0.125f);
        m_pHit->Unk7F184CD4(lbl_801984C8 * 0.25f, lbl_801984C8 * 1.75f);
        break;
    }
    case 2: {
        oColour.Set(0.0f, 0.7f, 0.5f, 1.0f);
        m_pHit->Unk7F184C44(1);
        m_pHit->Unk7F184C70(oColour);
        m_pHit->Unk7F184CD4(lbl_801984C8 * 1.75f, lbl_801984C8 * 4.0f);
        m_pHit->Unk7F184CE4(lbl_801984D0 + lbl_801984D0);
        break;
    }
    case 3: {
        oColour.Set(0.0f, 0.7f, 0.5f, 1.0f);
        m_pHit->Unk7F184C44(1);
        m_pHit->Unk7F184C70(oColour);
        m_pHit->Unk7F184C4C(-lbl_801984CC);
        m_pHit->Unk7F184CD4(lbl_801984C8 * 0.25f, lbl_801984C8 * 1.75f);
        break;
    }
    }
    Unk7F18B524(m_iUnk34, 1);
}

void AWeaponGhostFist::Unk7F193B7C(TINT a_iUnk)
{
    m_iUnk50 = a_iUnk == 1 ? 0x10 : 0xC1;
}

void AWeaponGhostFist::Unk7F193B9C(TINT a_iUnk)
{
    m_iUnk58 = a_iUnk;
}

inline TINT AWeaponGhostFist::Unk7F18BA04()
{
    return 0;
}

inline AWeaponGhostFist::~AWeaponGhostFist()
{
}
