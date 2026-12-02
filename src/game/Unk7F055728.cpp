// Unit 0x7F055728-0x7F05DBBC: the render manager (TUnk7F055728) and the
// model/texture code after it.
#include <new>
#include "game/AApplication.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk7F057970.h"
#include "game/TUnk80195870.h"
#include "toshi/TPlane.h"
#include "toshi/TRenderContext.h"
#include "toshi/TOrderTable.h"
#include "toshi/TRenderInterface.h"
#include "toshi/TVector4.h"

TUnk7F055728::TUnk7F055728()
    : m_iUnk04(0), m_iUnk08(0), m_iUnk0C(0), m_iUnk10(0), m_fUnk14(1.0f), m_iUnk18(0), m_iUnk1C(0), m_iUnk20(0),
      m_iUnk24(0), m_iUnk30(0), m_oEmitter(this)
{
    m_bUnk50 = TTRUE;
    m_iUnk48 = 0;
    m_pUnk4C = TNULL;
    m_iUnk54 = 0;
    m_iUnk58 = 0;
}

TUnk7F055728::~TUnk7F055728()
{
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->FlushDyingResources();
    TRenderInterface::ms_pSingleton->Unk11();
    delete TRenderInterface::ms_pSingleton;
}

TBOOL Unk7F062284(TUnk7F055728 *) __asm__("fn_7F062284");

TBOOL TUnk7F055728::Init()
{
    TOrderTable::CreateStaticData(0x244, 0x7D0);
    return Unk7F062284(this) == 1;
}

void TUnk7F055728::Unk7F055F20(TINT a_iUnk)
{
    m_pUnk4C = new TUnk7F057970;
    m_pUnk4C->Init(a_iUnk);
}

void TUnk7F055728::Unk7F055F70()
{
    if (m_pUnk4C)
        delete m_pUnk4C;
    m_pUnk4C = TNULL;
}

void TUnk7F055728::Unk7F056314()
{
    TINT iData;
    m_oEmitter.Throw(&iData);
}

void TUnk7F055728::Unk7F056808(TFLOAT) {}

TBOOL TUnk7F055728::Unk7F056AE4(TVector4 *a_pUnk1, TVector4 *a_pUnk2)
{
    return Unk7F056B20(a_pUnk1, a_pUnk2, 0.0f, 0.0f, 0.0f, 0.0f) == 0;
}

// Hands the camera's frustum planes (turned around) to the entity manager
// and the model manager.
void TUnk7F055728::Unk7F055888()
{
    TRenderContext *pContext = TRenderInterface::ms_pSingleton->GetCurrentContext();
    TPlane aPlanes[6];
    pContext->GetWorldPlanes(aPlanes, 6);
    for (TINT i = 0; i < 6; i++) {
        TVector4 &rPlane = aPlanes[i].AsVector4();
        rPlane.x = -rPlane.x;
        rPlane.y = -rPlane.y;
        rPlane.z = -rPlane.z;
        rPlane.w = -rPlane.w;
    }
    if (ANTEntityManager::ms_iUnk04 != 0)
        ANTEntityManager::ms_pSingleton->Unk7F081680(aPlanes, 6);
    TBOOL bModels = TTRUE;
    if (TUnk80195870::ms_pSingleton == TNULL)
        bModels = TFALSE;
    if (bModels)
        TUnk80195870::ms_pSingleton->Unk7F05A320(aPlanes, 6);
}
