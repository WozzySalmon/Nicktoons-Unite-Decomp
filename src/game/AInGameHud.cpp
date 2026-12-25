// Unit 0x7F205A24-0x7F20A894: AInGameHud.
#include <new>
#include "game/AGUIMenu.h"
#include "toshi/TSkeleton.h"
#include "toshi/TMemory.h"
#include "toshi/TUtil.h"
#include "toshi/TColor.h"
#include "game/ALoadingScreenState.h"
#include "game/ACreditsLine.h"
#include "game/APlasmaBackground.h"
#include "game/AGUIFader.h"
#include "game/AGUIFadingPicture.h"
#include "game/AGUIFadingText.h"
#include "game/AHudIcon.h"
#include "game/AGUIMaterialPicture.h"
#include "game/AHudHealthIcon.h"
#include "game/AHudLivesCounter.h"
#include "game/AHudCharacterIcon.h"
#include "game/AHudPlayerIcon.h"
#include "game/AHudEnergyIcon.h"
#include "game/AHudWeaponIcon.h"
#include "game/ACharacterHud.h"
#include "game/AHudCountIcon.h"
#include "game/AButtonHint.h"
#include "game/AButtonHintRow.h"
#include "game/AHudPlayerIconRow.h"
#include "game/ARandom.h"
#include "game/AGUIMenuButton.h"
#include "game/AGUISpinEntry.h"
#include "toshi/TStringManager.h"
#include "game/AWeaponManager.h"
#include "game/AInputMapManager.h"
#include "game/AApplication.h"
#include "game/AGameState.h"
#include "game/ASoundManager.h"
#include "game/AHudData.h"
#include "game/T2GUIPolygon.h"
#include "game/AMessageBoxHudElement.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/ANickToonsWorldState.h"
#include "game/AAINetworkCreationState.h"
#include "toshi/TMath.h"
#include "toshi/TVector2.h"
#include "game/AMenuFont.h"
#include "toshi/T2Locale.h"
#include "game/AInGameHud.h"
#include "game/APlayerEntity.h"
#include "game/ATokenManager.h"
#include "game/AGUIQuestionBox.h"
#include "game/ALivesManager.h"
#include "toshi/PPropertyReader.h"
#include "game/AGUIFrame.h"
#include "game/AGUISystem.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TInputDeviceMouse.h"
#include "toshi/TInputInterface.h"
#include "toshi/T2GUITransform.h"
#include "game/A2GUIRenderer.h"
#include "game/AGameStateController.h"

// ---- AGUIFader: the base of the animated front-end elements ----

// Steps a colour towards a target by a_fStep (alpha too when a_iAlpha is 1);
// TTRUE when it is there. Compares two colours.
extern const TFLOAT g_fMaxFloat;

// The camera HUD element at a player's 0x310 (class in game/ACamera.h, which
// this unit cannot include): its energy and second bars.
TINT GetHudWeaponIcon(TINT a_pHud) __asm__("GetWeaponIcon__20ACharacterHudElement");

// The camera HUD element at the player's 0x310 (class in game/ACamera.h, which
// this unit cannot include): flashes it.
void StartFades(TINT a_pHud) __asm__("StartFades__20ACharacterHudElement");

void SetFadesRunning(TINT a_pHud, TINT a_iFlag) __asm__("SetFadesRunning__20ACharacterHudElementi");

TINT GetHudHealthIcon(TINT a_pHud) __asm__("GetHealthIcon__20ACharacterHudElement");

// AFlyThroughState's class (its header defines classes this unit has too).
extern TClass g_oFlyThroughStateClass __asm__("_16AFlyThroughState.ms_oClass");

// ---- AInGameHud: the in-game HUD's manager ----

