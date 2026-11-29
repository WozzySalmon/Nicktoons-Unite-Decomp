// Unit 0x7F0BB4EC-0x7F0BC670: APlayerInputComponent (was
// game/Unk7F0BB4EC.cpp), the player's controller-to-entity input component.

#include <new>
// This file's .rodata has TRenderName.h's "[ERROR] ..." string between
// "bad_alloc" and the constants (as in game/AFlyThroughState.cpp).
#include "toshi/TRenderName.h"
#include "game/APlayerInputComponent.h"
#include "game/ASBL1SandyEscortState.h"
#include "game/AMotorComponent.h"
#include "game/ANTWorldEntity.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195958.h"
#include "game/TUnk80195960.h"
#include "game/TUnk80195C40.h"
#include "game/TUnk80195D14.h"
#include "toshi/TInputDeviceController.h"
#include "toshi/TInputInterface.h"
#include "toshi/TVector2.h"
#include "toshi/TVector3.h"
#include "game/AAnimatableObject.h"

// A pooled name used by the player's state check, and the input dead zone.
extern TPString8 lbl_801970D8 __asm__("lbl_801970D8");
extern const TFLOAT lbl_801984F0 __asm__("lbl_801984F0");

TDEFINE_CLASS(APlayerInputComponent, ANTEntityComponent, 0x10000, 16);

APlayerInputComponent::APlayerInputComponent()
{
    m_pUnk18 = TNULL;
    m_vUnk1C = TVector2::VEC_ZERO;
    m_iUnk24 = 0;
    m_iUnk28 = 0;
    m_iUnk2C = 0;
    m_iUnk30 = 0;
    m_iUnk34 = 0;
    m_iUnk38 = 0;
    m_iUnk3C = 0;
    m_iUnk40 = 0;
    m_iUnk44 = 0;
    m_iUnk48 = 0;
    m_iUnk4C = 0;
    m_iUnk50 = 0;
    m_iUnk54 = 0;
    m_iUnk58 = 0;
    m_iUnk5C = 0;
    m_iUnk60 = 0;
    m_iUnk64 = 0;
    m_iUnk68 = 1;
    m_fUnk90 = 0.0f;
    m_fUnk94 = 0.0f;
    m_fUnk98 = 0.0f;
    m_fUnk08 = 0.0f;
}

APlayerInputComponent::~APlayerInputComponent()
{
}

void APlayerInputComponent::Unk6()
{
}

void APlayerInputComponent::Unk7()
{
}

