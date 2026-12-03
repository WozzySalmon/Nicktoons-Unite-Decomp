// Unit 0x7F21B410-0x7F21BEE4: the location icon.


#include <new>
#include "toshi/TMemory.h"
#include "game/ALoadingScreenState.h"
#include "game/AWeaponUpgradeState.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk7F21B410.h"
#include "game/TUnk7F21863C.h"
#include "game/TUnk7F219FDC.h"
#include "game/ASoundManager.h"
#include "game/AInputMapManager.h"
#include "game/TUnk801956C0.h"
#include "toshi/TStringManager.h"
#include "toshi/TString8.h"
#include "game/AParticle.h"
#include "game/AAnimationBreakpointParticles.h"
#include "game/TUnk7F218C84.h"


// ---- TUnk7F21B410: the location icon ----

TUnk7F21B410::TUnk7F21B410(ANTWorldEntity *a_pOwner, const TCHAR *a_szName)
{
    TINT iZero = 0;
    m_pOwner = a_pOwner;
    m_iUnk6C = iZero;
    m_fUnk64 = 1.0f;
    m_fUnk68 = 0.1f;
    m_uiUnk44 = 1;

    m_pFrame = new TUnk7F2AE338();
    m_pFrame->Unk7F2AE3F0(4);
    TUnk7F2AECAC *pFrameEntry = Unk7F2AECAC("LocationIcon");
    m_pFrame->m_pUnk4C = pFrameEntry->m_pUnk18;
    m_pFrame->m_uiFlags &= ~1u;
    AddChildTail(m_pFrame);
    TFLOAT *pUV = m_pFrame->m_pFloats58;
    pUV[0] = pFrameEntry->m_fUnk1C;
    pUV[1] = pFrameEntry->m_fUnk20;
    pUV[2] = pFrameEntry->m_fUnk24;
    pUV[3] = pFrameEntry->m_fUnk28;
    pUV[4] = pFrameEntry->m_fUnk34;
    pUV[5] = pFrameEntry->m_fUnk38;
    pUV[7] = pFrameEntry->m_fUnk30;
    pUV[6] = pFrameEntry->m_fUnk2C;

    TUnk7F2AECAC *pEntry = Unk7F2AECAC(a_szName);
    m_fUnk54 = (TFLOAT)(pEntry->m_iUnk10 - pEntry->m_iUnk08) * 0.6f;
    m_fUnk58 = (TFLOAT)(pEntry->m_iUnk14 - pEntry->m_iUnk0C) * 0.6f;
    m_pIcon = new TUnk7F2AE5C0();
    m_pIcon->Unk7F2AE640(m_fUnk54, m_fUnk58);
    Unk7F2AE710(m_pIcon, pEntry);
    AddChildTail(m_pIcon);

    TVector2 vSize(30.0f, 50.0f);
    m_fUnk60 = vSize.y;
    Unk7F2AC9D8(vSize.y, vSize.y);
    m_iUnk2C = iZero;
    m_iUnk30 = 4;
    Unk7F21B710(0.0f);
    TUnk801956D8::ms_pSingleton->GetRootElement()->AddChildTail(this);
    m_uiFlags &= ~1u;
}

TUnk7F21B410::~TUnk7F21B410()
{
    m_pFrame->RemoveFromParent();
    delete m_pFrame;
    m_pIcon->RemoveFromParent();
    delete m_pIcon;
    RemoveFromParent();
}

void TUnk7F21B410::Render()
{
    TUnkGUIElement::Render();
}

void TUnk7F21B410::Unk7F21BED8(TINT a_iUnk)
{
    m_pFrame->m_iUnk3C = a_iUnk;
}
