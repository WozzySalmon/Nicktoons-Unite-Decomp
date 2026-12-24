// Unit 0x7F2443F8-0x7F24547C: GCSaveLoadState
// (include/game/GCSaveLoadState.h), the base of the memory-card jobs.

#include <new>
#include "toshi/TRenderName.h"
#include "game/GCSaveLoadState.h"
#include "game/SaveLoadSKU.h"
#include "game/AGUISystem.h"
#include "game/AInputMapManager.h"
#include "game/AGUIMenu.h"
#include "game/AButtonHint.h"
#include "game/AMenuFont.h"
#include "game/TResetMonitor.h"
#include "toshi/T2Locale.h"

extern AInputMapManager *g_pInputMapManager __asm__("_t10TSingleton1Z16AInputMapManager.ms_pSingleton");

TDEFINE_CLASS(GCSaveLoadState, ANTGameState, 0x10000, 4);

GCSaveLoadState::GCSaveLoadState()
    : m_iChoice(0), m_pMenu(TNULL), m_pSelf(this)
{
    m_pSKU = SaveLoadSKU::ms_pSingleton;
}

GCSaveLoadState::~GCSaveLoadState()
{
    if (m_pSKU->m_pButtonHint)
        m_pSKU->m_pButtonHint->RemoveFromParent();
    if (m_pMenu)
        delete m_pMenu;
}

// A fixed menu width when one is given, otherwise the space left. The menu
// builders pass 0 (no fixed width); the original pools that 0.0f while the
// menu's constructor arguments are built, before 10.0f.
static inline TFLOAT MenuWidth(TFLOAT a_fSpace, TFLOAT a_fFixed)
{
    return a_fFixed > 0.0f ? a_fFixed : a_fSpace;
}

