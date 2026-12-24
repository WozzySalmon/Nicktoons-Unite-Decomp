// Unit 0x7F20E260-0x7F20E4B0: TUnk7F20E260.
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

// ---- TUnk7F20E260: an animated picture ----

TUnk7F20E260::TUnk7F20E260()
{
}

TUnk7F20E260::~TUnk7F20E260()
{
}

void TUnk7F20E260::Tick(TFLOAT a_fDeltaTime)
{
    TUnk7F20DA24::Tick(a_fDeltaTime);
    m_oPicture.T2GUIElement::Tick(a_fDeltaTime);
}

void TUnk7F20E260::SetSize(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oPicture.Create(a_fWidth, a_fHeight);
}

void TUnk7F20E260::SetPicture(T2GUITextureSection *a_pMaterial)
{
    m_oPicture.SetMaterial(a_pMaterial);
}

void TUnk7F20E260::GetDimensions(TFLOAT &a_rfWidth, TFLOAT &a_rfHeight)
{
    m_oPicture.Unk7F2AC9C4(a_rfWidth, a_rfHeight);
}

void TUnk7F20E260::SetDimensions(TFLOAT a_fWidth, TFLOAT a_fHeight)
{
    m_oPicture.Unk7F2AC9D8(a_fWidth, a_fHeight);
    Unk7F2AC9D8(a_fWidth, a_fHeight);
}

void TUnk7F20E260::Render()
{
    m_oPicture.Render();
    T2GUIElement::Render();
}

void TUnk7F20E260::SetBaseColour(TUINT32 a_uiColour)
{
    m_oPicture.m_iUnk3C = a_uiColour;
    TUnk7F20DA24::SetBaseColour(a_uiColour);
}

TUINT32 TUnk7F20E260::GetBaseColour()
{
    return m_oPicture.m_iUnk3C;
}

void TUnk7F20E260::SetAnimatedAlpha(TFLOAT a_fAlpha)
{
    m_oPicture.SetAlpha(a_fAlpha);
}

TFLOAT TUnk7F20E260::GetAnimatedAlpha()
{
    return m_oPicture.GetAlpha();
}
