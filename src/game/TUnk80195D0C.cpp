// Unit 0x7F1C5420-0x7F1C55BC: TUnk80195D0C.
#include <new>
#include "toshi/TObject.h"
#include "toshi/TArray.h"
#include "game/TUnk80195918.h"
#include "game/TUnk80195960.h"
#include "game/AApplication.h"
#include "game/TUnk7F1C27E4.h"
#include "game/TUnk7F1C2928.h"
#include "game/TUnk80195D08.h"
#include "game/APlayerEntity.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk80195D14.h"
#include "game/AAINetwork.h"
#include "game/TUnk801956B4.h"
#include "game/ASoundManager.h"
#include "game/AAISchedule.h"
#include "game/TUnk8019565C.h"
#include "game/APlayerInputComponent.h"
#include "game/TUnk80195D0C.h"
#include "game/TUnk8019599C.h"
#include "toshi/TStringManager.h"
#include "game/TUnk80195D1C.h"
#include "toshi/TUtil.h"
#include "game/TUnk801956A0.h"
#include "toshi/TMath.h"

TUnk80195D0C::TUnk80195D0C()
{
    Unk7F1C5508();
}

TUnk80195D0C::~TUnk80195D0C()
{
    ms_pSingleton = TNULL;
}

void TUnk80195D0C::Unk7F1C549C(TINT a_iValue)
{
    m_iUnk4 += a_iValue;
    Unk7F1C5580();
}

void TUnk80195D0C::Unk7F1C54CC(TINT a_iValue)
{
    if (ms_bUnk80195D10 == 0) {
        m_iUnk4 -= a_iValue;
        Unk7F1C5580();
    }
}

void TUnk80195D0C::Unk7F1C5508()
{
    m_iUnk4 = g_oTheApp.m_pUnk6C->m_aUnk00[1];
}

void TUnk80195D0C::Unk7F1C551C()
{
    m_iUnk4 = TUnk8019599C::ms_pSingleton->m_pUnk20->m_iUnk64;
    Unk7F1C5580();
}

TBOOL TUnk80195D0C::Unk7F1C5550()
{
    return m_iUnk4 < 0;
}

TINT TUnk80195D0C::Unk7F1C555C()
{
    return ms_bUnk80195D10 != 0 ? 99 : m_iUnk4;
}

void TUnk80195D0C::Unk7F1C5578(TBOOL a_bValue)
{
    ms_bUnk80195D10 = a_bValue;
}

void TUnk80195D0C::Unk7F1C5580()
{
    TUnk7F2402AC *pData = g_oTheApp.m_pUnk6C;
    pData->m_aUnk00[1] = TArray<TINT>::TArrayMax(0, m_iUnk4);
}
