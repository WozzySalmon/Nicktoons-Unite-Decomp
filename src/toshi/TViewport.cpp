// 0x7F2B1F6C-0x7F2B2624: TViewport (include/toshi/TViewport.h), the
// GameCube version of OpenBarnyard's TViewport. Its own .rodata block is
// 0x800B1224-0x800B12B8 (bad_alloc, the render-name error string, -1.0f
// and its vtable).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TViewport.h"
#include "toshi/TMemory.h"

// The float is in this source file's .rodata in the original.
extern const TFLOAT lbl_800B126C[];

inline TFLOAT GetMinusOne() { return lbl_800B126C[0]; }



TViewport::TViewport(TBOOL a_bFlag)
    : m_bAllowBackgroundClear(TTRUE), m_aUnk10(TTRUE), m_aUnk14(TTRUE), m_aUnk18(TTRUE), m_bInViewport(TFALSE),
      m_oRenderContext(TRenderInterface::GetSingleton())
{


    m_pRenderCtx = (TRenderContext *)TRenderInterface::GetSingleton()->CreateRenderContext();
    SetWidth(GetMinusOne());
    SetHeight(GetMinusOne());
    TViewport::Unk05();
    if (a_bFlag == 1)
        TRenderInterface::GetSingleton()->ConnectDefaultViewportHandlers(this);
}

TViewport::~TViewport()
{
    TViewport::Unk06();
    if (m_pRenderCtx != TNULL) {
        delete m_pRenderCtx;
        m_pRenderCtx = TNULL;
    }
}

TFLOAT TViewport::SetX(TFLOAT a_fValue)
{
    TRenderContext::VIEWPORTPARAMS oParams = m_pRenderCtx->GetViewportParams();
    TFLOAT fOld = oParams.fX;
    oParams.fX = a_fValue;
    m_pRenderCtx->SetViewportParameters(oParams);
    ChangeEvent aEvent[1] = { ChangeEvent_X };
    ChangeSKU(aEvent);
    return fOld;
}

TFLOAT TViewport::SetY(TFLOAT a_fValue)
{
    TRenderContext::VIEWPORTPARAMS oParams = m_pRenderCtx->GetViewportParams();
    TFLOAT fOld = oParams.fY;
    oParams.fY = a_fValue;
    m_pRenderCtx->SetViewportParameters(oParams);
    ChangeEvent aEvent[1] = { ChangeEvent_Y };
    ChangeSKU(aEvent);
    return fOld;
}

TFLOAT TViewport::SetWidth(TFLOAT a_fValue)
{
    TRenderContext::VIEWPORTPARAMS oParams = m_pRenderCtx->GetViewportParams();
    TFLOAT fOld = oParams.fWidth;
    oParams.fWidth = a_fValue;
    m_pRenderCtx->SetViewportParameters(oParams);
    ChangeEvent aEvent[1] = { ChangeEvent_Width };
    ChangeSKU(aEvent);
    return fOld;
}

TFLOAT TViewport::SetHeight(TFLOAT a_fValue)
{
    TRenderContext::VIEWPORTPARAMS oParams = m_pRenderCtx->GetViewportParams();
    TFLOAT fOld = oParams.fHeight;
    oParams.fHeight = a_fValue;
    m_pRenderCtx->SetViewportParameters(oParams);
    ChangeEvent aEvent[1] = { ChangeEvent_Height };
    ChangeSKU(aEvent);
    return fOld;
}

TFLOAT TViewport::SetMinZ(TFLOAT a_fValue)
{
    TRenderContext::VIEWPORTPARAMS oParams = m_pRenderCtx->GetViewportParams();
    TFLOAT fOld = oParams.fMinZ;
    oParams.fMinZ = a_fValue;
    m_pRenderCtx->SetViewportParameters(oParams);
    ChangeEvent aEvent[1] = { ChangeEvent_MinZ };
    ChangeSKU(aEvent);
    return fOld;
}

TFLOAT TViewport::SetMaxZ(TFLOAT a_fValue)
{
    TRenderContext::VIEWPORTPARAMS oParams = m_pRenderCtx->GetViewportParams();
    TFLOAT fOld = oParams.fMaxZ;
    oParams.fMaxZ = a_fValue;
    m_pRenderCtx->SetViewportParameters(oParams);
    ChangeEvent aEvent[1] = { ChangeEvent_MaxZ };
    ChangeSKU(aEvent);
    return fOld;
}

void TViewport::SetBackgroundColor(TUINT8 a_cR, TUINT8 a_cG, TUINT8 a_cB, TUINT8 a_cA)
{
    m_aColour[0] = a_cR;
    m_aColour[1] = a_cG;
    m_aColour[2] = a_cB;
    m_aColour[3] = a_cA;
    ChangeEvent aEvent[1] = { ChangeEvent_BackgroundColor };
    ChangeSKU(aEvent);
}

TFLOAT TViewport::GetX() { return m_pRenderCtx->GetViewportParams().fX; }
TFLOAT TViewport::GetY() { return m_pRenderCtx->GetViewportParams().fY; }
TFLOAT TViewport::GetWidth() { return m_pRenderCtx->GetViewportParams().fWidth; }
TFLOAT TViewport::GetHeight() { return m_pRenderCtx->GetViewportParams().fHeight; }
TFLOAT TViewport::GetMinZ() { return m_pRenderCtx->GetViewportParams().fMinZ; }
TFLOAT TViewport::GetMaxZ() { return m_pRenderCtx->GetViewportParams().fMaxZ; }

void TViewport::GetBackgroundColor(TUINT8 &a_cR, TUINT8 &a_cG, TUINT8 &a_cB, TUINT8 &a_cA)
{
    a_cR = m_aColour[0];
    a_cG = m_aColour[1];
    a_cB = m_aColour[2];
    a_cA = m_aColour[3];
}

TBOOL TViewport::AllowBackgroundClear(TBOOL a_bAllow)
{
    TBOOL bOld = m_bAllowBackgroundClear;
    m_bAllowBackgroundClear = a_bAllow;
    return bOld;
}

TBOOL TViewport::AllowDepthClear(TBOOL a_bAllow)
{
    TBOOL bOld = m_aUnk10;
    m_aUnk10 = a_bAllow;
    return bOld;
}

TBOOL TViewport::EnableDefaultBeginRender(TBOOL a_bEnable)
{
    TBOOL bOld = m_aUnk14;
    m_aUnk14 = a_bEnable;
    return bOld;
}

void TViewport::Begin()
{
    m_bInViewport = TTRUE;
    BeginSKU();
}

void TViewport::End()
{
    EndSKU();
    m_bInViewport = TFALSE;
}

const TFLOAT lbl_800B126C[] = { -1.0f };
