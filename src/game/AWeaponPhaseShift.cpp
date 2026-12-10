// Unit 0x7F196DB0-0x7F1974E8: AWeaponPhaseShift (include/game/AWeaponPhaseShift.h).
#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/TUnk80197CFC.h"
#include "toshi/TString8.h"
#include "toshi/T2RedBlackTree.h"
#include "game/AWeaponPhaseShift.h"
#include "game/TUnk7F194E2C.h"
#include "game/TUnk80195C40.h"
#include "game/APlayerEntity.h"
#include "game/ASoundManager.h"
#include "game/TUnk80195958.h"
#include "game/TUnk8019599C.h"
#include "game/AApplication.h"
#include "game/ADanny.h"
#include "game/TUnk7F1972ACObject.h"
#include "game/AWeaponWaterSpray.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk7F069E78.h"
#include "toshi/TModel.h"
#include "toshi/TStringManager.h"

TDEFINE_CLASS(AWeaponPhaseShift, AWeapon, 0x10000, 4);

AWeaponPhaseShift::AWeaponPhaseShift()
{
    m_iUnk10 = 0;
    m_iUnk1C = 0;
    m_fUnk24 = m_fUnk20 = m_fUnk18 = m_fUnk14 = 0.0f;
    m_fUnk28 = 0.0f;
}

AWeaponPhaseShift::~AWeaponPhaseShift()
{
}

void AWeaponPhaseShift::Unk7F18BA0C(TFLOAT a_fDeltaTime)
{
    if (!(m_fUnk14 <= 0.0f)) {
        m_fUnk14 -= a_fDeltaTime;
        if (!(m_fUnk14 > 0.0f))
            ((APlayerEntity *)m_pEntity)->Unk7F07F678(m_iUnk10);
    }

    if (m_iUnk10 != 1 || ((APlayerEntity *)m_pEntity)->m_pUnk44C != TNULL)
        return;

    if (!(m_fUnk28 <= 0.0f)) {
        m_fUnk28 -= a_fDeltaTime;
    } else {
        TUnk80195C40 *pManager = TUnk80195C40::ms_pSingleton;
        m_fUnk18 += a_fDeltaTime;
        TFLOAT fAmount = m_fUnk18 * (TFLOAT)pManager->Unk7F1965B0(Unk7F18BA04(), 1);
        if (!(fAmount < 1.0f)) {
            ((APlayerEntity *)m_pEntity)->Unk7F0A0190(-(TINT)fAmount);
            m_fUnk18 = 0.0f;
        }
        if (((APlayerEntity *)m_pEntity)->IsEmpty() == TTRUE) {
            m_fUnk18 = 0.0f;
            TUnk80195C40::ms_pSingleton->Unk7F19526C(((APlayerEntity *)m_pEntity)->m_pUnk318);
            ((APlayerEntity *)m_pEntity)->Unk7F0803DC(0);
            ((APlayerEntity *)m_pEntity)->Unk7F0A55FC();
            TUnk80195958::ms_pSingleton->Unk7F06E690(5);
            TUnk80195958::ms_pSingleton->Unk7F06E780();
        }
    }
    if (m_iUnk1C == 1) {
        m_fUnk24 += a_fDeltaTime;
        if (!(m_fUnk24 <= TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk04))
            Unk7F197320(0);
        m_fUnk20 += a_fDeltaTime;
        TFLOAT fAmount = m_fUnk20 * -(TFLOAT)TUnk8019599C::ms_pSingleton->m_pUnk08->m_iUnk0C;
        if (!(fAmount >= -1.0f)) {
            ((APlayerEntity *)m_pEntity)->Unk7F0A0190((TINT)fAmount);
            m_fUnk20 = 0.0f;
        }
    }
}

TINT AWeaponPhaseShift::Unk7F197134(TINT a_iMode)
{
    if (a_iMode == 0 && ((APlayerEntity *)m_pEntity)->Unk7F0A34A8() == 1)
        return 0;

    m_iUnk10 = a_iMode;
    m_fUnk14 = 0.25f;
    if (a_iMode == 1) {
        Unk7F19725C(1);
        Unk7F1972AC(1);
        m_fUnk18 = 0.0f;
        m_fUnk28 = TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk08;
        ASoundManager::ms_pSingleton->Unk7F03CE84(0x74, ((APlayerEntity *)m_pEntity)->m_vTranslation.AsVector3(), -1.0f);
    } else {
        Unk7F19725C(0);
        Unk7F1972AC(0);
        Unk7F197320(0);
        m_fUnk18 = 0.0f;
        if (((APlayerEntity *)m_pEntity)->Unk7F0A772C() == 1)
            ASoundManager::ms_pSingleton->Unk7F03CE84(0x7B, ((APlayerEntity *)m_pEntity)->m_vTranslation.AsVector3(), -1.0f);
    }
    return 1;
}

void AWeaponPhaseShift::Unk7F19725C(TINT a_iMode)
{
    if (a_iMode == 1) {
        ((ANTWorldEntity *)m_pEntity)->m_pUnk20->m_iUnk38 = 0x10;
        ((ANTWorldEntity *)m_pEntity)->m_iUnk24 = 0x50;
        return;
    }
    ((ANTWorldEntity *)m_pEntity)->m_pUnk20->m_iUnk38 = lbl_80197CF8 & ~0x10;
    ((ANTWorldEntity *)m_pEntity)->m_iUnk24 = TUnk80197CFC::ms_iFlags | 0x188;
}

void AWeaponPhaseShift::Unk7F1972AC(TINT a_iMode)
{
    if (((ANTWorldEntity *)m_pEntity)->IsA(&ADanny::ms_oClass) == 1)
        ((ADanny *)m_pEntity)->m_pUnk554->Unk7F193B7C(a_iMode);
}

void AWeaponPhaseShift::Unk7F197320(TINT a_iMode)
{
    m_iUnk1C = a_iMode;
    if (a_iMode == 1) {
        ((ANTWorldEntity *)m_pEntity)->m_oComponents.m_pMotor->Unk42(TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk00);
    } else {
        ((ANTWorldEntity *)m_pEntity)->m_oComponents.m_pMotor->Unk42(1.0f);
        m_fUnk20 = 0.0f;
    }
}

TBOOL AWeaponPhaseShift::Unk7F1973B8()
{
    return m_fUnk24 > TUnk8019599C::ms_pSingleton->m_pUnk08->m_fUnk04;
}

void AWeaponPhaseShift::Unk7F1973D8()
{
    m_fUnk24 = 0.0f;
}

TFLOAT AWeaponPhaseShift::UnkStripped2()
{
    return -1.0f;
}