void GCSaveLoadState::AskTwo(const TWCHAR *a_wszText, TINT a_iCommand1, TINT a_iCommand2, TINT a_iSelected,
                                  TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2)
{
    const TWCHAR *wszTitle = TNULL;
    TINT iNumItems = 3;
    if (a_iTitle != -1) {
        iNumItems = 4;
        wszTitle = T2Locale::ms_pSingleton->GetString(a_iTitle);
    }
    m_iCommand1 = a_iCommand1;
    m_iCommand2 = a_iCommand2;
    m_iChoice = 0;
    TFLOAT fWidth, fHeight;
    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    pRoot->GetDimensions(fWidth, fHeight);
    m_pMenu = new AGUIMenu(iNumItems, pRoot, 4, 4, 0xFF, -1, 10.0f, MenuWidth(fWidth - 150.0f, 0.0f), fHeight);
    AMenuFont *pFont = AMenuFont::ms_pSingleton;
    TINT iRow = 0;
    if (wszTitle) {
        m_pMenu->AddTextEntry(wszTitle, TNULL, TNULL, pFont, -1.0f, -1.0f);
        m_pMenu->SetEntryColour(0, -1, 1);
        iRow = 1;
    }
    m_pMenu->AddTextEntry(a_wszText, TNULL, TNULL, pFont, -1.0f, -1.0f);
    m_pMenu->SetEntryColour(iRow, -1, 1);
    AMenuFont *pAnswerFont = AMenuFont::ms_pUnk801956C4;
    if (a_iLabel1 == -1) {
        const TWCHAR *wszName = TNULL;
        g_pInputMapManager->GetCommandLocalisedName(m_iCommand1, wszName);
        m_pMenu->AddTextEntry(wszName, (void (*)(void *))Choice1Callback, &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    } else {
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(a_iLabel1), (void (*)(void *))Choice1Callback,
                             &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    }
    if (a_iLabel2 == -1) {
        const TWCHAR *wszName = TNULL;
        g_pInputMapManager->GetCommandLocalisedName(m_iCommand2, wszName);
        m_pMenu->AddTextEntry(wszName, (void (*)(void *))Choice2Callback, &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    } else {
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(a_iLabel2), (void (*)(void *))Choice2Callback,
                             &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    }
    m_pMenu->LayOut(a_iSelected == m_iCommand1 ? 1 : 2, 0.0f, 0.0f, -1.0f, 50.0f);
    PlaceMessageBox();
    m_pSKU->m_pButtonHint->m_uiFlags |= 1;
}

void GCSaveLoadState::Ask2(TINT a_iText, TINT a_iCommand1, TINT a_iCommand2, TINT a_iSelected, TINT a_iTitle,
                                  TINT a_iLabel1, TINT a_iLabel2)
{
    AskTwo(T2Locale::ms_pSingleton->GetString(a_iText), a_iCommand1, a_iCommand2, a_iSelected, a_iTitle,
                a_iLabel1, a_iLabel2);
}

void GCSaveLoadState::AskThree(const TWCHAR *a_wszText, TINT a_iCommand1, TINT a_iCommand2, TINT a_iCommand3,
                                  TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3)
{
    const TWCHAR *wszTitle = TNULL;
    TINT iNumItems = 4;
    if (a_iTitle != -1) {
        iNumItems = 5;
        wszTitle = T2Locale::ms_pSingleton->GetString(a_iTitle);
    }
    m_iCommand1 = a_iCommand1;
    m_iCommand2 = a_iCommand2;
    m_iChoice = 0;
    TFLOAT fWidth, fHeight;
    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    pRoot->GetDimensions(fWidth, fHeight);
    m_pMenu = new AGUIMenu(iNumItems, pRoot, 4, 4, 0xFF, -1, 10.0f, MenuWidth(fWidth - 150.0f, 0.0f), fHeight);
    AMenuFont *pFont = AMenuFont::ms_pSingleton;
    TINT iRow = 0;
    if (wszTitle) {
        m_pMenu->AddTextEntry(wszTitle, TNULL, TNULL, pFont, -1.0f, -1.0f);
        m_pMenu->SetEntryColour(0, -1, 1);
        iRow = 1;
    }
    m_pMenu->AddTextEntry(a_wszText, TNULL, TNULL, pFont, -1.0f, -1.0f);
    m_pMenu->SetEntryColour(iRow, -1, 1);
    AMenuFont *pAnswerFont = AMenuFont::ms_pUnk801956C4;
    if (a_iLabel1 == -1) {
        const TWCHAR *wszName = TNULL;
        g_pInputMapManager->GetCommandLocalisedName(m_iCommand1, wszName);
        m_pMenu->AddTextEntry(wszName, (void (*)(void *))Choice1Callback, &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    } else {
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(a_iLabel1), (void (*)(void *))Choice1Callback,
                             &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    }
    if (a_iLabel2 == -1) {
        const TWCHAR *wszName = TNULL;
        g_pInputMapManager->GetCommandLocalisedName(m_iCommand2, wszName);
        m_pMenu->AddTextEntry(wszName, (void (*)(void *))Choice2Callback, &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    } else {
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(a_iLabel2), (void (*)(void *))Choice2Callback,
                             &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    }
    if (a_iLabel3 == -1) {
        const TWCHAR *wszName = TNULL;
        g_pInputMapManager->GetCommandLocalisedName(m_iCommand3, wszName);
        m_pMenu->AddTextEntry(wszName, (void (*)(void *))Choice3Callback, &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    } else {
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(a_iLabel3), (void (*)(void *))Choice3Callback,
                             &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    }
    m_pMenu->LayOut(a_iSelected == m_iCommand1 ? 1 : (a_iSelected == m_iCommand2 ? 2 : 3), 0.0f, 0.0f,
                         -1.0f, 50.0f);
    PlaceMessageBox();
    m_pSKU->m_pButtonHint->m_uiFlags |= 1;
}

void GCSaveLoadState::Ask3(TINT a_iText, TINT a_iCommand1, TINT a_iCommand2, TINT a_iCommand3,
                                  TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2, TINT a_iLabel3)
{
    AskThree(T2Locale::ms_pSingleton->GetString(a_iText), a_iCommand1, a_iCommand2, a_iCommand3, a_iSelected,
                a_iTitle, a_iLabel1, a_iLabel2, a_iLabel3);
}

void GCSaveLoadState::AskFour(const TWCHAR *a_wszText, TINT a_iCommand1, TINT a_iCommand2, TINT a_iCommand3,
                                  TINT a_iCommand4, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2,
                                  TINT a_iLabel3, TINT a_iLabel4)
{
    const TWCHAR *wszTitle = TNULL;
    TINT iNumItems = 5;
    if (a_iTitle != -1) {
        iNumItems = 6;
        wszTitle = T2Locale::ms_pSingleton->GetString(a_iTitle);
    }
    m_iCommand1 = a_iCommand1;
    m_iCommand2 = a_iCommand2;
    m_iCommand3 = a_iCommand3;
    m_iCommand4 = a_iCommand4;
    m_iChoice = 0;
    TFLOAT fWidth, fHeight;
    T2GUIElement *pRoot = AGUISystem::ms_pSingleton->m_pRootElement;
    pRoot->GetDimensions(fWidth, fHeight);
    m_pMenu = new AGUIMenu(iNumItems, pRoot, 4, 4, 0xFF, -1, 10.0f, MenuWidth(fWidth - 150.0f, 0.0f), fHeight);
    AMenuFont *pFont = AMenuFont::ms_pSingleton;
    TINT iRow = 0;
    if (wszTitle) {
        m_pMenu->AddTextEntry(wszTitle, TNULL, TNULL, pFont, -1.0f, -1.0f);
        m_pMenu->SetEntryColour(0, -1, 1);
        iRow = 1;
    }
    m_pMenu->AddTextEntry(a_wszText, TNULL, TNULL, pFont, -1.0f, -1.0f);
    m_pMenu->SetEntryColour(iRow, -1, 1);
    AMenuFont *pAnswerFont = AMenuFont::ms_pUnk801956C4;
    if (a_iLabel1 == -1) {
        const TWCHAR *wszName = TNULL;
        g_pInputMapManager->GetCommandLocalisedName(m_iCommand1, wszName);
        m_pMenu->AddTextEntry(wszName, (void (*)(void *))Choice1Callback, &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    } else {
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(a_iLabel1), (void (*)(void *))Choice1Callback,
                             &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    }
    if (a_iLabel2 == -1) {
        const TWCHAR *wszName = TNULL;
        g_pInputMapManager->GetCommandLocalisedName(m_iCommand2, wszName);
        m_pMenu->AddTextEntry(wszName, (void (*)(void *))Choice2Callback, &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    } else {
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(a_iLabel2), (void (*)(void *))Choice2Callback,
                             &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    }
    if (a_iLabel3 == -1) {
        const TWCHAR *wszName = TNULL;
        g_pInputMapManager->GetCommandLocalisedName(m_iCommand3, wszName);
        m_pMenu->AddTextEntry(wszName, (void (*)(void *))Choice3Callback, &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    } else {
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(a_iLabel3), (void (*)(void *))Choice3Callback,
                             &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    }
    if (a_iLabel4 == -1) {
        const TWCHAR *wszName = TNULL;
        g_pInputMapManager->GetCommandLocalisedName(m_iCommand4, wszName);
        m_pMenu->AddTextEntry(wszName, (void (*)(void *))Choice4Callback, &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    } else {
        m_pMenu->AddTextEntry(T2Locale::ms_pSingleton->GetString(a_iLabel4), (void (*)(void *))Choice4Callback,
                             &m_pSelf, pAnswerFont, -1.0f, -1.0f);
    }
    m_pMenu->LayOut(a_iSelected == m_iCommand1
                             ? 1
                             : (a_iSelected == m_iCommand2 ? 2 : (a_iSelected == m_iCommand3 ? 3 : 4)),
                         0.0f, 0.0f, -1.0f, 50.0f);
    PlaceMessageBox();
    m_pSKU->m_pButtonHint->m_uiFlags |= 1;
}

void GCSaveLoadState::Ask4(TINT a_iText, TINT a_iCommand1, TINT a_iCommand2, TINT a_iCommand3,
                                  TINT a_iCommand4, TINT a_iSelected, TINT a_iTitle, TINT a_iLabel1, TINT a_iLabel2,
                                  TINT a_iLabel3, TINT a_iLabel4)
{
    AskFour(T2Locale::ms_pSingleton->GetString(a_iText), a_iCommand1, a_iCommand2, a_iCommand3, a_iCommand4,
                a_iSelected, a_iTitle, a_iLabel1, a_iLabel2, a_iLabel3, a_iLabel4);
}

void GCSaveLoadState::Choice1Callback(GCSaveLoadState **a_ppState)
{
    (*a_ppState)->m_iChoice = 1;
    (*a_ppState)->m_pSKU->m_pButtonHint->m_uiFlags &= ~1;
}

void GCSaveLoadState::Choice2Callback(GCSaveLoadState **a_ppState)
{
    (*a_ppState)->m_iChoice = 2;
    (*a_ppState)->m_pSKU->m_pButtonHint->m_uiFlags &= ~1;
}

void GCSaveLoadState::Choice3Callback(GCSaveLoadState **a_ppState)
{
    (*a_ppState)->m_iChoice = 3;
    (*a_ppState)->m_pSKU->m_pButtonHint->m_uiFlags &= ~1;
}

void GCSaveLoadState::Choice4Callback(GCSaveLoadState **a_ppState)
{
    (*a_ppState)->m_iChoice = 4;
    (*a_ppState)->m_pSKU->m_pButtonHint->m_uiFlags &= ~1;
}

GCSaveLoadState *GCSaveLoadState::RunStep(TFLOAT a_fDeltaTime)
{
    if (m_pMenu)
        m_pMenu->Update(a_fDeltaTime);
    return TNULL;
}

TBOOL GCSaveLoadState::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pMenu)
        return m_pMenu->ProcessCommand(a_iCommand, a_pInputEvent);
    return TFALSE;
}

TBOOL GCSaveLoadState::IsResetPressed()
{
    return TResetMonitor::ms_pSingleton->IsReset(1);
}

void GCSaveLoadState::DeleteMenu()
{
    if (m_pSKU->m_pButtonHint)
        m_pSKU->m_pButtonHint->RemoveFromParent();
    if (m_pMenu) {
        delete m_pMenu;
        m_pMenu = TNULL;
    }
}

void GCSaveLoadState::PlaceMessageBox()
{
    if (m_pSKU && m_pSKU->m_pButtonHint) {
        m_pSKU->m_pButtonHint->m_oTransform.SetIdentity();
        m_pSKU->m_pButtonHint->RemoveFromParent();
        m_pSKU->m_pButtonHint->SetAttachment(7, 1);
        m_pMenu->m_pHighlightBar->AddChildTail(m_pSKU->m_pButtonHint);
        T2GUITransform &rTransform = m_pSKU->m_pButtonHint->m_oTransform;
        rTransform.SetTranslation(rTransform.m_aVectors[2].x, rTransform.m_aVectors[2].y + 13.0f);
    }
}
