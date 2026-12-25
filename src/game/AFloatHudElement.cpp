// Unit 0x7F01B5AC-0x7F01C4FC: AFloatHudElement, the floating score HUD
// (include/game/AFloatHudElement.h). The elements it shows are their own
// units before it (APictureHudElement.cpp to AFleabotBossBar.cpp).
#include <new>
#include "toshi/TTextureFactory.h"
#include "toshi/TRenderName.h" // its unused inline SetName writes "[ERROR] ..."
#include "game/AFloatHudElement.h"
#include "game/ALoadingScreenState.h"
#include "toshi/T2Locale.h"
#include "game/AHudShownState.h"
#include "game/AWorldStateView.h"
#include "toshi/TMath.h"
#include "toshi/TStringManager.h"
#include "toshi/TGUIManager.h"
#include "toshi/TGUIScreen.h"
#include "toshi/TScheduler.h"
#include "game/ASSeqState.h"
#include "toshi/TMemory.h"
#include "game/AGUIFadingPicture.h"
#include "game/AGUIText.h"
#include "game/T2GUITextBox.h"
#include "game/T2GUIRectangle.h"
#include "game/T2GUITextureSection.h"
#include "game/ASubquestItemManager.h"
#include "game/T2GUITextureSectionManager.h"
#include "game/T2GUIFont.h"
#include "game/ACalamitous.h"
#include "game/AFreeCamera.h"

TDEFINE_CLASS(AFloatHudElement, AHudElement, 0x10000, 4);

static inline TVector3 GetRow3(TMatrix44 &a_rMatrix, BASISVECTOR a_eRow)
{
    return a_rMatrix.AsBasisVector4(a_eRow).AsVector3();
}

AFloatHudElement::AFloatHudElement()
    : AHudElement(0x10)
    , m_pFont(TNULL)
    , m_oVector61C(10, 0)
    , m_iNumItems(0)
    , m_oVector650(10, 0)
    , m_iNumTexts(0)
{
}

AFloatHudElement::~AFloatHudElement()
{
    m_oListener.Disconnect();
}

TBOOL AFloatHudElement::OnAttach()
{
    m_oVector61C.SetNumElements(64);
    m_oVector650.SetNumElements(64);
    for (TINT i = 0; i < 64; i++)
        m_oFree.InsertHead(new AFloatHudEntry);
    TPString8Pool *pPool = TStringPools::GetTPString8Pool();
    m_pFont = TGUIManager::ms_pSingleton->FindFont(TPString8::Create(pPool, "Speechfont_10pt"));
    return TTRUE;
}

void AFloatHudElement::OnDetach() {}

TBOOL AFloatHudElement::Show()
{
    m_oListener.Connect(&((AGUISystemView *)AGUISystemView::ms_pSingleton)->m_pUnk4->m_oDrawEmitter,
                        this, DrawCallback, 0);
    m_bCurrentlyVisible = TTRUE;
    return TTRUE;
}

void AFloatHudElement::Hide()
{
    m_oListener.Disconnect();
    m_bCurrentlyVisible = TFALSE;
}

void AFloatHudElement::Reset()
{
    Clear();
}

void AFloatHudElement::Clear()
{
    if (m_oShown.IsEmpty())
        return;
    while (!m_oShown.IsEmpty())
        m_oFree.InsertTail(m_oShown.RemoveHead());
    m_oVector61C.SetSize(0);
    m_iNumItems = 0;
}

TBOOL AFloatHudElement::DrawCallback(void *a_pCaller, void *a_pOwner, void *a_pData)
{
    return ((AFloatHudElement *)a_pCaller)->Draw(a_pOwner, a_pData);
}

TBOOL AFloatHudElement::Draw(void *a_pOwner, void *a_pData)
{
    // An early return, not the body inside an if: the original copies
    // `this` into r3 again for the update call (`mr r3, r29`).
    if (*(TINT *)a_pData != 0 || m_bForceHide == TTRUE)
        return TTRUE;
    UpdateItems();
    // Draws the numbers of both sorted lists, the farthest first.
    TINT i = m_iNumItems - 1;
    TINT j = m_iNumTexts - 1;
    while (i >= 0 || j >= 0) {
        AFloatHudItem *pItem;
        if (i < 0) {
            pItem = m_oVector650[j];
            j--;
        } else if (j < 0) {
            pItem = m_oVector61C[i];
            i--;
        } else {
            AFloatHudItem *pFirst = m_oVector61C[i];
            AFloatHudItem *pSecond = m_oVector650[j];
            if (pFirst->m_fDistanceSq > pSecond->m_fDistanceSq) {
                pItem = pFirst;
                i--;
            } else {
                pItem = pSecond;
                j--;
            }
        }
        TGUIRectangle oRect(pItem->m_iX, pItem->m_iY, 0, 0);
        ((TGUIScreen *)a_pOwner)->m_pDisplayContext->DrawLabel(&oRect, m_pFont, pItem->m_oColour,
                                                               (const TWCHAR *)pItem->m_pText);
    }
    m_oVector61C.Clear();
    m_iNumItems = 0;
    return TTRUE;
}

