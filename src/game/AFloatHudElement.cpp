// Unit 0x7F018898-0x7F01C4FC: the floating score HUD elements.
// The classes are in include/game/AFloatHudElement.h.
#include <new>
#include "game/AFloatHudElement.h"
#include "game/ALoadingScreenState.h"
#include "game/TUnk80196100.h"
#include "game/TUnk7F015928.h"
#include "game/TUnk80195958.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "toshi/TGUIManager.h"
#include "toshi/TScheduler.h"
#include "game/ASSeqState.h"

// The 1.0f the score-text width function reads by address.
static const TFLOAT s_f_800466DC = 1.0f;
#include "game/ASSeqState.h"
#include "toshi/TMemory.h"

TUnk7F018898::TUnk7F018898(TUINT32 a_uiUnk)
    : AHudElement(2)
{
    // Not decompiled yet: the original is 0x9C bytes.
}

TUnk7F018898::~TUnk7F018898()
{
    if (m_oVector38.m_apItems != TNULL)
        TFree(m_oVector38.m_apItems);
    if (m_oVector24.m_apItems != TNULL)
        TFree(m_oVector24.m_apItems);
}

void TUnk7F018898::Unk7F018998(TUnk24 a_oRecord)
{
    *(TUnk24 *)&m_aUnk4C = a_oRecord;
}

TBOOL TUnk7F018898::OnAttach()
{
    // Not decompiled yet: the original is 0xCC bytes.
}

void TUnk7F018898::OnDetach()
{
    // Not decompiled yet: the original is 0x3F8 bytes.
}

TBOOL TUnk7F018898::Show()
{
    // Not decompiled yet: the original is 0x138 bytes.
}

void TUnk7F018898::Hide()
{
    Unk7F0181B0(0);
    m_bCurrentlyVisible = TFALSE;
}

void TUnk7F018898::Update(TFLOAT a_fDeltaTime)
{
}

void *TUnk7F018898::Unk7F019BCC()
{
    return (void *)(TUINT)m_iUnk18;
}

void TUnk7F018898::Unk7F019540(TINT a_iIndex)
{
    // Not decompiled yet: the original is 0xD0 bytes.
}

void TUnk7F018898::Unk7F0199BC(TINT a_iIndex)
{
    // Not decompiled yet: the original is 0x1B4 bytes.
}

void TUnk7F018898::Unk7F0192B0(const TCHAR *a_szName, TINT a_iX, TINT a_iY)
{
    // Not decompiled yet: the original is 0x290 bytes.
}

void TUnk7F018898::Unk7F019610(const TWCHAR *a_wszText, const TCHAR *a_szFont, TINT a_iX, TINT a_iY,
                                TINT a_iZ, TINT a_iW)
{
    // Not decompiled yet: the original is 0x3AC bytes.
}

void TUnk7F018898::Unk7F0181B0(TINT a_iUnk)
{
    // Not decompiled yet: the original is 0x268 bytes.
}

TUnk7F019BD4::TUnk7F019BD4(void *a_pUnk)
    : TUnk7F017890(a_pUnk)
{
    // Not decompiled yet: the original is 0x2CC bytes.
}

TUnk7F019BD4::~TUnk7F019BD4()
{
    // Not decompiled yet: the original is 0x30 bytes.
}

void TUnk7F019BD4::Unk7F019ED0(TINT a_iIndex)
{
    // Not decompiled yet: the original is 0x50 bytes.
}

void TUnk7F019BD4::Update(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x1F8 bytes.
}

void TUnk7F019BD4::Unk7F01A118()
{
    if (m_iUnkD0 == 1)
        m_iUnkD0 = 2;
}

void TUnk7F019BD4::Unk7F01A130()
{
    if (m_iUnkD0 == 2)
        m_iUnkD0 = 3;
}

void TUnk7F019BD4::Unk7F01A148(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x58 bytes.
}

TUnk801959B8::TUnk801959B8()
    : AHudElement(0x100)
{
    // Not decompiled yet: the original is 0xD4 bytes.
}

TUnk801959B8::~TUnk801959B8()
{
}

TBOOL TUnk801959B8::OnAttach()
{
    // Not decompiled yet: the original is 0x3D8 bytes.
}

void TUnk801959B8::Unk7F01A8DC(TINT a_iValue)
{
    // Not decompiled yet: the original is 0x15C bytes.
}

void TUnk801959B8::Unk7F01AA38(TINT a_iValue)
{
    // Not decompiled yet: the original is 0xDC bytes.
}