AInGameHud::AInGameHud()
    : m_oIcons(10, 0), m_oCharacterIcons(10, 0)
{
    m_fFlashTime = 0.0f;
    m_pRoot = TNULL;
    m_pHudLayer = TNULL;
    m_aiEnergyFlashing[0] = 0;
    m_aiEnergyFlashing[1] = 0;
    m_aiEnergyFlashing[3] = 0;
    m_aiEnergyFlashing[2] = 0;

    T2GUIElement *pRoot = AGUISystem::GetSingleton()->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);

    m_pRoot = new T2GUIElement();
    m_pRoot->SetDimensions(AHudData::ms_pSingleton->m_pBars->m_fRootWidth, AHudData::ms_pSingleton->m_pBars->m_fRootHeight);
    m_pRoot->SetAttachment(6, 6);
    m_pRoot->m_uiVisibilityMask = 1;
    pRoot->AddChildTail(m_pRoot);

    m_pHudLayer = new T2GUIElement();
    m_pHudLayer->SetDimensions(AHudData::ms_pSingleton->m_pBars->m_fHudLayerWidth, AHudData::ms_pSingleton->m_pBars->m_fHudLayerHeight);
    m_pHudLayer->SetAttachment(2, 2);
    m_pHudLayer->m_uiVisibilityMask = 1;
    pRoot->AddChildTail(m_pHudLayer);

    InitWeaponIcons();
    InitCharacterIcons();
    ScaleRoot(AHudData::ms_pSingleton->m_pBars->m_fHudScale);
    MoveRoot(AHudData::ms_pSingleton->m_pBars->m_fRootX, AHudData::ms_pSingleton->m_pBars->m_fRootY);
}

AInGameHud::~AInGameHud()
{
    m_oIcons.FreeData();
    m_oCharacterIcons.FreeData();
    if (m_pRoot) {
        m_pRoot->RemoveFromParent();
        if (m_pRoot)
            delete m_pRoot;
        m_pRoot = TNULL;
    }
    if (m_pHudLayer) {
        m_pHudLayer->RemoveFromParent();
        if (m_pHudLayer)
            delete m_pHudLayer;
        m_pHudLayer = TNULL;
    }
}

// Fills the table of the power-up icons' texture section names.
void AInGameHud::InitWeaponIcons()
{
    m_oIcons.Add(0, "GhostPunch");
    m_oIcons.Add(1, "OverShadow");
    m_oIcons.Add(2, "GhostThingy");
    m_oIcons.Add(3, "GhostWail");
    m_oIcons.Add(4, "BubbleBomb");
    m_oIcons.Add(5, "Soak");
    m_oIcons.Add(6, "DoodleBob");
    m_oIcons.Add(7, "KarateIcon");
    m_oIcons.Add(8, "VortexBlower");
    m_oIcons.Add(9, "ShrinkAScope");
    m_oIcons.Add(10, "FlareGun");
    m_oIcons.Add(11, "Helmet");
    m_oIcons.Add(12, "PocketPoofer");
    m_oIcons.Add(13, "Remedy");
    m_oIcons.Add(14, "CleftBoyWonder");
    m_oIcons.Add(15, "FreezeRay");
}

// Fills the table of the characters' names and their "bad" variants (here
// the names are set before the key, as the original stores them).
void AInGameHud::InitCharacterIcons()
{
    m_oCharacterIcons.Add(0, ACharacterIconNames("Jimmy", "JimmyBad"));
    m_oCharacterIcons.Add(1, ACharacterIconNames("Timmy", "TimmyBad"));
    m_oCharacterIcons.Add(3, ACharacterIconNames("Danny", "DannyBad"));
    m_oCharacterIcons.Add(2, ACharacterIconNames("Bob", "BobBad"));
}

T2GUITextureSection *AInGameHud::GetWeaponIcon(TINT a_iKey)
{
    TUnk80195DE0Icons::Iterator itEnd = m_oIcons.End();
    TUnk80195DE0Icons::Iterator it = m_oIcons.FindKey(a_iKey);
    T2GUITextureSection *pSection = TNULL;
    if (itEnd.Index() != it.Index())
        pSection = T2GUITextureSectionManager::GetTextureSection(it->m_Value);
    return pSection;
}

