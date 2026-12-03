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
#include "game/AGndMotorComponent.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/TUnk80195718.h"
#include "game/AEntityHash.h"
#include "game/TUnk7F0A8010.h"
#include "game/APropWater.h"
#include "game/APropInteractable.h"
#include "game/APropDoor.h"
#include "game/APropSnapTo.h"

TDEFINE_CLASS_NORUNTIME(APlayerEntity, ANTCharEntity, 0x10000, 1);

// The entity-search callbacks that fn_7F0A0CE8 passes to the hash (the
// target finder for each kind of target). Each holds the searching player
// at 4, and answers whether an entity is a valid target. GCC writes their
// inline functions after the static initialiser.
class TUnk7F0A77A4 : public AEntityHashCallback {
public:
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A7864 : public AEntityHashCallback {
public:
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A78AC : public AEntityHashCallback {
public:
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A7938 : public AEntityHashCallback {
public:
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A7A64 : public AEntityHashCallback {
public:
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A7B3C : public AEntityHashCallback {
public:
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A7BC0 : public AEntityHashCallback {
public:
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

class TUnk7F0A7C68 : public AEntityHashCallback {
public:
    virtual TBOOL Unk1(ANTWorldEntity *a_pEntity);
    APlayerEntity *m_pPlayer; // 0x4
};

extern TINT lbl_80195A04 __asm__("lbl_80195A04");
extern TINT lbl_8012DC8C[] __asm__("lbl_8012DC8C");
void Unk7F1EB01C(void *a_pUnk) __asm__("fn_7F1EB01C");
extern TFLOAT lbl_80195A38 __asm__("lbl_80195A38");
// The original's callers leave the argument of these virtuals in r4; their
// code reads it, so they are written as functions that take it.
TINT Unk7F0A5740Impl(APlayerEntity *a_pPlayer, TVector4 *a_pPlanes, TINT a_iCount) __asm__("fn_7F0A5740");
TINT Unk7F28DF50(TVector4 *a_pPoint, TVector4 *a_pPlane) __asm__("fn_7F28DF50");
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

// Slot 181.
void APlayerEntity::Unk7F0A3F30()
{
    if (m_iUnk3BC != -1) {
        TBOOL bCreated = 1;
        if (ASoundManager::ms_pSingleton == TNULL) {
            bCreated = 0;
        }
        if (bCreated == 1) {
            ASoundManager::ms_pSingleton->Unk7F03E3D0(m_iUnk3C8);
        }
    }
}

// Slot 179.
TBOOL APlayerEntity::Unk7F0A3E30()
{
    return ARandom::ms_pSingleton->m_oRandom.GetInt(TUnk8019599C::ms_pSingleton->m_pUnk38->m_iUnk00) == 1;
}

// Slot 180.
TFLOAT APlayerEntity::Unk7F0A3E70()
{
    TUnk8019599CObject38 *pRange = TUnk8019599C::ms_pSingleton->m_pUnk38;
    return ARandom::ms_pSingleton->m_oRandom.GetFloatMinMax(pRange->m_fUnk04, pRange->m_fUnk08);
}

// Slot 182.
TBOOL APlayerEntity::Unk7F0A3F80()
{
    TFLOAT fChance = *(TFLOAT *)TUnk80195718::ms_pSingleton->m_pUnk0;
    return fChance * ARandom::ms_pSingleton->m_oRandom.GetFloat() < 1.0f;
}

// Slot 183.
TBOOL APlayerEntity::Unk7F0A4044()
{
    TFLOAT fChance = TUnk80195718::ms_pSingleton->m_pUnk0->m_fUnk04;
    TFLOAT fValue = fChance * ARandom::ms_pSingleton->m_oRandom.GetFloat();
    if (!(fValue < 1.0f) || m_iUnk3DC == 0) {
        return 0;
    }
    return 1;
}

// Slot 184.
TBOOL APlayerEntity::Unk7F0A4120()
{
    TFLOAT fChance = TUnk80195718::ms_pSingleton->m_pUnk0->m_fUnk08;
    return fChance * ARandom::ms_pSingleton->m_oRandom.GetFloat() < 1.0f;
}

void APlayerEntity::Unk7F0A43C8(void *, TINT a_iSound, void *a_pPlayer)
{
    if (((APlayerEntity *)a_pPlayer)->m_iUnk3C8 == a_iSound && a_pPlayer != TNULL) {
        ((APlayerEntity *)a_pPlayer)->Unk7F0A43BC();
    }
}

// Slot 185.
void APlayerEntity::Unk7F0A41E4()
{
    if (Unk7F0A3F80() == 1 && m_iUnk3CC != -1) {
        ASoundManager *pSounds = ASoundManager::ms_pSingleton;
        if (pSounds->Unk7F03E3D0(m_iUnk3C8) == 0) {
            m_iUnk3C8 = ASoundManager::ms_pSingleton->Unk7F03CE84(m_iUnk3CC, m_vTranslation.AsVector3(), -1.0f);
            pSounds->Unk7F03CFA8(m_iUnk3C8, 1, Unk7F0A43C8, this);
        }
    }
}

// Slot 186.
void APlayerEntity::Unk7F0A428C()
{
    if (Unk7F0A4044() == 1 && m_iUnk3D0 != -1) {
        ASoundManager *pSounds = ASoundManager::ms_pSingleton;
        if (pSounds->Unk7F03E3D0(m_iUnk3C8) == 0) {
            m_iUnk3C8 = pSounds->Unk7F03CE84(m_iUnk3D0, m_vTranslation.AsVector3(), -1.0f);
            pSounds->Unk7F03CFA8(m_iUnk3C8, 1, Unk7F0A43C8, this);
        }
        m_iUnk3DC = 0;
    }
}

// Slot 187.
void APlayerEntity::Unk7F0A433C(TINT a_iUnk, TFLOAT a_fUnk)
{
    if (Unk7F0A4120() == 1 && a_iUnk != -1) {
        m_iUnk3D4 = a_iUnk;
        m_fUnk3D8 = a_fUnk;
    }
}

// Slot 156.
void APlayerEntity::Unk7F0A3CFC()
{
    m_iUnk4E4 = 0;
    TBOOL bResult = Unk7F0A2B08();
    if (bResult == 1) {
        m_iUnk4E4 = bResult;
        m_fUnk530 = 0.0f;
        m_oComponents.m_pMotor->Unk7F0BB150(0);
    } else {
        m_fUnk530 = 0.25f;
    }
}

// Slot 109.
void APlayerEntity::Unk7F07F678(TINT a_iUnk)
{
    ANTCharEntity::Unk7F07F678(a_iUnk);
    Unk7F0A5660()->Unk7F1ED4CC(a_iUnk);
}

void APlayerEntity::Unk7F0A4FAC()
{
    m_iUnk340 = 0;
    m_iUnk344 = 0;
    m_pUnk320 = TNULL;
    Unk7F0A76EC(1);
}

// Slot 160.
TBOOL APlayerEntity::Unk7F0A56A8()
{
    if (m_iUnk40C != 0 || m_iUnk430 != 0 || Unk7F084624() == 6 || Unk7F084624() == 0x92 || m_pUnk320 != TNULL) {
        return 0;
    }
    return 1;
}

// Slot 20.
void APlayerEntity::Unk7F083414(void *a_pUnk, TINT a_iCount)
{
    ANTWorldEntity::Unk7F083414(a_pUnk, a_iCount);
    if (m_pUnk3A8 != TNULL) {
        if (m_pUnk3A8->Unk7F1ED4DC() != 0) {
            m_pUnk3A8->Unk7F083C50();
        }
    }
    if (Unk7F07DB8C() != 0) {
        m_pUnk3AC->Unk7F083C50();
    }
}

void APlayerEntity::Unk7F0A62F0(TINT a_iUnk1, TINT a_iUnk2, TINT a_iUnk3)
{
    TUnk801956B8::ms_pSingleton->Unk7F02F6F4(m_pUnk318, a_iUnk1, a_iUnk2, a_iUnk3, 0);
}

// Slot 161.
void APlayerEntity::Unk7F0A706C()
{
    APropBomb *pBomb = m_pUnk320;
    m_iUnk340 = 0;
    m_iUnk344 = 0;
    if (pBomb != TNULL) {
        pBomb->Unk7F084650(static_cast<TObject *>(this), 0x89, TNULL);
        Unk7F084810(2, -1.0f);
    }
    m_pUnk320 = TNULL;
    m_fUnk534 = 5.0f;
}

void APlayerEntity::Unk7F0A0190(TINT a_iUnk)
{
    TINT bBusy = 0;
    if (m_iUnk2F8 != 0 || m_iUnk2E8 != 0 || lbl_80195A0C != 0) {
        bBusy = 1;
    }
    if (bBusy != 1 || a_iUnk >= 0) {
        m_iUnk2F4 += a_iUnk;
        if (a_iUnk <= 0 && m_iUnk500 == 1) {
            m_iUnk500 = 0;
        }
    }
}

TBOOL APlayerEntity::Unk7F0A0334(TINT a_iOn)
{
    if (a_iOn != 1) {
        m_fUnk300 = 0.0f;
        if (m_iUnk2F8 == 1) {
            m_iUnk2F8 = a_iOn;
            return 1;
        }
    } else {
        m_fUnk300 = m_fUnk2FC;
    }
    m_iUnk2F8 = a_iOn;
    return 0;
}

TBOOL APlayerEntity::Unk7F0A0374(TINT a_iOn)
{
    TFLOAT fValue;
    if (a_iOn == 1) {
        fValue = m_fUnk308;
    } else {
        fValue = 0.0f;
    }
    m_fUnk30C = fValue;
    if (m_iUnk304 == 1 && a_iOn == 0) {
        m_iUnk304 = a_iOn;
        return 1;
    }
    m_iUnk304 = a_iOn;
    return 0;
}

void APlayerEntity::Unk7F0A6998(ANTCharEntity *a_pTarget)
{
    m_pUnk51C->Unk7F0A8094(a_pTarget);
}

void APlayerEntity::Unk7F0A69BC(ANTWorldEntity *a_pOwner)
{
    m_pUnk51C->Unk7F0A8144(a_pOwner);
}

TINT APlayerEntity::Unk7F0A69E0()
{
    return m_pUnk51C->Unk7F0A7104();
}

void *APlayerEntity::Unk7F0A6A04(ANTCharEntity *a_pTarget)
{
    return m_pUnk51C->Unk7F0A80D0(a_pTarget);
}

TINT TUnk7F0A8010::Unk7F0A7104()
{
    return m_iUnk00;
}

// Slot 135.
void *APlayerEntity::Unk7F079814()
{
    AGndMotorComponent *pMotor = (AGndMotorComponent *)AGndMotorComponent::ms_oClass.CreateObject();
    pMotor->Unk10(this);
    pMotor->m_pUnk0C = this;
    pMotor->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pMotor);
    m_oComponents.m_pMotor->Unk19(7.0f);
    return FindComponent<AMotorComponent>();
}

TINT APlayerEntity::Unk7F0A6F0C()
{
    return Unk7F0A5660()->Unk7F1ED4DC();
}

// Slot 21: tests the player's position against a_iCount planes (the original
// reads r4 and r5, which its callers don't set).
TINT Unk7F0A5740Impl(APlayerEntity *a_pPlayer, TVector4 *a_pPlanes, TINT a_iCount)
{
    TINT i = 0;
    TVector4 vPosition = a_pPlayer->Unk7F0847A8();
    TVector4 vExtent = *a_pPlayer->Unk7F084640();
    for (; i < a_iCount; i++) {
        if (Unk7F28DF50(&vPosition, a_pPlanes + i) == -1) {
            return 0;
        }
    }
    return 1;
}

// The inline callback functions.
inline TBOOL TUnk7F0A77A4::Unk1(ANTWorldEntity *a_pEntity)
{
    if (m_pPlayer == a_pEntity) {
        return 0;
    }
    TClass *pClass = &AAbilityPod::ms_oClass;
    if (a_pEntity->GetClass()->IsA(pClass)) {
        TBOOL bResult = 0;
        AAbilityPod *pPod = static_cast<AAbilityPod *>(a_pEntity);
        if (pPod->Unk7F121038() == 1 || m_pPlayer->m_pUnk318 == pPod->m_iUnk190) {
            bResult = 1;
        }
        return bResult;
    }
    return a_pEntity->Unk7F08469C();
}

inline TBOOL TUnk7F0A7864::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer == a_pEntity) {
        bResult = 0;
    } else {
        bResult = a_pEntity->Unk7F0846AC();
    }
    return bResult;
}

inline TBOOL TUnk7F0A78AC::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer != a_pEntity) {
        TClass *pClass = &APropWater::ms_oClass;
        if (a_pEntity->GetClass()->IsA(pClass)) {
            APropWater *pWater = static_cast<APropWater *>(a_pEntity);
            bResult = 0;
            if (pWater->m_iUnk11C != 0) {
                bResult = pWater->m_iUnk160 == 0;
            }
        } else {
            bResult = 0;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL TUnk7F0A7938::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer != a_pEntity) {
        bResult = 0;
        TClass *pInteractable = &APropInteractable::ms_oClass;
        TClass *pDoor = &APropDoor::ms_oClass;
        if (a_pEntity->Unk7F08469C() != 0 || a_pEntity->GetClass()->IsA(pInteractable) || a_pEntity->Unk7F0846AC() != 0 ||
            a_pEntity->Unk7F0846BC() != 0 || a_pEntity->Unk7F0846B4() != 0 || a_pEntity->GetClass()->IsA(pDoor)) {
            bResult = 1;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL TUnk7F0A7A64::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    TClass *pPlayer = &APlayerEntity::ms_oClass;
    if (m_pPlayer->GetClass()->IsA(pPlayer) && m_pPlayer->m_pUnk44C == a_pEntity) {
        return 0;
    }
    if (m_pPlayer != a_pEntity) {
        bResult = 0;
        if (a_pEntity->Unk7F0846BC() != 0) {
            bResult = a_pEntity->Unk7F084688() == 0;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL TUnk7F0A7B3C::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer != a_pEntity) {
        bResult = 0;
        if (a_pEntity->Unk7F084694() != 0) {
            bResult = a_pEntity->Unk7F084688() == 0;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL TUnk7F0A7BC0::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (m_pPlayer != a_pEntity) {
        bResult = 0;
        if (a_pEntity->Unk7F0846BC() != 0 || a_pEntity->Unk7F084694() != 0 || a_pEntity->Unk7F08469C() != 0) {
            bResult = 1;
        }
    } else {
        bResult = 0;
    }
    return bResult;
}

inline TBOOL TUnk7F0A7C68::Unk1(ANTWorldEntity *a_pEntity)
{
    TBOOL bResult;
    if (a_pEntity == m_pPlayer) {
        bResult = 0;
    } else {
        TClass *pClass = &APropSnapTo::ms_oClass;
        bResult = a_pEntity->GetClass()->IsA(pClass);
    }
    return bResult;
}

// Slot 14.
void APlayerEntity::Unk7F084118(const TVector4 &a_rcPosition)
{
    if (m_iUnk344 == 1) {
        TVector4 vOffset = m_vUnk370 - m_vTranslation;
        vOffset.y += m_vUnk360.y;
        TVector4 vNew = a_rcPosition - vOffset;
        ANTWorldEntityAnimated::Unk7F084118(vNew);
        Unk7F09F0B0(0);
    } else {
        ANTWorldEntityAnimated::Unk7F084118(a_rcPosition);
    }
}
