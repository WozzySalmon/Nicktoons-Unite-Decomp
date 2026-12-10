// Unit 0x7F20D7D0-0x7F20DA24: TUnk7F20D7D0.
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
#include "game/TUnk7F2AE338.h"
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
#include "game/TUnk7F038FFC.h"

// ---- TUnk7F20D7D0: a two-choice prompt box ----

TUnk7F20D7D0::~TUnk7F20D7D0()
{
    if (m_pUnk60) {
        m_pUnk60->RemoveFromParent();
        delete m_pUnk60;
        m_pUnk60 = TNULL;
    }
    if (m_pUnk5C) {
        m_pUnk5C->RemoveFromParent();
        delete m_pUnk5C;
        m_pUnk5C = TNULL;
    }
    m_pUnk58->RemoveFromParent();
    delete m_pUnk58;
    m_pUnk54->RemoveFromParent();
    delete m_pUnk54;
}

void TUnk7F20D7D0::Unk13()
{
    TFLOAT fWidth, fHeight;
    GetDimensions(fWidth, fHeight);
    m_pUnk54->SetDimensions(fWidth, fHeight);
    TFLOAT fBorderWidth, fBorderHeight;
    m_pUnk54->Unk7F21AF44(fBorderWidth, fBorderHeight);
    fWidth -= fBorderWidth * 2.0f;
    m_pUnk58->SetLayoutWidth(fWidth);
}

void TUnk7F20D7D0::Tick(TFLOAT a_fDeltaTime)
{
}

TBOOL TUnk7F20D7D0::Unk12(TINT a_iKey)
{
    if (m_iUnk4C == 1 && m_iUnk50 == 0) {
        if (m_iUnk64 == a_iKey) {
            m_iUnk50 = 2;
            return TTRUE;
        }
        if (m_iUnk68 == a_iKey) {
            m_iUnk50 = 1;
            return TTRUE;
        }
        return TFALSE;
    }
    return TFALSE;
}

TINT TUnk7F20D7D0::Unk14()
{
    return m_iUnk50;
}
