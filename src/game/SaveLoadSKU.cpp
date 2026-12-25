// Unit 0x7F240B04-0x7F24187C (was game/Unk7F240B04.cpp): SaveLoadSKU, the
// GameCube's save/load state (include/game/SaveLoadSKU.h).
#include <new>
// The original's .rodata has TRenderName.h's "" and "[ERROR]" message after
// "bad_alloc".
#include "toshi/TRenderName.h"
#include "game/SaveLoadSKU.h"
#include "game/GCCheckCardState.h"
#include "game/AApplication.h"
#include "game/AGUISystem.h"
#include "game/AInputMapManager.h"
#include "game/T2GUIFont.h"
#include "game/AButtonHint.h"
#include "game/ATPLFile.h"
#include "game/T2GUIRectangle.h"
#include "game/T2GUITextBox.h"
#include "game/AMenuFont.h"
#include "game/T2GUIElement.h"
#include "toshi/T2Locale.h"
#include "toshi/TFile.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/TUtil.h"

// TSingleton<AInputMapManager>::ms_pSingleton, which the other units read
// under its address name (game/AInputMapManager.cpp).
extern AInputMapManager *g_pInputMapManager __asm__("_t10TSingleton1Z16AInputMapManager.ms_pSingleton");

extern "C" {
// The memory-card library (Nintendo's SDK): its set-up and the unmount of a
// slot (CARDInit and CARDUnmount?).
void fn_80031BF0();
TINT fn_80033F98(TINT a_iChannel);
}

TDEFINE_CLASS(SaveLoadSKU, SaveLoad, 0x10000, 4);

SaveLoadSKU *SaveLoadSKU::ms_pSingleton = TNULL;
// The memory card file's name (game/GCCheckCardState.cpp reads it).
const TCHAR *g_szSaveFileName __asm__("g_szSaveFileName") = "NToons05";

SaveLoadSKU::SaveLoadSKU(ASaveFile *a_pSaveData, TBOOL a_bBackground) : SaveLoad(a_pSaveData, a_bBackground)
{
    m_iMode = 7;
    m_fTextTime = 0.0f;
    m_pSaveData = a_pSaveData;
    m_pJob = TNULL;
    m_pText = TNULL;
    m_pBackground = TNULL;
    ms_pSingleton = this;
    m_iResult = 0;
    m_bUnmount = TFALSE;
    m_iCardSize = 0;
    m_iSectorSize = 0;
    m_iFreeBytes = 0;
    m_iFreeFiles = 0;
    m_iUnmountResult = -3;
    m_iFileNumber = -1;
    fn_80031BF0();
    LoadFile("Data/Icons/icon.tpl", &m_pIcon, &m_uiIconSize);
    LoadFile("Data/Icons/banner.tpl", &m_pBanner, &m_uiBannerSize);

    T2GUIElement *pRoot = AGUISystem::GetSingleton()->m_pRootElement;
    TFLOAT fWidth, fHeight;
    pRoot->GetDimensions(fWidth, fHeight);
    m_fTextScale = fWidth * 0.9f;
    m_pFont = AMenuFont::ms_pSingleton;
    m_pText = new T2GUITextBox();
    m_pText->SetFont(m_pFont, m_fTextScale);
    m_pText->m_uiFlags &= ~1;
    m_pText->m_iPivot = m_pText->m_iAnchor = 4;
    pRoot->AddChildHead(m_pText);

    if (a_bBackground) {
        m_pBackground = new T2GUIRectangle();
        T2GUIElement *pScreen = g_pT2GUI->m_pRootElement;
        TFLOAT fScreenWidth, fScreenHeight;
        pScreen->GetDimensions(fScreenWidth, fScreenHeight);
        m_pBackground->SetDimensions(fScreenWidth, fScreenHeight);
        m_pBackground->m_iColour = 0xFF;
        m_pBackground->m_uiFlags &= ~1;
        pScreen->InsertChildBefore(m_pBackground, pRoot);
    }

    AInputMapManager *pInputMapManager = g_pInputMapManager;
    AInputMap *pMap = pInputMapManager->FindMap(TPString8::Create(TStringPools::GetTPString8Pool(), "MemoryCardInputMap"));
    m_pInputMap = pMap;
    g_pInputMapManager->PushInputMap(pMap);
    m_pButtonHint = new AButtonHint(1, T2Locale::ms_pSingleton->GetString(0x60), 1.0f);
    m_pButtonHint->m_iPivot = m_pButtonHint->m_iAnchor = 7;
    m_pButtonHint->UpdateIcon();
    m_pButtonHint->m_uiFlags &= ~1;
    AGUISystem::GetSingleton()->m_pRootElement->AddChildTail(m_pButtonHint);
    g_pInputMapManager->PopInputMap();
}

void SaveLoadSKU::LoadFile(const TCHAR *a_szFileName, void **a_ppData, TUINT *a_puiSize)
{
    TFile *pFile = TFile::Create(TString8(a_szFileName), TFILEMODE_READ);
    *a_puiSize = pFile->GetSize();
    *a_ppData = TMemalign(0x20, *a_puiSize);
    pFile->Read(*a_ppData, *a_puiSize);
    pFile->Destroy();
}

SaveLoadSKU::~SaveLoadSKU()
{
    TFree(m_pBanner);
    TFree(m_pIcon);
    ms_pSingleton = TNULL;
    if (m_pText) {
        m_pText->RemoveFromParent();
        if (m_pText)
            delete m_pText;
        m_pText = TNULL;
    }
    if (m_pButtonHint) {
        m_pButtonHint->RemoveFromParent();
        if (m_pButtonHint)
            delete m_pButtonHint;
    }
    if (m_pBackground) {
        m_pBackground->RemoveFromParent();
        if (m_pBackground)
            delete m_pBackground;
    }
}

