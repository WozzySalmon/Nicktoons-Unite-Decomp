// Unit 0x7F019BD4-0x7F01A1A0: TUnk7F019BD4, a HUD element
// (include/game/AFloatHudElement.h).
#include <new>
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/AFloatHudElement.h"
#include "game/ALoadingScreenState.h"
#include "toshi/T2Locale.h"
#include "game/TUnk7F015928.h"
#include "game/TUnk80195958.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TScheduler.h"
#include "game/ASSeqState.h"
#include "toshi/TMemory.h"
#include "game/TUnk7F20E260.h"
#include "game/TUnk7F038DD8.h"
#include "game/TUnk7F2AE940.h"
#include "game/TUnk7F2AE5C0.h"
#include "game/TUnk7F2AECAC.h"
#include "game/TUnk80195D08.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/T2GUIFont.h"
#include "game/ACalamitous.h"
#include "game/AFreeCamera.h"

TUnk7F019BD4::TUnk7F019BD4(void *a_pUnk)
    : TUnk7F017890(a_pUnk)
{
    m_iUnkD0 = 1;
    m_iUnkD4 = 1;
    m_iUnkD8 = -1;

    // The record is passed on before its members are set, so OnAttach makes
    // nothing: the loops below make the four pictures and texts.
    TUnk8019565C00 *pBlock = TUnk8019565C::ms_pSingleton->m_pUnk18;
    TUnk24 oRecord;
    oRecord.m_p1C = TNULL;
    oRecord.m_p20 = TNULL;
    oRecord.m_p04 = TNULL;
    oRecord.m_p0C = TNULL;
    oRecord.m_p10 = TNULL;
    oRecord.m_p14 = TNULL;
    oRecord.m_p18 = TNULL;
    oRecord.m_p08 = TNULL;
    oRecord.m_p00 = TNULL;
    m_p8C = pBlock->m_pUnk00;
    m_p90 = pBlock->m_pUnk04;
    Unk7F018998(oRecord);
    oRecord.m_p0C = pBlock->m_pUnk08;
    oRecord.m_p10 = pBlock->m_pUnk0C;
    oRecord.m_p14 = oRecord.m_p18 = pBlock->m_pUnk14;
    oRecord.m_p08 = TUnk801956C4::ms_pValue;
    oRecord.m_p00 = T2Locale::ms_pSingleton->GetString(0xEF);

    TUnk8019565C00 *pCrocker = TUnk8019565C::ms_pSingleton->m_pUnk14;
    TUnk8019565C00 *pVlad = TUnk8019565C::ms_pSingleton->m_pUnk08;
    TUnk8019565C00 *pPlankton = TUnk8019565C::ms_pSingleton->m_pUnk10;
    for (TINT i = 0; i <= 3; i++) {
        const TCHAR *szName = TNULL;
        TINT iX = 0;
        TINT iY = 0;
        switch (i) {
        case 0:
            szName = "Vlad";
            iX = (TINT)pBlock->m_pUnk20;
            iY = (TINT)pVlad->m_pUnk24;
            break;
        case 1:
            szName = "Calamidus";
            iX = (TINT)pBlock->m_pUnk20;
            iY = (TINT)pBlock->m_pUnk24;
            break;
        case 2:
            szName = "Crocker";
            iX = (TINT)pBlock->m_pUnk20;
            iY = (TINT)pCrocker->m_pUnk24;
            break;
        case 3:
            szName = "Plankton";
            iX = (TINT)pBlock->m_pUnk20;
            iY = (TINT)pPlankton->m_pUnk24;
            break;
        }
        if (szName)
            Unk7F0192B0(szName, iX, iY);
    }

    T2GUIFont *pFont = (T2GUIFont *)TUnk801956C4::ms_pValue;
    TINT iTextX = (TINT)pBlock->m_pUnk08 - (TINT)pFont->GetTextWidth(T2Locale::ms_pSingleton->GetString(0xEF), 1.0f);
    for (TINT j = 0; j <= 3; j++) {
        const TWCHAR *wszText = TNULL;
        T2GUIFont *pTextFont = TNULL;
        TINT iX = 0;
        TINT iY = 0;
        TINT iShadowX = 0;
        TINT iShadowY = 0;
        switch (j) {
        case 0:
            wszText = T2Locale::ms_pSingleton->GetString(0xEA);
            pTextFont = (T2GUIFont *)TUnk801956C4::ms_pValue;
            iX = iTextX;
            iY = (TINT)pBlock->m_pUnk0C;
            iShadowX = (TINT)pBlock->m_pUnk10;
            iShadowY = (TINT)pBlock->m_pUnk14;
            break;
        case 1:
            wszText = T2Locale::ms_pSingleton->GetString(0xEF);
            pTextFont = (T2GUIFont *)TUnk801956C4::ms_pValue;
            iX = iTextX;
            iY = (TINT)pBlock->m_pUnk0C;
            iShadowX = (TINT)pBlock->m_pUnk10;
            iShadowY = (TINT)pBlock->m_pUnk14;
            break;
        case 2:
            wszText = T2Locale::ms_pSingleton->GetString(0xED);
            pTextFont = (T2GUIFont *)TUnk801956C4::ms_pValue;
            iX = iTextX;
            iY = (TINT)pBlock->m_pUnk0C;
            iShadowX = (TINT)pBlock->m_pUnk10;
            iShadowY = (TINT)pBlock->m_pUnk14;
            break;
        case 3:
            wszText = T2Locale::ms_pSingleton->GetString(0xEC);
            pTextFont = (T2GUIFont *)TUnk801956C4::ms_pValue;
            iX = iTextX;
            iY = (TINT)pBlock->m_pUnk0C;
            iShadowX = (TINT)pBlock->m_pUnk10;
            iShadowY = (TINT)pBlock->m_pUnk14;
            break;
        }
        if (wszText)
            Unk7F019610(wszText, pTextFont, iX, iY, iShadowX, iShadowY);
    }
}

