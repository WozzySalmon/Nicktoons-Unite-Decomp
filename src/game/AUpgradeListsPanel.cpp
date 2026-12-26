// Unit 0x7F1D41B4-0x7F1D517C: the weapon upgrade screen's character
// selection AUpgradeListsPanel (include/game/AWeaponUpgradeState.h) and its hint.

#include <new>
// Both strings of TRenderName.h's inline function follow "bad_alloc" in the
// original's .rodata.
#include "toshi/TRenderName.h"
#include "game/AWeaponUpgradeState.h"
#include "game/AWeaponUpgradeInfoStripped.h"
#include "game/AJimmyUpgradeList.h"
#include "game/AWanderingValue.h"
#include "game/T2GUITextBox.h"
#include "game/ARandom.h"
#include "game/AFonts.h"
#include "game/AGUISystem.h"
#include "game/ANickToonsWorldState.h"
#include "toshi/T2Locale.h"
#include "game/ALocaleString.h"

// --- The hint text (0x64 bytes): the text of the GUI, drawn with a jitter ---

// The wobble the hint is drawn with: every frame it moves the two offsets
// (g_fShakeAngle and g_fShakeOffset).
AWanderingValue g_oUpgradeTextWander(8.0f, 2.0f, 2.0f, 30.0f);
TFLOAT g_fShakeAngle = 0.0f;
TFLOAT g_fShakeOffset = 0.0f;

// Two random offsets in [-1, 1) for the drawing of the text. Inline: only
// the drawing callback's address is taken, so GCC writes it out at the end
// of the unit, after the vtable (its constants follow the vtable too).
inline void ShakeUpgradeTextCallback(TINT a_iCharIndex, TFLOAT *a_pfX, TFLOAT *a_pfY)
{
    *a_pfX = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-1.0f, 1.0f);
    *a_pfY = ARandom::GetSingleton()->m_oRandom.GetFloatMinMax(-1.0f, 1.0f);
}

class AShakingTextBox : public T2GUITextBox {
public:
    AShakingTextBox() {}
    virtual void Render() { RenderWithCallback(ShakeUpgradeTextCallback); }
    virtual void Tick(TFLOAT a_fDeltaTime)
    {
        g_oUpgradeTextWander.Update(a_fDeltaTime);
        g_fShakeAngle = a_fDeltaTime * 4.0f + g_fShakeAngle;
        g_fShakeOffset = a_fDeltaTime * g_oUpgradeTextWander.m_fValue + g_fShakeOffset;
        TMath::NormaliseAngle(g_fShakeAngle);
    }
};

// --- AUpgradeListsPanel ---

// Where a list goes: its place on the screen and the two colours it takes.
struct AUpgradeListPlace {
    TFLOAT m_fX;
    TFLOAT m_fY;
    TINT m_iColourA;
    TINT m_iColourB;
};

