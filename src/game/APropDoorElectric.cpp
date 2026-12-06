// Unit 0x7F14152C-0x7F142168 (was game/Unk7F14152C.cpp): APropDoorElectric
// (include/game/APropDoorElectric.h).

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TMath.h"
#include "toshi/TMemory.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AModelInstance.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/APropDoorElectric.h"

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");
extern const TCHAR *lbl_800B819C[] __asm__("lbl_800B819C");


// The beam state's destructors are inline here (out of line in
// game/AWalkerShield.cpp, which has their vtables).
inline TUnk7F1F6A24::~TUnk7F1F6A24() {}
inline TUnk7F1F6C94::~TUnk7F1F6C94() {}

static const TFLOAT s_afOffsets[3] = {-0.8f, -2.4f, -3.8f};
static const TFLOAT s_fNegOne = -1.0f;

TUnk7F1415D0::TUnk7F1415D0() : m_oState(1.0f / 15.0f)
{

    for (TINT i = 0; i < 3; i++) {
        TFLOAT fFirst = 0.0f;
        TFLOAT fSecond = (TFLOAT)i * (1.0f/3.0f);
        m_oState.Add(fFirst, fSecond);
    }
}

TUnk7F1415D0::~TUnk7F1415D0()
{
    AModelInstance *pModel = m_oModel;
    if (pModel) {
        m_oModel = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }

}

void TUnk7F1415D0::Unk7F141738(TINT a_iIndex)
{
    TUnk7F05EF50 *pManager = lbl_801958A0;
    {
        TString8 oName(lbl_800B819C[a_iIndex]);
        AModelInstance *pModel = pManager->Unk7F05F25C(oName);
        m_oModel = pModel;
    }

    m_oModel->Unk7F05C808();
    m_oModel->m_uiUnk14 |= 0x10;
    m_oModel->Unk7F05CEC8(0, 0);
    m_oModel->Unk7F05C010(1);
    TUnk7F1F6C94 *pState = &m_oState;
    pState->SetIndex(a_iIndex);
    pState->SetElapsed((TFLOAT)a_iIndex * 0.0222222246f);
}

void TUnk7F1415D0::Unk7F141884(TMatrix44 &a_rMatrix)
{
    m_oModel->Unk7F05BBDC(a_rMatrix);

    TFLOAT fZero = 1.0f;
    TVector4 oVec = a_rMatrix.AsBasisVector4(BASISVECTOR_RIGHT);
    oVec.w = fZero;
    m_oModel->Unk7F05D584(oVec);
}

void TUnk7F1415D0::Unk7F1418F4(TVector4 &a_rOut)
{
    m_oModel->Unk7F05BEC0(a_rOut);
}

void TUnk7F1415D0::Unk7F141918(TVector4 &a_rVector)
{
    m_oModel->Unk7F05BF24();
}

void TUnk7F1415D0::Unk7F14193C(TFLOAT a_fUnk)
{
    if (m_oModel->m_uiUnk14 & 1) {
        TUnk7F1F6C94 *pState = &m_oState;
        TINT iOldIndex = pState->m_iIndex;
        pState->TUnk7F1F6C94::Unk7F1F6ED4(a_fUnk);
        m_oModel->Unk7F05CFAC(0, 0, pState->m_fUnk0, pState->m_fUnk4);

        if (iOldIndex != pState->m_iIndex && ARandom::GetSingleton()->m_oRandom.GetInt(2) == 0) {
            TVector4 oVec = m_oModel->m_vUnk40;
            TVector3 &v = oVec.AsVector3();
            v.x = -v.x;
            v.y = -v.y;
            v.z = -v.z;
            m_oModel->Unk7F05D584(oVec);
        }
    }
}

void TUnk7F1415D0::Unk7F141A18()
{
    m_oModel->Unk7F05D8B4();
}

void TUnk7F1415D0::Unk7F141A3C()
{
    m_oModel->Unk7F05C010(0);
}

TDEFINE_CLASS(APropDoorElectric, AWorldPropStatic, 0x10000, 16);

APropDoorElectric::APropDoorElectric()
{
    m_iUnk1AC = 0;

    for (TINT i = 0; i < 3; i++)
        m_aUnk110[i].Unk7F141738(i);
}

APropDoorElectric::~APropDoorElectric()
{
}

void APropDoorElectric::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk1AC == 0)
        Unk7F141C54();
}

void APropDoorElectric::Unk7F141C54()
{
    m_iUnk1AC = 1;

    if (m_pUnk20)
        delete m_pUnk20;
    m_pUnk20 = TNULL;

    TUnk7F1415D0 *pUnk = m_aUnk110;
    for (TINT iUnk = 3; iUnk != 0; iUnk--) {
        pUnk->Unk7F141A3C();
        const TVector4 &rZero = TVector4::VEC_ZERO;
        TVector4 v = rZero;
        pUnk->Unk7F141918(v);
        ASoundManager::ms_pSingleton->Unk7F03CE84(0xA9, v.AsVector3(), s_fNegOne);
        pUnk++;
    }
}

void APropDoorElectric::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    ANTWorldEntity::Unk7F0828CC(a_pProperties);
    TUnk7F13ED24 *pBase = static_cast<TUnk7F13ED24 *>(this);
    pBase->TUnk7F13ED24::Unk7F0828CC(a_pProperties);
}

void APropDoorElectric::Unk7F083FF4(const TMatrix44 &a_rcTransform)
{
    AWorldPropStatic::Unk7F083FF4(a_rcTransform);

    {
        TMatrix44 oMatrix = a_rcTransform;
        for (TINT i = 0; i < 3; i++) {
            oMatrix.GetTranslation().y += s_afOffsets[i];
            m_aUnk110[i].Unk7F141884(oMatrix);
        }
    }

    TVector4 v = ms_vUnk;
    TMatrix44::RotateVector(v, a_rcTransform, v);
    v.x = TMath::Abs(v.x);
    v.y = TMath::Abs(v.y);
    v.z = TMath::Abs(v.z);

    Unk7F084790(&v, 0);
    Unk7F0827A0();
    m_pUnk20->m_vUnk20 = v;
}

void APropDoorElectric::Unk7F084118(const TVector4 &a_rcPosition)
{
    AWorldPropStatic::Unk7F084118(a_rcPosition);

    for (TINT i = 0; i < 3; i++) {
        TVector4 v = a_rcPosition;
        v.y += s_afOffsets[i];
        m_aUnk110[i].Unk7F1418F4(v);
    }
}

void APropDoorElectric::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropStatic::Unk7F082B5C(a_fDeltaTime);

    if (m_ucUnkB8 & 0x10) {
        for (TINT i = 0; i < 3; i++)
            m_aUnk110[i].Unk7F14193C(a_fDeltaTime);
    }
}

void APropDoorElectric::Unk7F083414(void *a_pUnk, TINT a_iCount)
{
    ANTWorldEntityStaticMesh::Unk7F083414(a_pUnk, a_iCount);

    if (m_iUnk1AC == 0 && (m_ucUnkB8 & 0x10)) {
        for (TINT i = 0; i < 3; i++)
            m_aUnk110[i].Unk7F141A18();
    }
}

const TVector4 APropDoorElectric::ms_vUnk(2.05178f, 2.7158f, 0.555995f, 1.0f);