T2GUITextureSection *AInGameHud::GetCharacterIcon(TINT a_iKey)
{
    TUnk80195DE0Icons2::Iterator itEnd = m_oCharacterIcons.End();
    TUnk80195DE0Icons2::Iterator it = m_oCharacterIcons.FindKey(a_iKey);
    T2GUITextureSection *pSection = TNULL;
    if (itEnd.Index() != it.Index())
        pSection = T2GUITextureSectionManager::GetTextureSection(it->m_Value.m_szName);
    return pSection;
}

T2GUITextureSection *AInGameHud::GetCharacterBadIcon(TINT a_iKey)
{
    TUnk80195DE0Icons2::Iterator itEnd = m_oCharacterIcons.End();
    TUnk80195DE0Icons2::Iterator it = m_oCharacterIcons.FindKey(a_iKey);
    T2GUITextureSection *pSection = TNULL;
    if (itEnd.Index() != it.Index())
        pSection = T2GUITextureSectionManager::GetTextureSection(it->m_Value.m_szName2);
    return pSection;
}

// ---- AGUIMenuButton: a menu entry with a text ----

// The colour's parts, 0 to 1 (each divided by the int 255, converted at run
// time).
void T2GUIElement::GetColour(TFLOAT *a_pfR, TFLOAT *a_pfG, TFLOAT *a_pfB, TFLOAT *a_pfA)
{
    TUINT32 uiColour = m_iColour;
    TINT iMax = 0xFF;
    *a_pfR = (TFLOAT)(TINT)(uiColour >> 24) / (TFLOAT)iMax;
    *a_pfG = (TFLOAT)(TINT)((uiColour >> 16) & 0xFF) / (TFLOAT)iMax;
    *a_pfB = (TFLOAT)(TINT)((uiColour >> 8) & 0xFF) / (TFLOAT)iMax;
    *a_pfA = (TFLOAT)(TINT)(uiColour & 0xFF) / (TFLOAT)iMax;
}

void T2GUIElement::SetAlpha(TFLOAT a_fAlpha)
{
    TFLOAT fR, fG, fB, fA;
    GetColour(&fR, &fG, &fB, &fA);
    m_iColour = Unk7F211480Colour(fR, fG, fB, a_fAlpha);
}

TFLOAT T2GUIElement::GetAlpha()
{
    TFLOAT fR, fG, fB, fA;
    GetColour(&fR, &fG, &fB, &fA);
    return fA;
}

void T2GUIElement::SetRGB(TFLOAT a_fR, TFLOAT a_fG, TFLOAT a_fB)
{
    TFLOAT fR, fG, fB, fA;
    GetColour(&fR, &fG, &fB, &fA);
    m_iColour = Unk7F211480Colour(a_fR, a_fG, a_fB, fA);
}

void AInGameHud::ScaleRoot(TFLOAT a_fScale)
{
    m_pRoot->m_oTransform.Scale(a_fScale, a_fScale);
}

void AInGameHud::MoveRoot(TFLOAT a_fX, TFLOAT a_fY)
{
    m_pRoot->m_oTransform.SetTranslation(a_fX, a_fY);
}

