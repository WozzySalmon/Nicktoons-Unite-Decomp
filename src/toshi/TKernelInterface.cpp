// Unit 0x7F29999C-0x7F299E00: TKernelInterface and TKernelInterfaceDLL
// (include/toshi/TKernelInterface.h), as in OpenJPOG's TKernelInterface.

#include <new>
#include "toshi/TKernelInterface.h"
#include "toshi/TScheduler.h"
#include "toshi/TMemory.h"

// The file's .rodata has this string before the constructor's constants, but
// no function in the game uses it: a never-emitted inline function gives it.
// What the original used it for (a time and date) is unknown.
extern "C" TINT fn_800091F8(TCHAR *a_szString, const TCHAR *a_szFormat, ...);
static inline void FormatTime(TCHAR *a_szString, TINT a_iHour, TINT a_iMinute, TINT a_iSecond, TINT a_iDay,
                              TINT a_iMonth, TINT a_iYear)
{
    fn_800091F8(a_szString, "%2d:%02d:%02d %d/%d/%d", a_iHour, a_iMinute, a_iSecond, a_iDay, a_iMonth, a_iYear);
}

TKernelInterface::TKernelInterface()
    : m_oEmitter(this), m_pScheduler(TNULL), m_iUnk24(0)
{
    m_uiNumFrames = 0;
    m_iUnk44 = 0;
    m_fDeltaTime = 0.0f;
    m_fAvgFPS = 0.0f;
}

TKernelInterface::~TKernelInterface()
{
}

TBOOL TKernelInterface::Create()
{
    TKernelInterface *pKernel = new TKernelInterface;
    pKernel->m_pScheduler = new TScheduler;
    return TTRUE;
}

void TKernelInterface::Destroy()
{
    delete ms_pSingleton->m_pScheduler;
    delete ms_pSingleton;
}

void TKernelInterface::Update()
{
    THPTimer *pTimer = &m_oSysTimer;
    pTimer->Update();
    TFLOAT fDelta = pTimer->GetDelta();
    m_fDeltaTime += fDelta;
    TFLOAT fFPS = 1.0f / fDelta;
    if (!(m_fDeltaTime <= 1.0f)) {
        m_fAvgFPS += fFPS;
        m_fAvgFPS *= 0.5f;
        m_fDeltaTime = 0.0f;
    }
    m_uiNumFrames++;
    m_pScheduler->Update();
}

TKernelInterfaceDLL *TKernelInterface::LoadInterface(const TString8 &a_rFileName)
{
    TKernelInterfaceDLL *pDLL = FindInterface(a_rFileName);
    if (pDLL)
        return pDLL;

    pDLL = new TKernelInterfaceDLL;
    if (!pDLL->Load(a_rFileName)) {
        delete pDLL;
        return TNULL;
    }
    m_Interfaces.InsertHead(pDLL);
    return pDLL;
}

TKernelInterfaceDLL *TKernelInterface::FindInterface(const TString8 &a_rFileName)
{
    TNodeList<TKernelInterfaceDLL>::Iterator it = m_Interfaces.Begin();
    while (it != m_Interfaces.End()) {
        if (it->GetFileName() == a_rFileName)
            return it;
        it++;
    }
    return TNULL;
}