TBOOL TUnk801959B8::Show()
{
    Unk7F01A8DC(1);
    TUnk7F015928::ms_pSingleton->m_iUnk8 = 1;
    if (m_iUnkF0 == 1)
        Unk7F01AA38(1);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void TUnk801959B8::Hide()
{
    Unk7F01A8DC(0);
    TUnk7F015928::ms_pSingleton->m_iUnk8 = 0;
    TUnk80195958::ms_pSingleton->m_HUDParams.SetFlags(TUnk80195958::ms_pSingleton->m_HUDParams.m_uiFlags & 0xFFFFFEFF);
    if (m_pUnk24 != TNULL) {
        TINT iSaved = m_iUnkF0;
        Unk7F01AA38(0);
        m_iUnkF0 = iSaved;
    }
    m_bCurrentlyVisible = TFALSE;
}

void TUnk801959B8::Unk7F01AB14(TINT a_iValue)
{
    // Not decompiled yet: the original is 0x5C bytes.
}

void TUnk801959B8::Unk7F01AB70(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x228 bytes.
}

void TUnk801959B8::Unk7F01AD98(void *a_pText)
{
    // Not decompiled yet: the original is 0x80 bytes.
}

void TUnk801959B8::Update(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0xD0 bytes.
}

void TUnk801959B8::Unk7F01AEE8()
{
    // Not decompiled yet: the original is 0x1A8 bytes.
}

void TUnk801959B8::Unk7F01B0E8(TFLOAT &a_rfX, TFLOAT &a_rfY)
{
    TFLOAT fX1, fY1, fX2, fY2;
    ((TUnk7F2AE940 *)m_pUnk28)->GetDimensions(fX1, fY1);
    ((TUnk7F2AE940 *)m_pUnk20)->GetDimensions(fX2, fY2);
    a_rfX = fX1 + fX2 + 4.0f;
    a_rfY = fY2;
}

void TUnk801959B8::Unk7F01B090()
{
    // Not decompiled yet: the original is 0x58 bytes.
}

void TUnk801959B8::OnDetach()
{
    // Not decompiled yet: the original is 0x190 bytes.
}

TUnk7F01B184::TUnk7F01B184(ANTWorldEntity *a_pOwner)
    : TUnk7F016E88(a_pOwner)
{
    // Not decompiled yet: the original is 0x1E4 bytes.
}

TUnk7F01B184::~TUnk7F01B184()
{
}

TUnk7F01B398::TUnk7F01B398(ANTWorldEntity *a_pOwner)
    : TUnk7F016E88(a_pOwner)
{
    // Not decompiled yet: the original is 0x1E4 bytes.
}

TUnk7F01B398::~TUnk7F01B398()
{
}

AFloatHudElement::AFloatHudElement()
    : AHudElement(0x10)
{
    // Not decompiled yet: the original is 0xE0 bytes.
}

AFloatHudElement::~AFloatHudElement()
{
    // Not decompiled yet: the original is 0x184 bytes.
}

TBOOL AFloatHudElement::OnAttach()
{
    // Not decompiled yet: the original is 0x228 bytes.
}

void AFloatHudElement::OnDetach() {}

TBOOL AFloatHudElement::Show()
{
    m_oListener.Connect(&((TUnk801956D8 *)TUnk801956D8::ms_pSingleton)->m_pUnk4->m_oUnkC0,
                        this, Unk7F01BC78, 0);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void AFloatHudElement::Hide()
{
    m_oListener.Disconnect();
    m_bCurrentlyVisible = TFALSE;
}

void AFloatHudElement::Reset()
{
    Unk7F01BB5C();
}

TBOOL AFloatHudElement::Unk7F01BC78(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return ((AFloatHudElement *)a_pCaller)->Unk7F01BC98(a_pOwner, a_pData);
}

void AFloatHudElement::Unk7F01BB5C()
{
    // Not decompiled yet: the original is 0x11C bytes.
}

TBOOL AFloatHudElement::Unk7F01BC98(void *a_pOwner, void *a_pData)
{
    // Not decompiled yet: the original is 0x178 bytes.
}

void AFloatHudElement::Unk7F01BE10()
{
    // Not decompiled yet: the original is 0x5FC bytes.
}

// TUnk7F01C4FC's function at 0x7F019B70 (its class is declared in
// game/ALetterBoxHudElement.h, with the label).
TBOOL TUnk7F01C4FC::Unk7F019B70()
{
    // Not decompiled yet: the original is 0x5C bytes.
}

TDEFINE_CLASS(AFloatHudElement, AHudElement, 0x10000, 4);
