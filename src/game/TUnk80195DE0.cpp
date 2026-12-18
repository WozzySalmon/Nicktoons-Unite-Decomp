// Unit 0x7F205A24-0x7F20A894: TUnk80195DE0.
#include <new>
#include "game/TUnk7F20EFA4.h"
#include "toshi/TSkeleton.h"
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

// ---- TUnk7F20DA24: the base of the animated front-end elements ----

// Steps a colour towards a target by a_fStep (alpha too when a_iAlpha is 1);
// TTRUE when it is there. Compares two colours.
extern const TFLOAT g_fMaxFloat __asm__("lbl_801984EC");

// The camera HUD element at a player's 0x310 (class in game/ACamera.h, which
// this unit cannot include): its energy and second bars.
TINT Unk7F01D5C8(TINT a_pHud) __asm__("Unk7F01D5C8__12TUnk7F01D234");

// The camera HUD element at the player's 0x310 (class in game/ACamera.h, which
// this unit cannot include): flashes it.
void Unk7F01D4EC(TINT a_pHud) __asm__("Unk7F01D4EC__12TUnk7F01D234");

void Unk7F01D518(TINT a_pHud, TINT a_iFlag) __asm__("Unk7F01D518__12TUnk7F01D234i");

TINT Unk7F01D5D4(TINT a_pHud) __asm__("Unk7F01D5D4__12TUnk7F01D234");

// AFlyThroughState's class (its header defines classes this unit has too).
extern TClass g_oFlyThroughStateClass __asm__("_16AFlyThroughState.ms_oClass");

// ---- TUnk80195DE0: the in-game HUD's manager ----

TUnk80195DE0::TUnk80195DE0()
    : m_oUnk04(10, 0), m_oUnk14(10, 0)
{
    m_aiUnk30[0] = 0;
    m_aiUnk30[1] = 0;
    m_aiUnk30[2] = 0;
    m_aiUnk30[3] = 0;
    m_fUnk2C = 0.0f;
    m_pUnk24 = TNULL;
    m_pUnk28 = TNULL;

    TUnkGUIElement *pRoot = AGUISystem::GetSingleton()->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);

    m_pUnk24 = new TUnkGUIElement();
    m_pUnk24->SetDimensions(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk13C, TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk140);
    m_pUnk24->SetAttachment(6, 6);
    m_pUnk24->m_uiUnk44 = 1;
    pRoot->AddChildTail(m_pUnk24);

    m_pUnk28 = new TUnkGUIElement();
    m_pUnk28->SetDimensions(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk21C, TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk220);
    m_pUnk28->SetAttachment(2, 2);
    m_pUnk28->m_uiUnk44 = 1;
    pRoot->AddChildTail(m_pUnk28);

    Unk7F205DE8();
    Unk7F208C7C();
    Unk7F20A01C(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk138);
    Unk7F20A088(TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk144, TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk148);
}

TUnk80195DE0::~TUnk80195DE0()
{
    m_oUnk04.FreeData();
    m_oUnk14.FreeData();
    if (m_pUnk24) {
        m_pUnk24->RemoveFromParent();
        if (m_pUnk24)
            delete m_pUnk24;
        m_pUnk24 = TNULL;
    }
    if (m_pUnk28) {
        m_pUnk28->RemoveFromParent();
        if (m_pUnk28)
            delete m_pUnk28;
        m_pUnk28 = TNULL;
    }
}

// Fills the table of the power-up icons' texture section names. One item
// variable set member by member before each push (its stores go straight
// to the stack slot; a constructed temporary stores through its address).
void TUnk80195DE0::Unk7F205DE8()
{
    TUnk80195DE0Icon oIcon;
    oIcon.m_iKey = 0;
    oIcon.m_szName = "GhostPunch";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 1;
    oIcon.m_szName = "OverShadow";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 2;
    oIcon.m_szName = "GhostThingy";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 3;
    oIcon.m_szName = "GhostWail";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 4;
    oIcon.m_szName = "BubbleBomb";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 5;
    oIcon.m_szName = "Soak";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 6;
    oIcon.m_szName = "DoodleBob";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 7;
    oIcon.m_szName = "KarateIcon";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 8;
    oIcon.m_szName = "VortexBlower";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 9;
    oIcon.m_szName = "ShrinkAScope";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 10;
    oIcon.m_szName = "FlareGun";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 11;
    oIcon.m_szName = "Helmet";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 12;
    oIcon.m_szName = "PocketPoofer";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 13;
    oIcon.m_szName = "Remedy";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 14;
    oIcon.m_szName = "CleftBoyWonder";
    m_oUnk04.Push(oIcon);
    oIcon.m_iKey = 15;
    oIcon.m_szName = "FreezeRay";
    m_oUnk04.Push(oIcon);
}