// Four words that UpdateItems sets to 0 first and never reads (its only trace
// is this constructor's stores; what it is isn't known).
struct TUnk7F01BE10 {
    TUnk7F01BE10() : m_iUnk0(0), m_iUnk4(0), m_iUnk8(0), m_iUnkC(0) {}

    TINT m_iUnk0; // 0x0
    TINT m_iUnk4; // 0x4
    TINT m_iUnk8; // 0x8
    TINT m_iUnkC; // 0xC
};

// Moves the shown numbers up and counts their time down (freeing the ones
// whose time is up), then sorts the ones in front of the camera and within
// the fog distance into m_oVector650, nearest first, keeping at most 64.
void AFloatHudElement::UpdateItems()
{
    // DEADLOCAL: nothing touches 0x8-0xF of the original's frame; the type and
    // name are guesses.
    TVector2 vUnused;
    TUnk7F01BE10 oUnused;
    TFLOAT fDeltaTime = TKernelInterface::ms_pSingleton->m_pScheduler->m_DeltaTime;
    if (g_oTheApp.m_iPaused == 1)
        fDeltaTime = 0.0f;

    ARenderer *pViewport = ARenderer::ms_pSingleton;
    TFLOAT fMaxDistanceSq = pViewport->m_fFogEnd * pViewport->m_fFogEnd;
    AFreeCamera *pCamera = ACameraManager::GetSingleton()->GetCurrentCamera();
    TVector3 vCameraPos = GetRow3(pCamera->GetMatrix(), BASISVECTOR_TRANSLATION);
    TVector3 vCameraDir = GetRow3(pCamera->GetMatrix(), BASISVECTOR_FORWARD);

    m_oVector650.Clear();
    m_iNumTexts = 0;

    TNodeList<AFloatHudEntry>::Iterator it = m_oShown.Begin();
    TNodeList<AFloatHudEntry>::Iterator itEnd = m_oShown.End();
    while (it != itEnd) {
        AFloatHudEntry *pEntry = it;
        it++;
        pEntry->m_vPosition.y += fDeltaTime * pEntry->m_fRiseSpeed;
        pEntry->m_fTimeLeft -= fDeltaTime;
        if (pEntry->m_fTimeLeft <= 0.0f) {
            m_oShown.Remove(pEntry);
            m_oFree.InsertHead(pEntry);
            continue;
        }

        TVector3 vOffset = pEntry->GetPosition();
        vOffset -= vCameraPos;
        TFLOAT fDistanceSq = vOffset.MagnitudeSq();
        if (fDistanceSq > fMaxDistanceSq)
            continue;
        if (TVector3::DotProduct(vCameraDir, vOffset) <= 0.0f)
            continue;
        if (m_iNumTexts == 64) {
            if (m_oVector650[63]->m_fDistanceSq <= fDistanceSq)
                continue;
            m_oVector650.PopBack();
        }

        TVector3 vScreen = pEntry->GetPosition();
        pViewport->ProjectToScreen(&vScreen);
        pEntry->m_fDistanceSq = fDistanceSq;
        pEntry->m_iX = (TINT16)vScreen.x;
        pEntry->m_iY = (TINT16)vScreen.y;
        pEntry->m_oColour.m_uiAlpha = (TUINT8)((1.0f - fDistanceSq / fMaxDistanceSq) * 255.0f);

        m_oVector650.Push(pEntry);
        m_iNumTexts++;
    }
}

// The original's .rodata repeats UpdateItems's five constants after it (0, 1,
// 255, -1e-6, 1e-6): a similar function the linker stripped.
static TSTRIPPED TUINT8 AFloatHudElement_StrippedAlpha(TFLOAT a_fDistance, TFLOAT a_fMaxDistance)
{
    if (a_fDistance <= 0.0f)
        return 0;
    TFLOAT fAlpha = (1.0f - a_fDistance / a_fMaxDistance) * 255.0f;
    if (fAlpha > -1e-6f && fAlpha < 1e-6f)
        return 0;
    return (TUINT8)fAlpha;
}