TUnk7F019BD4::~TUnk7F019BD4()
{
}

void TUnk7F019BD4::Unk7F019ED0(TINT a_iIndex)
{
    if (a_iIndex == -1)
        return;
    if (a_iIndex >= -1) {
        if (a_iIndex < 4) {
            Unk7F019540(a_iIndex);
            Unk7F0199BC(a_iIndex);
        }
    }
}

void TUnk7F019BD4::Update(TFLOAT a_fDeltaTime)
{
    TFLOAT fSpeed = 6.0f;
    TFLOAT fMinSpeed = 1.5f;
    TFLOAT fSpeedUpTime = 1.0f;
    TFLOAT fSlowDownTime = 2.5f;
    if (m_iUnkD0 != m_iUnkD4) {
        // The empty case 1 gives the original's compare order.
        switch (m_iUnkD0) {
        case 1:
            break;
        case 2:
            m_fUnkC4 = (TFLOAT)m_iUnkD8;
            m_fUnkC8 = 0.0f;
            m_fUnkCC = 0.0f;
            break;
        case 3:
            m_fUnkCC = 0.0f;
            break;
        }
        m_iUnkD4 = m_iUnkD0;
    }

    // Calamitous's current character (m_pUnk88 is his ANTCharEntity part):
    // this element's pictures have characters 1 and 3 the other way round.
    TINT iCharacter;
    switch (((ACalamitous *)((TUINT8 *)m_pUnk88 - 0x10))->m_iUnk41C) {
    case 3:
        iCharacter = 1;
        break;
    case 1:
        iCharacter = 3;
        break;
    case 0:
        iCharacter = 0;
        break;
    case 2:
        iCharacter = 2;
        break;
    default:
        iCharacter = -1;
        break;
    }

    switch (m_iUnkD0) {
    case 1:
        m_iUnkD8 = iCharacter;
        break;
    case 2:
        m_fUnkC8 += a_fDeltaTime * fSpeed / fSpeedUpTime;
        if (!(m_fUnkC8 <= fSpeed))
            m_fUnkC8 = fSpeed;
        Unk7F01A148(a_fDeltaTime);
        break;
    case 3:
        m_fUnkC8 -= a_fDeltaTime * fSpeed / fSlowDownTime;
        if (!(m_fUnkC8 >= fMinSpeed))
            m_fUnkC8 = fMinSpeed;
        Unk7F01A148(a_fDeltaTime);
        if (m_fUnkC8 == fMinSpeed && m_iUnkD8 == iCharacter)
            m_iUnkD0 = 1;
        break;
    }
    Unk7F019ED0(m_iUnkD8);
    TUnk7F017890::Update(a_fDeltaTime);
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
    m_fUnkC4 += m_fUnkC8 * a_fDeltaTime;
    if (!(m_fUnkC4 < 4.0f)) {
        do {
            m_fUnkC4 -= 4.0f;
        } while (m_fUnkC4 >= 4.0f);
    }
    m_iUnkD8 = (TINT)m_fUnkC4;
}