AUpgradeListsPanel::AUpgradeListsPanel(AWeaponUpgradeState *a_pState) : AUpgradePanel(a_pState)
{
    m_iResult = 13;
    m_iLeaving = 0;

    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    // The margin comes from the screen height before scaling (0.05f is the
    // first constant in the original's pool).
    TFLOAT fMargin = fHeight * 0.05f;
    fWidth *= 0.45f;
    fHeight *= 0.4f;
    AUpgradeListPlace aSlots[4] = {
        { -fWidth * 0.5f, -fHeight * 0.5f - fMargin, 0xF4EB0AFF, 0x408080FF },
        { fWidth * 0.5f, -fHeight * 0.5f - fMargin, 0xF4EB0AFF, 0xE8E863FF },
        { fWidth * 0.5f, fHeight * 0.5f - fMargin, 0xF4EB0AFF, 0xE169B0FF },
        { -fWidth * 0.5f, fHeight * 0.5f - fMargin, 0xF4EB0AFF, 0xE28B3CFF },
    };
    // The prompts' and the hint's scale (named here: its 1.0f comes right
    // after the slots' 0.5f in the original's constant pool).
    const TFLOAT fScale = 1.0f;

    // One running index for the four lists: the original addresses aSlots
    // and m_apUnk50 through registers holding i * 16 and i * 4.
    TINT i = 0;
    m_apLists[i] = new ADannyUpgradeList(4, 4, aSlots[i].m_iColourA, aSlots[i].m_iColourB, fWidth, fHeight);
    m_apLists[i]->CreatePanel(pRoot, aSlots[i].m_fX < 0.0f);
    m_apLists[i]->m_pHolder->SetTransform(aSlots[i].m_fX, aSlots[i].m_fY, 0.0f);
    i++;

    m_apLists[i] = new ABobUpgradeList(4, 4, aSlots[i].m_iColourA, aSlots[i].m_iColourB, fWidth, fHeight);
    m_apLists[i]->CreatePanel(pRoot, aSlots[i].m_fX < 0.0f);
    m_apLists[i]->m_pHolder->SetTransform(aSlots[i].m_fX, aSlots[i].m_fY, 0.0f);
    i++;

    m_apLists[i] = new ATimmyUpgradeList(4, 4, aSlots[i].m_iColourA, aSlots[i].m_iColourB, fWidth, fHeight);
    m_apLists[i]->CreatePanel(pRoot, aSlots[i].m_fX < 0.0f);
    m_apLists[i]->m_pHolder->SetTransform(aSlots[i].m_fX, aSlots[i].m_fY, 0.0f);
    i++;

    m_apLists[i] = new AJimmyUpgradeList(4, 4, aSlots[i].m_iColourA, aSlots[i].m_iColourB, fWidth, fHeight);
    m_apLists[i]->CreatePanel(pRoot, aSlots[i].m_fX < 0.0f);
    m_apLists[i]->m_pHolder->SetTransform(aSlots[i].m_fX, aSlots[i].m_fY, 0.0f);

    // The row the prompts are in, under the last list.
    TFLOAT fListY = m_apLists[3]->m_pHolder->m_oTransform.m_aVectors[2].y;
    m_apLists[3]->m_pHolder->GetDimensions(fWidth, fHeight);

    m_pPromptRow = new T2GUIElement();
    m_pPromptRow->SetDimensions(fWidth * 1.9f, 48.0f);
    m_pPromptRow->SetAttachment(4, 4);
    TFLOAT fGap = 10.0f;
    m_pPromptRow->SetTransform(0.0f, fHeight * 0.5f + fListY + fGap, 0.0f);
    pRoot->AddChildTail(m_pPromptRow);

    TFLOAT fPromptX;
    TFLOAT fPromptWidth, fPromptHeight;

    m_apPrompts[0] = new AButtonHint(10, T2Locale::ms_pSingleton->GetString(ALocaleString::Dialog_Buy), fScale);
    m_apPrompts[0]->UpdateIcon();
    m_apPrompts[0]->SetAttachment(3, 0);
    m_apPrompts[0]->SetTransform(0.0f, 0.0f, 0.0f);
    m_apPrompts[0]->GetDimensions(fPromptWidth, fPromptHeight);
    fPromptX = fPromptWidth + fGap;
    m_pPromptRow->AddChildTail(m_apPrompts[0]);

    m_apPrompts[1] = new AButtonHint(0x3F, T2Locale::ms_pSingleton->GetString(ALocaleString::MENU_INFO), fScale);
    m_apPrompts[1]->UpdateIcon();
    m_apPrompts[1]->SetAttachment(3, 0);
    m_apPrompts[1]->SetTransform(fPromptX, 0.0f, 0.0f);
    m_apPrompts[1]->GetDimensions(fPromptWidth, fPromptHeight);
    fPromptX += fPromptWidth + fGap;
    m_pPromptRow->AddChildTail(m_apPrompts[1]);

    m_apPrompts[2] = new AButtonHint(2, T2Locale::ms_pSingleton->GetString(ALocaleString::Dialog_Cancel), fScale);
    m_apPrompts[2]->UpdateIcon();
    m_apPrompts[2]->SetAttachment(3, 0);
    m_apPrompts[2]->SetTransform(fPromptX, 0.0f, 0.0f);
    m_apPrompts[2]->GetDimensions(fPromptWidth, fPromptHeight);
    fPromptX += fPromptWidth + fGap;
    m_pPromptRow->AddChildTail(m_apPrompts[2]);

    const TWCHAR *wszText = T2Locale::ms_pSingleton->GetString(ALocaleString::ControllerSymbol_Dpad);
    m_apPrompts[3] = new AButtonHint(wszText, T2Locale::ms_pSingleton->GetString(ALocaleString::Weapon_Select_Character), fScale);
    m_apPrompts[3]->UpdateIcon();
    m_apPrompts[3]->SetAttachment(3, 0);
    m_apPrompts[3]->SetTransform(fPromptX, 0.0f, 0.0f);
    m_apPrompts[3]->GetDimensions(fPromptWidth, fPromptHeight);
    m_pPromptRow->AddChildTail(m_apPrompts[3]);

    m_pPromptRow->GetDimensions(fWidth, fHeight);

    m_pHint = new AShakingTextBox();
    m_pHint->SetFont(g_pMenuFont, fWidth);
    m_pHint->SetAttachment(3, 0);
    m_pHint->SetText(T2Locale::ms_pSingleton->GetString(ALocaleString::Dialog_Start));
    m_pHint->SetScale(fScale);
    m_pHint->SetAlignment(0);
    m_pHint->SetTransform(0.0f, 15.0f, 0.0f);
    m_pPromptRow->AddChildTail(m_pHint);

    ASoundManager::ms_pSingleton->PlayCue(0);
}

