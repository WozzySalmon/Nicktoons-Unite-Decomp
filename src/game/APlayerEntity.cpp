// APlayerEntity: the player character base class (ADanny, ATimmy, ABob, ...
// derive from it). Its constructor is fn_7F09B190.
#include <new>
#include "game/APlayerEntity.h"
#include "game/AShield.h"
#include "game/ACamera.h"
#include "game/TUnk8019599C.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk7F1E5D34.h"
#include "game/TUnk7F0154C0.h"
#include "game/TUnk801956B8.h"
#include "game/AEnemy.h"
#include "game/AWeapon.h"
#include "game/AMotorComponent.h"
#include "game/TUnk7F074AB4.h"
#include "game/TUnk7F0AEAF8.h"
#include "game/APropBomb.h"
#include "game/TUnk80195D14.h"
#include "game/AAbilityPod.h"
#include "game/APlayerInputComponent.h"
#include "game/APlayerBehaviour.h"

TDEFINE_CLASS_NORUNTIME(APlayerEntity, ANTCharEntity, 0x10000, 1);

extern TINT lbl_80195A04 __asm__("lbl_80195A04");
extern TINT lbl_8012DC8C[] __asm__("lbl_8012DC8C");
void Unk7F1EB01C(void *a_pUnk) __asm__("fn_7F1EB01C");
extern TFLOAT lbl_80195A38 __asm__("lbl_80195A38");
// The original's callers leave the argument of these virtuals in r4; their
// code reads it, so they are written as functions that take it.
void Unk7F0A2D5CImpl(APlayerEntity *a_pPlayer, TINT a_iUnk) __asm__("fn_7F0A2D5C");
void Unk7F0A2DE0Impl(APlayerEntity *a_pPlayer, TINT a_iPlayer) __asm__("fn_7F0A2DE0");
TINT Unk7F09D14CImpl(APlayerEntity *a_pPlayer, TINT a_iOn, TINT a_iRetry) __asm__("fn_7F09D14C");

// Slot 94.
TINT APlayerEntity::Unk7F0803D4()
{
    return m_iUnk31C != 0;
}

// Slot 97.
TINT APlayerEntity::Unk7F08045C()
{
    return m_iUnk3A4;
}

// Slot 104.
TBOOL APlayerEntity::Unk7F080464()
{
    return 1;
}

// Slot 105.
TBOOL APlayerEntity::Unk7F08046C()
{
    return 1;
}

// Slot 159.
void APlayerEntity::Unk7F0A7654()
{
}

// Slot 82.
TINT APlayerEntity::Unk7F0803B0()
{
    TINT iResult = 0;
    if (lbl_80195A04 != 0 || m_iUnk22C != 0) {
        iResult = 1;
    }
    return iResult;
}

// Slot 84.
TBOOL APlayerEntity::Unk7F07DB8C()
{
    TBOOL bResult = 0;
    if (m_pUnk3AC != TNULL) {
        if (m_pUnk3AC->Unk7F1ED4DC()) {
            bResult = 1;
        }
    }
    return bResult;
}

// Slot 50.
TINT APlayerEntity::Unk7F0846AC()
{
    return 1;
}

// Slot 162.
void APlayerEntity::Unk7F0A76E4(TINT)
{
}

// Slot 167.
void APlayerEntity::Unk7F0A76E8()
{
}

// Slot 168.
void APlayerEntity::Unk7F0A76EC(TINT)
{
}

// Slot 170.
TINT APlayerEntity::Unk7F0A76F0()
{
    return m_iUnk388;
}

// Slot 171.
void APlayerEntity::Unk7F0A76F8()
{
}

// Slot 172.
TINT APlayerEntity::Unk7F0A76FC()
{
    return 0;
}

// Slot 188.
void APlayerEntity::Unk7F0A7704()
{
}

// Slot 192.
TBOOL APlayerEntity::Unk7F0A7708()
{
    return 0;
}

// Slot 193.
void APlayerEntity::Unk7F0A7710(TINT)
{
}

// Slot 194.
AWeapon *APlayerEntity::Unk7F0A7714()
{
    return m_pUnk444;
}

// Slot 196.
TINT APlayerEntity::Unk7F0A771C()
{
    return 0;
}

// Slot 197.
TINT APlayerEntity::Unk7F0A7724(TINT)
{
    return 0;
}

// Slot 198.
TINT APlayerEntity::Unk7F0A772C()
{
    return 1;
}

// Slot 154.
TINT APlayerEntity::Unk7F0A3AE0()
{
    return m_pUnk3B4->m_iUnk18;
}

// Slot 163.
TBOOL APlayerEntity::Unk7F09C768(TINT)
{
    if (m_iUnk31C != 1 && m_iUnk3A4 != 1 && m_iUnk430 == 0 && m_iUnk40C == 0) {
        switch (Unk7F084624()) {
        case 0:
        case 1:
        case 2:
        case 15:
        case 16:
            return 1;
        }
    }
    return 0;
}