// Fills the table of the characters' names and their "bad" variants (here
// the names are set before the key, as the original stores them).
void TUnk80195DE0::Unk7F208C7C()
{
    TUnk80195DE0Icon2 oItem;
    oItem.m_oNames = TUnk80195DE0Names("Jimmy", "JimmyBad");
    oItem.m_iKey = 0;
    m_oUnk14.Push(oItem);
    oItem.m_oNames = TUnk80195DE0Names("Timmy", "TimmyBad");
    oItem.m_iKey = 1;
    m_oUnk14.Push(oItem);
    oItem.m_oNames = TUnk80195DE0Names("Danny", "DannyBad");
    oItem.m_iKey = 3;
    m_oUnk14.Push(oItem);
    oItem.m_oNames = TUnk80195DE0Names("Bob", "BobBad");
    oItem.m_iKey = 2;
    m_oUnk14.Push(oItem);
}

// The three lookups have the original's instructions, but its stack slots
// put the key after the two iterators (itEnd 0x8, it 0x10, key 0x18) while
// keeping the key's address in a register; a key temporary in the Find call
// gets that slot but is read straight from the stack, and the scan's compare
// operands are swapped (writing them the other way round adds a register).
TUnk7F2AECAC *TUnk80195DE0::Unk7F20992C(TINT a_iKey)
{
    TUnk80195DE0Icon oKey;
    oKey.m_iKey = a_iKey;
    TUnk80195DE0Table<TUnk80195DE0Icon>::Iterator itEnd = m_oUnk04.End();
    TUnk80195DE0Table<TUnk80195DE0Icon>::Iterator it = m_oUnk04.Find(oKey);
    TUnk7F2AECAC *pSection = TNULL;
    if (itEnd.Index() != it.Index())
        pSection = T2GUITextureSectionManager::GetTextureSection(it->m_szName);
    return pSection;
}

TUnk7F2AECAC *TUnk80195DE0::Unk7F209A9C(TINT a_iKey)
{
    TUnk80195DE0Icon2 oKey;
    oKey.m_iKey = a_iKey;
    TUnk80195DE0Table<TUnk80195DE0Icon2>::Iterator itEnd = m_oUnk14.End();
    TUnk80195DE0Table<TUnk80195DE0Icon2>::Iterator it = m_oUnk14.Find(oKey);
    TUnk7F2AECAC *pSection = TNULL;
    if (itEnd.Index() != it.Index())
        pSection = T2GUITextureSectionManager::GetTextureSection(it->m_oNames.m_szName);
    return pSection;
}

TUnk7F2AECAC *TUnk80195DE0::Unk7F209C0C(TINT a_iKey)
{
    TUnk80195DE0Icon2 oKey;
    oKey.m_iKey = a_iKey;
    TUnk80195DE0Table<TUnk80195DE0Icon2>::Iterator itEnd = m_oUnk14.End();
    TUnk80195DE0Table<TUnk80195DE0Icon2>::Iterator it = m_oUnk14.Find(oKey);
    TUnk7F2AECAC *pSection = TNULL;
    if (itEnd.Index() != it.Index())
        pSection = T2GUITextureSectionManager::GetTextureSection(it->m_oNames.m_szName2);
    return pSection;
}

// ---- TUnk7F21171C: a menu entry with a text ----

// The colour's parts, 0 to 1 (each divided by the int 255, converted at run
// time).
void TUnkGUIElement::GetColour(TFLOAT *a_pfR, TFLOAT *a_pfG, TFLOAT *a_pfB, TFLOAT *a_pfA)
{
    TUINT32 uiColour = m_iUnk3C;
    TINT iMax = 0xFF;
    *a_pfR = (TFLOAT)(TINT)(uiColour >> 24) / (TFLOAT)iMax;
    *a_pfG = (TFLOAT)(TINT)((uiColour >> 16) & 0xFF) / (TFLOAT)iMax;
    *a_pfB = (TFLOAT)(TINT)((uiColour >> 8) & 0xFF) / (TFLOAT)iMax;
    *a_pfA = (TFLOAT)(TINT)(uiColour & 0xFF) / (TFLOAT)iMax;
}

void TUnkGUIElement::SetAlpha(TFLOAT a_fAlpha)
{
    TFLOAT fR, fG, fB, fA;
    GetColour(&fR, &fG, &fB, &fA);
    m_iUnk3C = Unk7F211480Colour(fR, fG, fB, a_fAlpha);
}