void APlayerInputComponent::Unk9(TFLOAT a_fDeltaTime)
{
    TINT iPlayer = (TINT)((APlayerEntity *)m_pUnk0C)->m_pUnk318;
    if (!((TInputDevice *)TUnk80195D14::ms_pSingleton->m_aiControllers[iPlayer])->IsEnabled())
        Unk7F0BC4B0();

    if (!(m_fUnk98 <= 0.0f))
        m_fUnk98 -= a_fDeltaTime;

    if (m_pUnk18 == TNULL)
        return;

    APlayerEntity *pPlayer = (APlayerEntity *)m_pUnk0C;
    TINT iPlayerState = pPlayer->Unk7F084688();
    pPlayer->Unk7F07EA70(); // main declares slot 106 without a result
    if (iPlayerState != 0) {
        Unk7F0BBC78();
        return;
    }

    if (m_vUnk1C.MagnitudeSq() >= lbl_801984F0) {
        TFLOAT fScale = 40.0f;
        if (m_iUnk30 != 0) {
            TFLOAT fFactor = 1.0f / (TFLOAT)m_iUnk30;
            m_vUnk1C.x *= fFactor;
            m_vUnk1C.y *= fFactor;
        }

        TINT iState = pPlayer->Unk7F084624();
        if (iState == 0x10)
            fScale = 10.0f;
        if (iState != 0xB && iState != 0x81) {
            TVector2 oMove(m_vUnk1C.x * fScale, m_vUnk1C.y * fScale);
            ((AMotorComponent *)m_pUnk18)->Unk7F0BB14C(oMove);
        }

        switch (iState) {
        case 0x17:
            if (pPlayer->m_pAnimD0->Unk7F020E64(lbl_801970D8) != 0)
                break;
        case 2:
        case 0:
        case 1:
        case 0xF:
            if (((AMotorComponent *)m_pUnk18)->Unk36() == 0) {
                TFLOAT fLimit = (pPlayer->m_fUnk158 * pPlayer->m_fUnk160 + pPlayer->m_fUnk158) /
                                (pPlayer->m_fUnk15C * pPlayer->m_fUnk160 + pPlayer->m_fUnk15C);
                TBOOL bFast = TFALSE;
                if (!(m_vUnk1C.Magnitude() <= fLimit))
                    bFast = TTRUE;
                pPlayer->Unk7F084810(bFast, -1.0f);
            }
            break;
        }
    } else if (pPlayer->Unk7F084624() <= 1) {
        pPlayer->Unk7F084810(2, -1.0f);
    }

    if (m_iUnk24 != 0) {
        pPlayer->Unk7F0A3CFC();
        m_iUnk24 = 0;
    }
    if (m_iUnk28 != 0)
        pPlayer->Unk7F0A3D8C();
    if (m_iUnk2C != 0) {
        pPlayer->Unk7F0A3D8C();
        m_iUnk28 = 0;
        m_iUnk2C = 0;
    }
    if (m_iUnk34 != 0) {
        pPlayer->Unk7F0A2D5C();
        m_iUnk34 = 0;
    }
    if (m_iUnk38 != 0) {
        pPlayer->Unk7F0A2D5C();
        m_iUnk38 = 0;
    }
    if (m_iUnk54 != 0) {
        pPlayer->Unk7F09C968();
        m_iUnk54 = 0;
    }
    if (m_iUnk58 != 0) {
        pPlayer->Unk7F09B9C8();
        m_iUnk58 = 0;
    }
    if (m_iUnk5C != 0) {
        pPlayer->Unk7F09C968();
        m_iUnk5C = 0;
    }
    if (m_iUnk60 != 0) {
        pPlayer->Unk7F09B9C8();
        m_iUnk60 = 0;
    }
    if (m_iUnk40 != 0) {
        if (!(m_fUnk90 <= 0.0f)) {
            m_fUnk90 -= a_fDeltaTime;
        } else {
            m_fUnk90 = 0.0f;
            pPlayer->Unk7F0A3BDC(); // main declares slot 155 without a result
            {
                TUnk80195C40::ms_pSingleton->Unk7F19519C(iPlayer);
                APlayerEntity *pOther = TUnk80195D14::ms_pSingleton->GetPlayer(iPlayer);
                if (pOther != TNULL) {
                    // The original passes this icon to slot 95; ANTCharEntity's
                    // shared declaration has no arguments (AGhost.h's override
                    // confirms it), so it cannot be expressed here.
                    TUnk80195C40::ms_pSingleton->Unk7F194FCC(iPlayer);
                    pOther->Unk7F0803DC();
                }
            }
        }
    }
    if (m_iUnk44 != 0) {
        if (!(m_fUnk94 <= 0.0f)) {
            m_fUnk94 -= a_fDeltaTime;
        } else {
            m_fUnk94 = 0.0f;
            pPlayer->Unk7F0A3BDC(); // main declares slot 155 without a result
            {
                TUnk80195C40::ms_pSingleton->Unk7F195204(iPlayer);
                APlayerEntity *pOther = TUnk80195D14::ms_pSingleton->GetPlayer(iPlayer);
                if (pOther != TNULL) {
                    // The original passes this icon to slot 95; ANTCharEntity's
                    // shared declaration has no arguments (AGhost.h's override
                    // confirms it), so it cannot be expressed here.
                    TUnk80195C40::ms_pSingleton->Unk7F194FCC(iPlayer);
                    pOther->Unk7F0803DC();
                }
            }
        }
    }
    Unk7F0BBC78();
}

void APlayerInputComponent::Unk7F0BBC78()
{
    m_iUnk30 = 0;
    m_vUnk1C = TVector2::VEC_ZERO;
}

void APlayerInputComponent::Unk7F0BBC9C()
{
    m_iUnk4C = 0;
}

void Unk7F0BBCA8(TVector2 &a_rOut, TInputInterface::InputEvent *a_pEvent, TINT a_iDoodad)
{
    TVector2 oAxes;
    oAxes.x = a_pEvent->m_pSource->GetAxisFloat(a_iDoodad, 0);
    oAxes.y = -a_pEvent->m_pSource->GetAxisFloat(a_iDoodad, 1);
    a_rOut = oAxes;
}