void SaveLoadSKU::OnInsertion()
{
    AGameState::OnInsertion();
    if (m_pBackground)
        m_pBackground->m_uiFlags |= 1;
}

void SaveLoadSKU::OnRemoval()
{
    AGameState::OnRemoval();
    if (m_pBackground)
        m_pBackground->m_uiFlags &= ~1;
}

void SaveLoadSKU::CancelJob()
{
    if (m_pJob) {
        m_pJob->Cancel();
        if (m_pJob)
            delete m_pJob;
        m_pJob = TNULL;
    }
    UnmountIfNeeded();
}

void SaveLoadSKU::CheckCardAtStart()
{
    m_iMode = 0;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::CheckCard()
{
    m_iMode = 1;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::SaveOptions()
{
    FillSaveComment();
    m_pSaveData->InitHeader();
    m_pSaveData->UpdateChecksum();
    m_iMode = 6;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::SaveGame()
{
    FillSaveComment();
    m_pSaveData->InitHeader();
    m_pSaveData->UpdateChecksum();
    m_iMode = 6;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::LoadGame()
{
    m_iMode = 4;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::LoadForNewGame()
{
    m_iMode = 2;
    m_pJob = new GCCheckCardState();
}

void SaveLoadSKU::StartSaving()
{
    m_iMode = 3;
    m_pJob = new GCCheckCardState();
}

TINT SaveLoadSKU::GetResult()
{
    return m_iResult;
}

TBOOL SaveLoadSKU::OnUpdate(TFLOAT a_fDeltaTime)
{
    AGameState::OnUpdate(a_fDeltaTime);
    if (m_fTextTime > 0.0f) {
        m_fTextTime -= a_fDeltaTime;
        if (m_fTextTime > 0.0f)
            return TTRUE;
        m_pText->m_uiFlags &= ~1;
    }
    if (m_pJob) {
        m_pJob = m_pJob->RunStep(a_fDeltaTime);
        return TTRUE;
    }
    UnmountIfNeeded();
    RemoveSelf();
    return TFALSE;
}

void SaveLoadSKU::ShowText(const TWCHAR *a_wszText, TFLOAT a_fTime)
{
    m_pButtonHint->m_uiFlags &= ~1;
    if (!a_wszText) {
        m_pText->m_uiFlags &= ~1;
        m_fTextTime = 0.0f;
        return;
    }
    // The text's width is measured and not used.
    m_pFont->GetWidth(a_wszText, 1.0f);
    TFLOAT fScale = m_fTextScale;
    m_pText->SetLayoutWidth(fScale);
    m_pText->SetText(a_wszText);
    m_pText->m_uiFlags |= 1;
    m_fTextTime = a_fTime;
}

void SaveLoadSKU::FillSaveComment()
{
    TCHAR *pComment = (TCHAR *)m_pSaveData->m_pData;
    TCHAR *pComment2 = pComment + 0x20;
    TWCHAR wszText[0x20];
    TWCHAR wszText2[0x20];
    TUtil::MemSet(pComment, 0, 0x20);
    TUtil::MemSet(pComment2, 0, 0x20);
    T2Locale::ms_pSingleton->GetString(wszText, 0x40, 0x3E4);
    TStringManager::StringUnicodeToChar(pComment, wszText, -1);
    T2Locale::ms_pSingleton->GetString(wszText2, 0x40, 0x3E5);
    TStringManager::StringUnicodeToChar(pComment2, wszText2, -1);
    ATPLFile oBanner;
    oBanner.m_pFile = m_pBanner;
    void *pBannerData = oBanner.GetImageData(oBanner.GetImageHeader(0));
    TUtil::MemCopy(pComment + 0x40, pBannerData, 0x1800);
    ATPLFile oIcon;
    oIcon.m_pFile = m_pIcon;
    void *pIconData = oIcon.GetImageData(oIcon.GetImageHeader(0));
    TUtil::MemCopy(pComment + 0x1840, pIconData, 0x800);
}

void SaveLoadSKU::OnActivate()
{
    AGameState::OnActivate();
}

void SaveLoadSKU::OnDeactivate()
{
    AGameState::OnDeactivate();
}

void SaveLoadSKU::UnmountIfNeeded()
{
    if (m_bUnmount) {
        m_iUnmountResult = fn_80033F98(0);
        m_bUnmount = TFALSE;
    }
}

void SaveLoadSKU::OnCardMounted(TINT a_iChannel, TINT a_iResult)
{
    switch (a_iResult) {
    case 0:
    case -6:
    case -13:
        ms_pSingleton->m_bUnmount = TTRUE;
        break;
    }
}

void SaveLoadSKU::OnCardDetached()
{
    ms_pSingleton->m_bUnmount = TFALSE;
}

TBOOL SaveLoadSKU::ProcessCommand(TINT a_iCommand, const TInputInterface::InputEvent *a_pInputEvent)
{
    if (m_pJob)
        m_pJob->ProcessCommand(a_iCommand, a_pInputEvent);
    return TTRUE;
}

void SaveLoadSKU::SetTextVisible(TBOOL a_bVisible)
{
    m_pText->SetFlag(1, a_bVisible == TTRUE);
}

void SaveLoadSKU::SetTextTime(TFLOAT a_fTime)
{
    m_fTextTime = a_fTime;
}
