// Unit 0x7F20B0CC-0x7F20B2E8: TUnk7F20B0CC.
#include <new>
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk7F202744.h"
#include "game/TUnk7F2029D8.h"
#include "game/TUnk7F219FDC.h"
#include "game/TUnk7F20E260.h"
#include "game/TUnk7F20E4B0.h"
#include "game/TUnk7F203F38.h"
#include "game/TUnk7F204B5C.h"
#include "game/TUnk7F204C60.h"
#include "game/TUnk7F20A894.h"
#include "game/TUnk7F20B2E8.h"
#include "game/TUnk7F20C4B8.h"
#include "game/TUnk7F20B0CC.h"
#include "game/TUnk7F20CD9C.h"
#include "game/TUnk7F204E20.h"
#include "game/TUnk7F20E668.h"
#include "game/TUnk7F203B2C.h"
#include "game/TUnk7F20EFA4.h"
#include "game/TUnk7F2034D0.h"
#include "game/TUnk7F20BF94.h"
#include "game/ARandom.h"
#include "game/TUnk7F21171C.h"
#include "game/TUnk7F2132F0.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195C40.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/TUnk8019565C.h"
#include "game/T2GUIPolygon.h"
#include "game/TUnk7F215A70.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/TUnk801956C0.h"
#include "toshi/T2Locale.h"
#include "game/TUnk80195DE0.h"
#include "game/APlayerEntity.h"
#include "game/TUnk80195D1C.h"
#include "game/TUnk7F20D7D0.h"
#include "game/TUnk80195D0C.h"
#include "toshi/PPropertyReader.h"
#include "game/TUnk7F21A4EC.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/A2GUIRenderer.h"

// The camera HUD element at a player's 0x310 (class in game/ACamera.h, which
// this unit cannot include): its energy and second bars.
TINT Unk7F01D5C8(TINT a_pHud) __asm__("Unk7F01D5C8__12TUnk7F01D234");

// The camera HUD element at the player's 0x310 (class in game/ACamera.h, which
// this unit cannot include): flashes it.
void StartFades(TINT a_pHud) __asm__("StartFades__12TUnk7F01D234");

void SetFadesRunning(TINT a_pHud, TINT a_iFlag) __asm__("SetFadesRunning__12TUnk7F01D234i");

TINT Unk7F01D5D4(TINT a_pHud) __asm__("Unk7F01D5D4__12TUnk7F01D234");

// ---- TUnk7F20B0CC: another character's icon ----

TUnk7F20B0CC::TUnk7F20B0CC(ANTCharEntity *a_pOwner, const TCHAR *a_szName, TINT a_iIndex)
    : TUnk7F203F38((TINT)a_pOwner, a_szName)
{
    m_pOwner = (APlayerEntity *)a_pOwner;
    m_iIndex = a_iIndex;
}

TUnk7F20B0CC::~TUnk7F20B0CC()
{
}

void TUnk7F20B0CC::Tick(TFLOAT a_fDeltaTime)
{
    if (m_pOwner) {
        SetFraction(m_iIndex, (TFLOAT)m_pOwner->m_iUnk2E4 / (TFLOAT)m_pOwner->m_iUnk2E0);
        TFLOAT fEnergy = (TFLOAT)m_pOwner->m_iUnk2E4;
        TFLOAT fMax = (TFLOAT)m_pOwner->m_iUnk2E0;
        TBOOL bBelowHalf = fEnergy < fMax * 0.5f;
        TBOOL bBelowQuarter = fEnergy < fMax * 0.25f;
        if (m_iUnkD8 == 1) {
            if (bBelowHalf == TTRUE) {
                StartFades(m_pOwner->m_iUnk310);
                SetFadesRunning(m_pOwner->m_iUnk310, 1);
                m_iUnkD8 = 0;
            }
        } else if (bBelowHalf == TFALSE) {
            m_iUnkD8 = 1;
        }
        if (m_iUnkD4 == 1) {
            if (bBelowQuarter == TTRUE) {
                StartFades(m_pOwner->m_iUnk310);
                SetFadesRunning(m_pOwner->m_iUnk310, 1);
                m_iUnkD4 = 0;
            }
        } else if (bBelowQuarter == TFALSE) {
            m_iUnkD4 = 1;
        }
        TUnk7F203F38::Tick(a_fDeltaTime);
    }
}