// Moves a colour's parts towards a target's by a_fStep (alpha too when
// a_iAlpha is 1) into *a_puiOut; TTRUE once it is the target.
TINT BlendColour(TUINT32 a_uiColour, TUINT32 a_uiTarget, TUINT32 *a_puiOut, TINT a_iAlpha, TFLOAT a_fStep)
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
    if (fR > fTargetR) {
        fR -= a_fStep;
        TMath::Clip(fR, fTargetR, g_fMaxFloat);
    } else {
        fR += a_fStep;
        TMath::Clip(fR, 0.0f, fTargetR);
    }
    if (fG > fTargetG) {
        fG -= a_fStep;
        TMath::Clip(fG, fTargetG, g_fMaxFloat);
    } else {
        fG += a_fStep;
        TMath::Clip(fG, 0.0f, fTargetG);
    }
    if (fB > fTargetB) {
        fB -= a_fStep;
        TMath::Clip(fB, fTargetB, g_fMaxFloat);
    } else {
        fB += a_fStep;
        TMath::Clip(fB, 0.0f, fTargetB);
    }
    if (a_iAlpha == 1) {
        if (fA > fTargetA) {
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
TINT IsSameColour(TUINT32 a_uiColour1, TUINT32 a_uiColour2, TINT a_iAlpha)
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

// A stripped function's int-to-float constant comes before GetPlayerName's.
static TSTRIPPED TFLOAT AInGameHud_StrippedToFloat(TINT a_iValue) { return (TFLOAT)a_iValue; }

// Player a_iPlayer's name (texts 0x178 to 0x17B; TS16_LITERAL("") for another number).
const TWCHAR *GetPlayerName(TINT a_iPlayer)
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
const TWCHAR *GetCharacterName(TINT a_iPlayer)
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
void AInGameHud::Update(TFLOAT a_fDeltaTime)
{
    AGUIFadingPicture *pPicture;
    APlayerEntity *pPlayer;
    // CONSTLOCAL: the function matches only when a 0 is already in a variable
    // before the first loop; which one is a guess (the pictures' "loop").
    TINT iLoop = 0;
    if (APlayerManager::IsSingletonCreated()) {
        for (TINT i = 0; i <= 3; i++) {
            pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
            if (pPlayer->m_iHudElement) {
                AHudWeaponIcon *pBar = (AHudWeaponIcon *)GetHudWeaponIcon(pPlayer->m_iHudElement);
                pPicture = pBar->m_pPicture1;
                if ((TFLOAT)pPlayer->m_iHealth < (TFLOAT)pPlayer->m_iMaxHealth * AHudData::ms_pSingleton->m_pBars->m_fLowEnergy) {
                    if (pPicture->m_iColourRunning == 0) {
                        m_aiEnergyFlashing[i] = 1;
                        pBar->SetCharacterMode(1);
                    }
                } else {
                    m_aiEnergyFlashing[i] = 0;
                    pBar->SetCharacterMode(0);
                    pBar->SetWarningColour(0);
                }
                if (pPlayer->IsDead() == 1) {
                    pBar->SetWarningColour(1);
                    m_aiEnergyFlashing[i] = 0;
                }
            }
        }
        if (m_fFlashTime > 0.0f) {
            m_fFlashTime -= a_fDeltaTime;
        } else {
            m_fFlashTime = AHudData::ms_pSingleton->m_pBars->m_fEnergyFlashTime;
            for (TINT i = 0; i <= 3; i++) {
                pPlayer = APlayerManager::ms_pSingleton->GetPlayer(i);
                if (pPlayer->m_iHudElement) {
                    pPicture = ((AHudWeaponIcon *)GetHudWeaponIcon(pPlayer->m_iHudElement))->m_pPicture1;
                    AGUIFadingPicture *pPicture2 = ((AHudWeaponIcon *)GetHudHealthIcon(pPlayer->m_iHudElement))->m_pPicture2;
                    if (m_aiEnergyFlashing[i] == 1) {
                        pPicture->StartColourAnimation(1, iLoop);
                        pPicture2->StartColourAnimation(1, iLoop);
                    } else {
                        pPicture->StartColourAnimation(0, iLoop);
                        pPicture2->StartColourAnimation(0, iLoop);
                    }
                }
            }
        }
    }
}

// TTRUE while a fly-through plays (the pushed state, else the current one).
TBOOL AInGameHud::IsFlyThroughPlaying()
{
    AGameStateController *pStates = AGameStateController::ms_pSingleton;
    if (pStates->m_pPushedState) {
        if (pStates->m_pPushedState->IsA(&g_oFlyThroughStateClass) == TTRUE)
            return TTRUE;
    } else if (pStates->GetCurrentState()->IsA(&g_oFlyThroughStateClass) == TTRUE) {
        return TTRUE;
    }
    return TFALSE;
}