// Slot 175.
TBOOL APlayerEntity::Unk7F09C7FC()
{
    if (Unk7F0A7714() != TNULL) {
        if (Unk7F0A0C94(Unk7F0A7714()->Unk7F18B524(1, 0)) == 1) {
            return Unk7F0A7714()->Unk7F18B4BC();
        }
    }
    return 0;
}

// Slot 18.
void APlayerEntity::Unk7F08461C(TINT a_iUnk)
{
    if (Unk7F084688() != 0) {
        if (a_iUnk == 1 && m_pUnk3B4->m_iUnk18 == 0) {
            m_pUnk3B4->Unk7F1E5FF8();
        } else if (a_iUnk == 0 && m_pUnk3B4->m_iUnk18 == 1) {
            m_pUnk3B4->Unk7F1E6144();
        }
    }
    ANTCharEntity::Unk7F08461C(a_iUnk);
}

void APlayerEntity::Unk7F09EE1C(TINT a_iOn)
{
    if (a_iOn == 1) {
        if (m_iUnk3E4 == -1) {
            m_iUnk3E4 = TUnk801956B8::ms_pSingleton->Unk7F02F6F4(m_pUnk318, 2, 2, 4, 1);
        }
    } else if (m_iUnk3E4 != -1) {
        TUnk801956B8::ms_pSingleton->Unk7F02F6A8(m_iUnk3E4);
        m_iUnk3E4 = -1;
    }
}

void APlayerEntity::Unk7F09F8C8()
{
    m_pUnk458 = new TUnk7F01DBCC((TINT)this);
    TUnk7F0154C0::ms_pSingleton->AddMessageBox(m_pUnk458);
    m_pUnk458->Unk7F01DFF4(0);
}

// Slot 174.
void APlayerEntity::Unk7F09C758()
{
    m_fUnk384 = 0.0f;
}

void APlayerEntity::Unk7F09C8C8()
{
    Unk7F1EB01C(m_pUnk4E0);
    if (m_pUnk4E0 != TNULL) {
        if (Unk7F084624() != 0x11) {
            if (Unk7F084624() != 3) {
                Unk7F084810(0x11, -1.0f);
            }
        }
    }
}

// Slot 150: the original reads r4 and r5, which its callers don't set.
TINT Unk7F09D14CImpl(APlayerEntity *a_pPlayer, TINT a_iOn, TINT a_iRetry)
{
    if (a_iOn == 1) {
        if (a_pPlayer->m_iUnk3A4 == 0) {
            a_pPlayer->m_iUnk4F0 = 0;
        } else {
            a_pPlayer->Unk7F0A5668(0);
            a_pPlayer->Unk7F084810(2, -1.0f);
            a_pPlayer->m_pUnk3A8->Unk7F1ECBF8();
        }
    } else if (a_pPlayer->Unk7F084624() != 0x92 && a_pPlayer->m_iUnk3A4 == 0) {
        if (a_pPlayer->Unk7F09CFE4() == 0) {
            if (a_iRetry != 0) {
                a_pPlayer->m_iUnk4F0 = 1;
            }
            return 0;
        }
        a_pPlayer->Unk7F084810(0x92, -1.0f);
        a_pPlayer->Unk7F0A5668(1);
        a_pPlayer->m_pUnk3A8->Unk7F1ECAC4();
    }
    return 1;
}

// Slot 55.
void APlayerEntity::Unk7F084708()
{
    if (m_iUnk340 == 1) {
        Unk7F09EE98();
    }
    Unk7F086264();
}

// Slot 28.
TVector4 *APlayerEntity::Unk7F084640()
{
    if (m_iUnk344 == 1) {
        return &m_vUnk360;
    }
    return &m_vUnk70;
}

// Slot 29.
TVector4 APlayerEntity::Unk7F0847A8()
{
    if (m_iUnk344 == 1) {
        return m_vUnk370;
    }
    TVector4 vResult = m_vTranslation;
    vResult.y -= m_vUnk70.y;
    return vResult;
}

TBOOL APlayerEntity::Unk7F0A0C94(TINT a_iCost)
{
    TBOOL bResult = 0;
    if (m_iUnk2E8 != 0 || m_iUnk2F8 != 0 || lbl_80195A0C != 0 || m_iUnk2E4 >= a_iCost) {
        bResult = 1;
    }
    return bResult;
}

TINT Unk7F0A0CD4() __asm__("fn_7F0A0CD4");
TINT Unk7F0A0CD4()
{
    lbl_80195A0C ^= 1;
    return 1;
}

void APlayerEntity::Unk7F0A43A4()
{
    m_iUnk3D4 = -1;
    m_fUnk3D8 = 0.0f;
}

void APlayerEntity::Unk7F0A43BC()
{
    m_iUnk3C8 = -1;
}

// Slot 124.
TFLOAT APlayerEntity::Unk7F0804E0()
{
    switch (m_pUnk318) {
    case 3:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk04;
    case 0:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk00;
    case 1:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk08;
    case 2:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk0C;
    }
    return 0.001f;
}