TFLOAT TUnkGUIElement::GetAlpha()
{
    TFLOAT fR, fG, fB, fA;
    GetColour(&fR, &fG, &fB, &fA);
    return fA;
}

void TUnkGUIElement::SetRGB(TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB)
{
    TFLOAT fR, fG, fB, fA;
    GetColour(&fR, &fG, &fB, &fA);
    m_iUnk3C = Unk7F211480Colour(a_fR, a_fG, a_fB, fA);
}

void TUnk80195DE0::Unk7F20A01C(TFLOAT a_fScale)
{
    m_pUnk24->m_oTransform.Scale(a_fScale, a_fScale);
}

void TUnk80195DE0::Unk7F20A088(TFLOAT a_fX, TFLOAT a_fY)
{
    m_pUnk24->m_oTransform.SetTranslation(a_fX, a_fY);
}

// Moves a colour's parts towards a target's by a_fStep (alpha too when
// a_iAlpha is 1) into *a_puiOut; TTRUE once it is the target.
TINT Unk7F20A09C(TUINT32 a_uiColour, TUINT32 a_uiTarget, TUINT32 *a_puiOut, TINT a_iAlpha, TFLOAT a_fStep)
{
    TINT iMax = 0xFF;
    TFLOAT fR = (TFLOAT)(TINT)(a_uiColour >> 24) / (TFLOAT)iMax;
    TFLOAT fG = (TFLOAT)(TINT)((a_uiColour >> 16) & 0xFF) / (TFLOAT)iMax;
    TFLOAT fB = (TFLOAT)(TINT)((a_uiColour >> 8) & 0xFF) / (TFLOAT)iMax;
    TFLOAT fA = (TFLOAT)(TINT)(a_uiColour & 0xFF) / (TFLOAT)iMax;
    TFLOAT fTargetR = (TFLOAT)(TINT)(a_uiTarget >> 24) / (TFLOAT)iMax;
    TFLOAT fTargetG = (TFLOAT)(TINT)((a_uiTarget >> 16) & 0xFF) / (TFLOAT)iMax;
    TFLOAT fTargetB = (TFLOAT)(TINT)((a_uiTarget >> 8) & 0xFF) / (TFLOAT)iMax;
    TFLOAT fTargetA = (TFLOAT)(TINT)(a_uiTarget & 0xFF) / (TFLOAT)iMax;
    if (!(fR <= fTargetR)) {
        fR -= a_fStep;
        TMath::Clip(fR, fTargetR, g_fMaxFloat);
    } else {
        fR += a_fStep;
        TMath::Clip(fR, 0.0f, fTargetR);
    }
    if (!(fG <= fTargetG)) {
        fG -= a_fStep;
        TMath::Clip(fG, fTargetG, g_fMaxFloat);
    } else {
        fG += a_fStep;
        TMath::Clip(fG, 0.0f, fTargetG);
    }
    if (!(fB <= fTargetB)) {
        fB -= a_fStep;
        TMath::Clip(fB, fTargetB, g_fMaxFloat);
    } else {
        fB += a_fStep;
        TMath::Clip(fB, 0.0f, fTargetB);
    }
    if (a_iAlpha == 1) {
        if (!(fA <= fTargetA)) {
            fA -= a_fStep;
            TMath::Clip(fA, fTargetA, g_fMaxFloat);
        } else {
            fA += a_fStep;
            TMath::Clip(fA, 0.0f, fTargetA);
        }
    }
    TUINT32 uiColour = Unk7F211480Colour(fR, fG, fB, fA);
    *a_puiOut = uiColour;
    if (a_iAlpha == 1) {
        if (uiColour == a_uiTarget)
            return TTRUE;
    } else if (fR == fTargetR && fG == fTargetG && fB == fTargetB) {
        return TTRUE;
    }
    return TFALSE;
}

// TTRUE if the two colours are the same (with a_iAlpha 1, alpha too).
TINT Unk7F20A424(TUINT32 a_uiColour1, TUINT32 a_uiColour2, TINT a_iAlpha)
{
    if (a_iAlpha == 1)
        return a_uiColour1 == a_uiColour2;
    TUINT8 uiR1 = a_uiColour1 >> 24;
    TUINT8 uiG1 = a_uiColour1 >> 16;
    TUINT8 uiB1 = a_uiColour1 >> 8;
    TUINT8 uiR2 = a_uiColour2 >> 24;
    TUINT8 uiG2 = a_uiColour2 >> 16;
    TUINT8 uiB2 = a_uiColour2 >> 8;
    return uiR1 == uiR2 && uiG1 == uiG2 && uiB1 == uiB2;
}

