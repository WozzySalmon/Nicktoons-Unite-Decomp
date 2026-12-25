// Unit 0x7F2458BC-0x7F245D70: the frame rate and memory display
// (include/game/ADebugDisplay.h).

#include <new>
#include "toshi/TMemory.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "game/ADebugDisplay.h"
#include "game/T2GUITextBox.h"
#include "game/AMenuFont.h"

// The font code (game/T2GUIFont.cpp): the height of the text in the width.
TFLOAT T2GUIFont_GetTextHeightWrapped(void *a_pFont, const TWCHAR *a_wszText, TFLOAT a_fWidth, TFLOAT a_fScale) __asm__("GetTextHeightWrapped__9T2GUIFontPCUsff");

// The longest texts the two lines show: the display is made this big.
static const TWCHAR *s_wszFPSSize = TS16_LITERAL("\0009\0009\0009\0009\000.\0009\0009\000 \000f\000p\000s\000");
static const TWCHAR *s_wszMemSize = TS16_LITERAL("\0009\0009\0009\0009\0009\0009\0009\0009\0009\000 \000/\000 \0009\0009\0009\0009\0009\0009\0009\0009\0009\000 \000b\000y\000t\000e\000s\000,\000 \0009\0009\0009\0009\000|\0009\0009\0009\0009\0009\0009\0009\0009\0009\000|\0009\0009\0009\0009\0009\0009\0009\0009\0009\000");

ADebugDisplay::ADebugDisplay() : m_pFPSText(TNULL), m_pMemText(TNULL), m_iFrames(0), m_fFPSTime(1.0f), m_fMemTime(0.5f)
{
    TFLOAT fWidth = 0.0f;
    TFLOAT fHeight = 0.0f;

    m_pFPSText = new T2GUITextBox();
    m_pFPSText->SetFont(AMenuFont::ms_pSingleton, 0.0f);
    m_pFPSText->SetScale(1.0f);
    m_pFPSText->SetText(s_wszFPSSize);
    m_pFPSText->SetAttachment(0, 0);
    AddChildTail(m_pFPSText);
    TFLOAT fFPSWidth = AMenuFont::ms_pSingleton->GetWidth(s_wszFPSSize, 1.0f);
    m_pFPSText->SetLayoutWidth(fFPSWidth);
    fWidth = TMath::Max(fWidth, fFPSWidth);
    fHeight = T2GUIFont_GetTextHeightWrapped(AMenuFont::ms_pSingleton, s_wszFPSSize, fFPSWidth, 1.0f);

    m_pMemText = new T2GUITextBox();
    m_pMemText->SetFont(AMenuFont::ms_pSingleton, 0.0f);
    m_pMemText->SetScale(1.0f);
    m_pMemText->SetText(s_wszMemSize);
    m_pMemText->SetAttachment(6, 6);
    AddChildTail(m_pMemText);
    TFLOAT fMemWidth = AMenuFont::ms_pSingleton->GetWidth(s_wszMemSize, 1.0f);
    m_pMemText->SetLayoutWidth(fMemWidth);
    fWidth = TMath::Max(fWidth, fMemWidth);
    fHeight += T2GUIFont_GetTextHeightWrapped(AMenuFont::ms_pSingleton, s_wszMemSize, fMemWidth, 1.0f);

    T2GUIElement::SetDimensions(fWidth, fHeight);
}

ADebugDisplay::~ADebugDisplay()
{
    m_pFPSText->RemoveFromParent();
    delete m_pFPSText;
    m_pMemText->RemoveFromParent();
    delete m_pMemText;
}

void ADebugDisplay::Tick(TFLOAT a_fDeltaTime)
{
    UpdateFPS(a_fDeltaTime);
    UpdateMemInfo(a_fDeltaTime);
}

void ADebugDisplay::UpdateFPS(TFLOAT a_fDeltaTime)
{
    m_iFrames++;
    m_fFPSTime -= a_fDeltaTime;
    if (m_fFPSTime > 0.0f)
        return;

    TStringManager::String16Format(m_wszFPS, 256, TS16_LITERAL("\000%\000.\0002\000f\000 \000f\000p\000s\000"), (TFLOAT)m_iFrames);
    TFLOAT fWidth = AMenuFont::ms_pSingleton->GetWidth(m_wszFPS, 1.0f);
    m_pFPSText->SetLayoutWidth(fWidth);
    m_pFPSText->SetText(m_wszFPS);
    m_iFrames = 0;
    m_fFPSTime = 1.0f;
}

void ADebugDisplay::UpdateMemInfo(TFLOAT a_fDeltaTime)
{
    m_fMemTime -= a_fDeltaTime;
    if (m_fMemTime > 0.0f)
        return;

    m_fMemTime = 0.5f;
    TMemory::MemInfo oInfo;
    TMemory::GetMemInfo(oInfo, TMemory::GetSingleton()->GetGlobalBlock());
    TStringManager::String16Format(m_wszMem, 256, TS16_LITERAL("\000%\000i\000 \000f\000r\000e\000e\000,\000 \000%\000i\000|\000%\000i\000|\000%\000i\000"), oInfo.m_uiLogicTotalFree, oInfo.m_iNumHoles,
                                   oInfo.m_uiSmallestHole, oInfo.m_uiLargestHole);
    TFLOAT fWidth = AMenuFont::ms_pSingleton->GetWidth(m_wszMem, 1.0f);
    m_pMemText->SetLayoutWidth(fWidth);
    m_pMemText->SetText(m_wszMem);
}