TINT APlayerInputComponent::Unk7F0BBD40(TINT a_iDoodad, TInputInterface::InputEvent *a_pEvent)
{
    if (m_iUnk10 == 0 || m_fUnk98 > 0.0f)
        return 0;

    TUnk80195D14 *pPlayers = TUnk80195D14::ms_pSingleton;
    if (m_iUnk64 != 0 && (TUINT)(a_iDoodad - 0x28) > 1U && a_iDoodad != 0x39) {
            if (a_iDoodad == 0x3A)
                m_iUnk64 = 0;
            return 0;
        }

        APlayerEntity *pPlayer = (APlayerEntity *)m_pUnk0C;
        TBOOL bHasController = pPlayer->m_pUnk4E0 != TNULL;
        if (bHasController && a_iDoodad != 0xF && a_iDoodad != 0x19 && a_iDoodad != 0x39 &&
            a_iDoodad != 0x29 && a_iDoodad != 0x28) {
            pPlayer->Unk7F09C8C8();
            Unk7F0BBC78();
            return 0;
        }

        TINT iPlayer = pPlayers->Unk7F1C69C4(a_pEvent->m_pSource);
        TVector2 oAxes = TVector2::VEC_ZERO;
        TINT iResult = 1;

        switch (a_iDoodad) {
        case 0xF:
            if (m_iUnk68 == 1) {
                TUnk7F01F518 *pCameraState = (TUnk7F01F518 *)TUnk80195960::ms_pSingleton->m_pUnk164;
                m_vUnk70 = pCameraState->m_vecUnk30;
                m_vUnk80 = pCameraState->m_vecUnk10;
                m_vUnk80.y = 0.0f;
                m_vUnk70.y = 0.0f;
                m_vUnk70.Normalize();
                m_vUnk80.Normalize();
            }
            Unk7F0BBCA8(oAxes, a_pEvent, TInputDeviceController::STICK_LEFT);
            if (pPlayer->m_pUnk4E0 != TNULL) {
                TINT iState = ((ANTWorldEntity *)pPlayer->m_pUnk4E0)->Unk7F084624();
                if (iState == 0x11 || iState == 3) {
                    m_iUnk68 = 1;
                    pPlayer->Unk7F09C8C8();
                }
            }
            if (oAxes.x != 0.0f) {
                TFLOAT fX = oAxes.x;
                oAxes.x = m_vUnk80.x * fX + fX;
                oAxes.y = m_vUnk80.z * fX + oAxes.y;
            }
            if (oAxes.y != 0.0f) {
                TFLOAT fY = oAxes.y;
                oAxes.x = m_vUnk70.x * fY + oAxes.x;
                oAxes.y = m_vUnk70.z * fY + fY;
            }
            m_iUnk30++;
            break;

        case 0x19: {
            TVector2 oStick;
            Unk7F0BBCA8(oStick, a_pEvent, TInputDeviceController::STICK_RIGHT);
            TUnk80195960::ms_pSingleton->Unk7F071614(oStick);
            break;
        }

        case 0x39:
            TUnk80195958::ms_pSingleton->Unk7F06E42C(a_pEvent->m_pSource);
            Unk7F0BC4B0();
            break;

        case 0x30:
            if (a_pEvent->m_eEventType == 0) {
                m_iUnk24 = 1;
                m_iUnk28 = 1;
            } else if (a_pEvent->m_eEventType == 1) {
                m_iUnk2C = 1;
            }
            break;

        case 0x3C:
            if (a_pEvent->m_eEventType == 0) {
                TUnk80195C40::ms_pSingleton->Unk7F19519C(iPlayer);
                m_fUnk90 = 0.3f;
                APlayerEntity *pOther = TUnk80195D14::ms_pSingleton->GetPlayer(iPlayer);
                if (pOther != TNULL && pOther->m_iUnk310 != 0)
                    pOther->Unk7F01D468();
                TUnk80195958::ms_pSingleton->Unk7F06E690(5);
            } else if (a_pEvent->m_eEventType == 1) {
                m_iUnk40 = 0;
                APlayerEntity *pOther = TUnk80195D14::ms_pSingleton->GetPlayer(iPlayer);
                if (pOther != TNULL && pOther->m_iUnk310 != 0)
                    pOther->Unk7F01D494();
                TUnk80195958::ms_pSingleton->Unk7F06E780();
            }
            break;

        case 0x3D:
            if (a_pEvent->m_eEventType == 0) {
                TUnk80195C40::ms_pSingleton->Unk7F195204(iPlayer);
                m_fUnk94 = 0.3f;
                APlayerEntity *pOther = TUnk80195D14::ms_pSingleton->GetPlayer(iPlayer);
                if (pOther != TNULL && pOther->m_iUnk310 != 0)
                    pOther->Unk7F01D468();
                TUnk80195958::ms_pSingleton->Unk7F06E690(5);
            } else if (a_pEvent->m_eEventType == 1) {
                m_iUnk44 = 0;
                APlayerEntity *pOther = TUnk80195D14::ms_pSingleton->GetPlayer(iPlayer);
                if (pOther != TNULL && pOther->m_iUnk310 != 0)
                    pOther->Unk7F01D494();
                TUnk80195958::ms_pSingleton->Unk7F06E780();
            }
            break;

        case 0x3B:
            if (a_pEvent->m_eEventType == 0) {
                pPlayer->Unk7F09D14C();
                m_iUnk48 = 1;
            } else if (a_pEvent->m_eEventType == 1) {
                pPlayer->Unk7F09D14C();
                m_iUnk48 = 0;
            }
            break;

        case 0x3E:
            if (a_pEvent->m_eEventType == 0) {
                m_iUnk34 = 1;
                m_iUnk3C = 1;
            } else if (a_pEvent->m_eEventType == 1) {
                m_iUnk38 = 1;
                m_iUnk3C = 0;
                pPlayer->Unk7F0A2DE0();
            }
            break;

        case 0x2E:
            if (a_pEvent->m_eEventType == 0) {
                m_iUnk5C = 1;
                m_iUnk4C = 1;
            } else if (a_pEvent->m_eEventType == 1) {
                m_iUnk60 = 1;
                m_iUnk4C = 0;
            }
            break;

        case 0x2F:
            if (a_pEvent->m_eEventType == 0) {
                m_iUnk54 = 1;
                m_iUnk50 = 1;
            } else if (a_pEvent->m_eEventType == 1) {
                m_iUnk58 = 1;
                m_iUnk50 = 0;
            }
            break;

        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            if (a_pEvent->m_eEventType == 0) {
                if (m_iUnk3C != 0) {
                    if (a_iDoodad == 0x11)
                        pPlayer->Unk7F0A2DE0();
                    else if (a_iDoodad == 0x12)
                        pPlayer->Unk7F0A2DE0();
                    else if (a_iDoodad == 0x13)
                        pPlayer->Unk7F0A2DE0();
                    else
                        pPlayer->Unk7F0A2DE0();
                } else {
                    if (((ANTWorldEntity *)pPlayer->m_pUnk4E0)->Unk7F084624() != 1)
                        return 0;
                    if (a_iDoodad == 0x11)
                        pPlayers->Unk7F1C6110(iPlayer, 0);
                    else if (a_iDoodad == 0x12)
                        pPlayers->Unk7F1C6110(iPlayer, 3);
                    else if (a_iDoodad == 0x13)
                        pPlayers->Unk7F1C6110(iPlayer, 2);
                    else
                        pPlayers->Unk7F1C6110(iPlayer, 1);
                }
            } else if (a_pEvent->m_eEventType == 1) {
                if (a_iDoodad == 0x11)
                    pPlayer->Unk7F0A2DE0();
                else if (a_iDoodad == 0x12)
                    pPlayer->Unk7F0A2DE0();
                else if (a_iDoodad == 0x13)
                    pPlayer->Unk7F0A2DE0();
                else
                    pPlayer->Unk7F0A2DE0();
            }
            break;

        default:
            iResult = 0;
            break;
        }

        if (iResult == 2)
            a_pEvent->StartRepeat();
        oAxes.ClampMagnitude(0.3f);
            m_vUnk1C.x += oAxes.x;
        m_vUnk1C.y += oAxes.y;
        return iResult;
}

void APlayerInputComponent::Unk10()
{
}

void APlayerInputComponent::Unk7F0BC4B0()
{
    if (m_iUnk4C == 1) {
        m_iUnk60 = 1;
        m_iUnk4C = 0;
    }
    if (m_iUnk50 == 1) {
        m_iUnk58 = 1;
        m_iUnk50 = 0;
    }
    if (m_iUnk48 == 1) {
        ((APlayerEntity *)m_pUnk0C)->Unk7F09D14C();
        m_iUnk48 = 0;
    }
    if (m_iUnk3C == 1) {
        APlayerEntity *pPlayer = (APlayerEntity *)m_pUnk0C;
        m_iUnk3C = 0;
        m_iUnk38 = 1;
        if (pPlayer != TNULL)
            pPlayer->Unk7F0A2DE0();
    }
}