// A stripped function's int-to-float constant comes before Unk7F20A47C's.
static TSTRIPPED TFLOAT TUnk80195DE0_StrippedToFloat(TINT a_iValue) { return (TFLOAT)a_iValue; }

// Player a_iPlayer's name (texts 0x178 to 0x17B; TS16_LITERAL("") for another number).
const TWCHAR *Unk7F20A47C(TINT a_iPlayer)
{
    const TWCHAR *wszName = TS16_LITERAL("");
    switch (a_iPlayer) {
    case 0:
        wszName = T2Locale::ms_pSingleton->GetString(0x178);
        break;
    case 1:
        wszName = T2Locale::ms_pSingleton->GetString(0x179);
        break;
    case 2:
        wszName = T2Locale::ms_pSingleton->GetString(0x17A);
        break;
    case 3:
        wszName = T2Locale::ms_pSingleton->GetString(0x17B);
        break;
    }
    return wszName;
}

// Another text of each player (texts 0x127 to 0x12A; TS16_LITERAL("") for another number).
const TWCHAR *Unk7F20A504(TINT a_iPlayer)
{
    const TWCHAR *wszText = TS16_LITERAL("");
    switch (a_iPlayer) {
    case 0:
        wszText = T2Locale::ms_pSingleton->GetString(0x127);
        break;
    case 1:
        wszText = T2Locale::ms_pSingleton->GetString(0x128);
        break;
    case 2:
        wszText = T2Locale::ms_pSingleton->GetString(0x129);
        break;
    case 3:
        wszText = T2Locale::ms_pSingleton->GetString(0x12A);
        break;
    }
    return wszText;
}

// Starts or stops each player's energy bar flashing (below huddata block 0's
// 0x218 share of the maximum, or dead), and every 0x224 seconds flashes the
// bars that are on.
void TUnk80195DE0::Update(TFLOAT a_fDeltaTime)
{
    TUnk7F20E260 *pPicture;
    if (TUnk80195D14::IsSingletonCreated()) {
        for (TUINT i = 0; i <= 3; i++) {
            APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
            if (pPlayer->m_iUnk310) {
                TUnk7F20CD9C *pBar = (TUnk7F20CD9C *)Unk7F01D5C8(pPlayer->m_iUnk310);
                pPicture = pBar->m_pUnkB4;
                if (!((TFLOAT)pPlayer->m_iUnk180 >= (TFLOAT)pPlayer->m_iUnk17C * TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk218)) {
                    if (pPicture->m_iUnk4C == 0) {
                        m_aiUnk30[i] = 1;
                        pBar->Unk7F20D6DC(1);
                    }
                } else {
                    m_aiUnk30[i] = 0;
                    pBar->Unk7F20D6DC(0);
                    pBar->Unk7F20D260(0);
                }
                if (pPlayer->Unk7F084688() == 1) {
                    pBar->Unk7F20D260(1);
                    m_aiUnk30[i] = 0;
                }
            }
        }
        if (!(m_fUnk2C <= 0.0f)) {
            m_fUnk2C -= a_fDeltaTime;
        } else {
            m_fUnk2C = TUnk8019565C::ms_pSingleton->m_pUnk00->m_fUnk224;
            for (TINT i = 0; i <= 3; i++) {
                APlayerEntity *pPlayer = TUnk80195D14::ms_pSingleton->GetPlayer(i);
                if (pPlayer->m_iUnk310) {
                    pPicture = ((TUnk7F20CD9C *)Unk7F01D5C8(pPlayer->m_iUnk310))->m_pUnkB4;
                    TUnk7F20E260 *pPicture2 = ((TUnk7F20CD9C *)Unk7F01D5D4(pPlayer->m_iUnk310))->m_pUnkB8;
                    if (m_aiUnk30[i] == 1) {
                        pPicture->Unk7F20DC08(1, 0);
                        pPicture2->Unk7F20DC08(1, 0);
                    } else {
                        pPicture->Unk7F20DC08(0, 0);
                        pPicture2->Unk7F20DC08(0, 0);
                    }
                }
            }
        }
    }
}

// TTRUE while a fly-through plays (the pushed state, else the current one).
TBOOL TUnk80195DE0::Unk7F20A7EC()
{
    TUnk7F0115C4 *pStates = TUnk7F0115C4::ms_pSingleton;
    if (pStates->m_pCurrentState) {
        if (pStates->m_pCurrentState->IsA(&g_oFlyThroughStateClass) == TTRUE)
            return TTRUE;
    } else if (pStates->GetCurrentState()->IsA(&g_oFlyThroughStateClass) == TTRUE) {
        return TTRUE;
    }
    return TFALSE;
}