AUpgradeListsPanel::~AUpgradeListsPanel()
{
    for (TINT i = 0; i < 4; i++) {
        if (m_apLists[i]) {
            delete m_apLists[i];
            m_apLists[i] = TNULL;
        }
    }
    for (TINT i = 0; i < 4; i++) {
        m_apPrompts[i]->RemoveFromParent();
        if (m_apPrompts[i])
            delete m_apPrompts[i];
    }
    if (m_pHint) {
        m_pHint->RemoveFromParent();
        if (m_pHint)
            delete m_pHint;
    }
    if (m_pPromptRow) {
        m_pPromptRow->RemoveFromParent();
        if (m_pPromptRow)
            delete m_pPromptRow;
    }
}

void AUpgradeListsPanel::Tick(TFLOAT a_fDeltaTime)
{
    if (m_iLeaving != 0) {
        m_iResult = 1;
        m_pState->OnAnswer(1);
        return;
    }

    TBOOL bAllDone = TTRUE;
    TBOOL bAnySelected = TFALSE;
    for (TINT i = 0; i < 4; i++) {
        m_apLists[i]->Tick(a_fDeltaTime);
        if (m_apLists[i]->m_iFadeState != 4)
            bAllDone = TFALSE;
        if (m_apLists[i]->CanUpgradeSelected() && m_apLists[i]->m_iHasPlayer == 1)
            bAnySelected = TTRUE;
    }

    if (bAllDone) {
        m_iResult = 0;
        m_pState->OnAnswer(0);
    } else {
        m_apPrompts[1]->SetFlag(1, bAnySelected);
        T2GUIElement::Tick(a_fDeltaTime);
    }
}

TBOOL AUpgradeListsPanel::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pEvent)
{
    if (m_iLeaving != 0)
        return TTRUE;
    if (a_iCommand == 2) {
        m_iLeaving = 1;
        return TTRUE;
    }

    for (TINT i = 0; i < 4; i++) {
        if (m_apLists[i]->ProcessCommand(a_iCommand, a_pEvent)) {
            // The test is a value first (the original's inline function).
            TBOOL bNone = TTRUE;
            for (TINT k = 0; k <= 3; k++) {
                TBOOL bIdle = TTRUE;
                if (m_apLists[k]->m_iHasPlayer == 1)
                    bIdle = TFALSE;
                if (bIdle)
                    continue;
                bNone = TFALSE;
                break;
            }
            if (bNone) {
                for (TINT j = 0; j <= 3; j++)
                    m_apLists[j]->StartPanelFadeOut();
                for (TINT j = 0; j < 4; j++)
                    m_apPrompts[j]->m_uiFlags &= ~1;
                m_pHint->m_uiFlags &= ~1;
            }
            return TTRUE;
        }
        if (m_apLists[i]->IsOwner(a_pEvent)) {
            TINT iDirection = 4;
            switch (a_iCommand) {
            case 0x22:
                iDirection = 0;
                break;
            case 0x23:
                iDirection = 1;
                break;
            case 0x24:
                iDirection = 2;
                break;
            case 0x25:
                iDirection = 3;
                break;
            }
            if (iDirection != 4) {
                MoveSelection(iDirection, i);
                return TTRUE;
            }
        }
    }
    return TFALSE;
}

// For each list the lists a move left, right, up or down goes to.
struct AUpgradeListNeighbours {
    TINT m_iList;
    TINT m_aiNeighbours[4];
};
static const AUpgradeListNeighbours s_aNeighbours[4] = {
    { 3, { 0, 3, 3, 2 } }, { 2, { 1, 2, 3, 2 } }, { 0, { 0, 3, 0, 1 } }, { 1, { 1, 2, 0, 1 } },
};

TBOOL AUpgradeListsPanel::MoveSelection(TINT a_iDirection, TINT a_iList)
{
    for (TINT i = 0; i <= 3; i++) {
        if (s_aNeighbours[i].m_iList == a_iList) {
            TINT iTarget = s_aNeighbours[i].m_aiNeighbours[a_iDirection];
            if (iTarget == a_iList)
                return TFALSE;
            if (m_apLists[iTarget]->m_iHasPlayer == 1)
                return TFALSE;
            TInputDevice *pController = m_apLists[a_iList]->m_pController;
            m_apLists[a_iList]->ClearPlayer();
            m_apLists[iTarget]->SetPlayer(pController);
            return TTRUE;
        }
    }
    return TFALSE;
}

TINT AUpgradeListsPanel::GetAnswer()
{
    return m_iResult;
}

// The original's static initialiser also makes the wobble (g_oUpgradeTextWander).