// Slot 125.
TFLOAT APlayerEntity::Unk7F0804EC()
{
    switch (m_pUnk318) {
    case 3:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk14;
    case 0:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk10;
    case 1:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk18;
    case 2:
        return TUnk8019599C::ms_pSingleton->m_pUnk28->m_fUnk1C;
    }
    return 0.001f;
}

// Slot 122.
void APlayerEntity::Unk7F07DA44(TINT a_iUnk)
{
    if (lbl_8012DC8C[0] == 0) {
        ANTCharEntity::Unk7F07DA44(a_iUnk);
    }
}

// Slot 176.
void APlayerEntity::Unk7F0A3240()
{
    m_fUnk384 = 0.0f;
    m_iUnk380 = 0;
    m_iUnk31C = 0;
    m_iUnk3B8 = 0;
}

void APlayerEntity::Unk7F0A5668(TINT a_iUnk)
{
    m_iUnk3A4 = a_iUnk;
    m_oComponents.m_pMotor->Unk37(a_iUnk);
}

AShield *APlayerEntity::Unk7F0A5660()
{
    return m_pUnk3A8;
}

TINT APlayerEntity::Unk7F0A6908()
{
    return TUnk80195C40::ms_pSingleton->Unk7F1965B0(1, 1);
}

TBOOL APlayerEntity::Unk7F0A6934(TINT a_iState, TFLOAT a_fTime)
{
    if (m_pUnk44C != TNULL) {
        switch (a_iState) {
        case 15:
        case 16:
        case 20:
            break;
        default:
            m_pUnk44C->Unk7F084810(a_iState, a_fTime);
        }
        return 1;
    }
    return 0;
}

// Slot 140.
TBOOL APlayerEntity::Unk7F0803DC(TINT a_iState)
{
    if (m_iUnk310 != 0) {
        ((TUnk7F01D234 *)m_iUnk310)->Unk7F01D43C();
    }
    m_iUnk174 = a_iState;
    return 1;
}

// Slot 151.
void Unk7F0A2D5CImpl(APlayerEntity *a_pPlayer, TINT a_iUnk)
{
    if (a_iUnk == 0) {
        a_pPlayer->m_iUnk394 = 1;
        a_pPlayer->m_fUnk398 = 0.0f;
    } else if (a_pPlayer->m_iUnk394 != 0) {
        a_pPlayer->m_iUnk394 = 0;
        if (!(a_pPlayer->m_fUnk398 > lbl_80195A38)) {
            a_pPlayer->Unk7F0A2F74();
        } else {
            a_pPlayer->m_iUnk39C = 0;
        }
    }
}

// Slot 152.
void Unk7F0A2DE0Impl(APlayerEntity *a_pPlayer, TINT a_iPlayer)
{
    if (a_iPlayer != a_pPlayer->m_pUnk318 && a_iPlayer != 5) {
        if (TUnk80195D14::ms_pSingleton->GetPlayer(a_iPlayer)->Unk7F084688() != 1) {
            a_pPlayer->m_iUnk3A0 = a_iPlayer;
            if (TUnk80195D14::ms_pSingleton->Unk7F1C708C(a_iPlayer, a_pPlayer->m_pUnk318) != 0) {
                TUnk80195D14::ms_pSingleton->Unk7F1C6ED8(a_iPlayer, a_pPlayer->m_pUnk318);
            }
        }
    }
}

// Slot 178.
void APlayerEntity::Unk7F0A3318()
{
    if (Unk7F084624() == 0x8E) {
        Unk7F084810(0x90, -1.0f);
    } else {
        Unk7F084810(0x85, -1.0f);
    }
}

void APlayerEntity::Unk7F0A33DC()
{
    Unk7F082720();
    Unk7F084810(2, -1.0f);
    m_oComponents.m_pMotor->Unk26();
    m_iUnk380 = 0;
    m_fUnk384 = 0.0f;
    m_iUnk3B8 = 0;
    m_iUnk4F0 = 0;
    if (m_iUnk40C != 0) {
        Unk7F0A4940();
        if (m_iUnk40C == 4) {
            ((AAbilityPod *)m_iUnk410)->Unk7F11FD24(1);
        }
        m_iUnk40C = 0;
        m_iUnk410 = 0;
    }
}

// Slot 166 helper.
void APlayerEntity::Unk7F0A2E8C()
{
    m_iUnk3A0 = 5;
    m_iUnk394 = 0;
    m_fUnk398 = 0.0f;
    FindComponent<APlayerInputComponent>()->m_iUnk3C = 0;
}

void APlayerEntity::Unk7F0A31BC()
{
    APlayerEntity **ppPlayer = TUnk80195D14::ms_pSingleton->m_apPlayers;
    for (TINT i = 4; i != 0; i--) {
        APlayerEntity *pPlayer = *ppPlayer++;
        if (pPlayer->Unk7F080388() == 0) {
            pPlayer->m_oComponents.m_pBehaviour->Unk7F0B0E4C();
        }
    }
}
