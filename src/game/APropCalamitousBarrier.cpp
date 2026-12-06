// Unit 0x7F1277E8-0x7F128C9C: the bomb manager (TUnk7F1277E8) and
// APropCalamitousBarrier (include/game/APropCalamitousBarrier.h).

#include <new>
#include "toshi/TMemory.h"
// This unit's .rodata has TRenderName's "[ERROR] %s is to long..." message
// right after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TString8.h"
#include "toshi/TRef.h"
#include "toshi/TMatrix44.h"
#include "game/TUnk7F1277E8.h"
#include "game/APropBomb.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk7F05EF50.h"
#include "game/AAnimatableObject.h"
#include "game/TUnk7F069E78.h"
#include "game/APropCalamitousBarrier.h"
#include "game/ACameraCollisionEdge.h"

extern TFLOAT Unk7F312518(TINT a_iUnk, TFLOAT a_fUnk) __asm__("fn_7F312518");

extern const TFLOAT lbl_801984D0 __asm__("lbl_801984D0");
extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

TUnk7F1277E8::TUnk7F1277E8()
{
    m_oArray8.m_iCount = 0;
    m_oArray18.m_iCount = 0;
    Unk7F127888();
}

TUnk7F1277E8::~TUnk7F1277E8()
{
    Unk7F1278F4();
}

void TUnk7F1277E8::Unk7F127888()
{
    APropBomb *pBomb = TNULL;
    for (TUINT i = 0; i <= 2; i++) {
        pBomb = static_cast<APropBomb *>(ANTEntityManager::ms_pSingleton->Unk7F080774(&APropBomb::ms_oClass));
        pBomb->m_iUnk250 = i;
        Unk7F127A94(&m_oArray8, &pBomb);
    }
}

void TUnk7F1277E8::Unk7F1278F4()
{
    Unk7F127AB8(&m_oArray8);
    Unk7F127AB8(&m_oArray18);
}

APropBomb *TUnk7F1277E8::Unk7F12792C()
{
    if (Unk7F127AF4(&m_oArray8) == TTRUE)
        return TNULL;

    APropBomb *pBomb = (APropBomb *)*Unk7F127B04(&m_oArray8);
    Unk7F127B14(&m_oArray8);
    Unk7F127A94(&m_oArray18, &pBomb);
    return pBomb;
}

void TUnk7F1277E8::Unk7F127998(APropBomb *a_pBomb)
{
    a_pBomb->Unk93();

    TUnk7F127B34 oBegin;
    TUnk7F127B34 oEnd;
    oBegin.Unk7F127B34(&m_oArray18);
    oEnd.Unk7F127B48(&m_oArray18);
    do {
        APropBomb *pBomb = oBegin.m_pArray->m_apEntities[oBegin.m_iIndex];
        if (pBomb->m_iUnk250 == a_pBomb->m_iUnk250) {
            TUnk7F127B34 oRemoved;
            oRemoved.Unk7F127B5C(&m_oArray18, &oBegin);
            break;
        }
        oBegin.m_iIndex++;
    } while (oBegin.m_iIndex != oEnd.m_iIndex || oBegin.m_pArray != oEnd.m_pArray);
    Unk7F127A94(&m_oArray8, &a_pBomb);
}

void TUnk7F1277E8::Unk7F127A94(TUnk7F1277E8Array *a_pArray, APropBomb **a_ppEntity)
{
    a_pArray->m_apEntities[a_pArray->m_iCount] = *a_ppEntity;
    a_pArray->m_iCount = a_pArray->m_iCount + 1;
}

void TUnk7F1277E8::Unk7F127AB8(TUnk7F1277E8Array *a_pArray)
{
    for (TINT i = 0; i < a_pArray->m_iCount; i++)
        a_pArray->m_apEntities[i] = TNULL;
    a_pArray->m_iCount = 0;
}

TBOOL TUnk7F1277E8::Unk7F127AF4(TUnk7F1277E8Array *a_pArray)
{
    return a_pArray->m_iCount == 0;
}

TINT *TUnk7F1277E8::Unk7F127B04(TUnk7F1277E8Array *a_pArray)
{
    return &a_pArray->m_iCount + a_pArray->m_iCount;
}

void TUnk7F1277E8::Unk7F127B14(TUnk7F1277E8Array *a_pArray)
{
    TINT i = a_pArray->m_iCount - 1;
    a_pArray->m_iCount = i;
    a_pArray->m_apEntities[i] = TNULL;
}

TUnk7F127B34 *TUnk7F127B34::Unk7F127B34(TUnk7F1277E8Array *a_pArray)
{
    m_iIndex = 0;
    m_pArray = a_pArray;
    return this;
}

TUnk7F127B34 *TUnk7F127B34::Unk7F127B48(TUnk7F1277E8Array *a_pArray)
{
    TINT i = a_pArray->m_iCount;
    TUnk7F127B34 *p = this;
    p->m_pArray = a_pArray;
    p->m_iIndex = i;
    return p;
}

TUnk7F127B34 *TUnk7F127B34::Unk7F127B5C(TUnk7F1277E8Array *a_pArray, TUnk7F127B34 *a_pCursor)
{
    for (TINT i = a_pCursor->m_iIndex; i < a_pArray->m_iCount - 1; i++)
        a_pArray->m_apEntities[i] = a_pArray->m_apEntities[i + 1];
    a_pArray->m_apEntities[a_pArray->m_iCount - 1] = TNULL;
    a_pArray->m_iCount = a_pArray->m_iCount - 1;
    m_iIndex = a_pCursor->m_iIndex;
    m_pArray = a_pArray;
    return this;
}

TDEFINE_CLASS(APropCalamitousBarrier, AWorldPropAnimated, 0x10000, 16);

APropCalamitousBarrier::APropCalamitousBarrier()
    : m_iUnk170(0), m_fUnk17C(0.0f), m_fUnk180(0.5f), m_fUnk184(1.0f), m_fUnk174(0.0f), m_fUnk178(1.0f)
{
    for (TINT i = 0; i < 3; i++)
        m_aModels19C[i] = TNULL;
}

APropCalamitousBarrier::~APropCalamitousBarrier()
{
    for (TINT i = 0; i < 3; i++) {
        if (m_aModels19C[i]) {
            AModelInstance *pModel = m_aModels19C[i].Get();
            m_aModels19C[i] = TNULL;
            lbl_801958A0->Unk7F05F410(pModel);
        }
    }
}

void APropCalamitousBarrier::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);

    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        oModel->Unk7F05C808();
    }
    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        oModel->Unk7F05C010(1);
    }
    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        oModel->Unk7F05CD80(1);
    }
    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        if (oModel->Unk7F05C5C4() == 1) {
            TRef<AModelInstance> oSecond = m_pAnimD0->GetModelRef();
            oSecond->Unk7F05CEC8(0, 0);
        }
    }

    m_fUnk178 = 1.0f;
    a_pProperties->Unk7F069C10(m_fUnk178, "FadeCycleTime");
    m_fUnk180 = 0.5f;
    a_pProperties->Unk7F069C10(m_fUnk180, "AlphaRangeMin");
    m_fUnk184 = 1.0f;
    a_pProperties->Unk7F069C10(m_fUnk184, "AlphaRangeMax");

    TFLOAT fU = 0.0f;
    TFLOAT fV = 0.0f;
    a_pProperties->Unk7F069C10(fU, "UVScroll1_U");
    a_pProperties->Unk7F069C10(fV, "UVScroll1_V");
    m_oUnk188.Set(fU, fV);

    TPString8 oName;
    TString8 oFormat((T2Allocator *)TNULL);
    for (TINT i = 2; i <= 4; i++) {
        oFormat.Format("Model%d", i);
        if (a_pProperties->Unk7F069F8C(oName, oFormat) && oName.GetString8().Length() > 0 &&
            m_aModels19C[i - 2] == TNULL) {
            m_aModels19C[i - 2] = lbl_801958A0->Unk7F05F25C(oName.GetString8());
            m_aModels19C[i - 2]->Unk7F05BBDC(TMatrix44::IDENTITY);
            m_aModels19C[i - 2]->Unk7F05C808();
            m_aModels19C[i - 2]->Unk7F05C010(1);
            m_aModels19C[i - 2]->Unk7F05CD80(1);
            if (m_aModels19C[i - 2]->Unk7F05C5C4() == 1)
                m_aModels19C[i - 2]->Unk7F05CEC8(0, 0);
        }
        fU = 0.0f;
        fV = 0.0f;
        oFormat.Format("UVScroll%d_U", i);
        a_pProperties->Unk7F069C10(fU, oFormat);
        oFormat.Format("UVScroll%d_V", i);
        a_pProperties->Unk7F069C10(fV, oFormat);
        m_aUnk1A8[i - 2].Set(fU, fV);
    }
}

void APropCalamitousBarrier::Unk7F084654()
{
    ANTWorldEntityAnimated::Unk7F084654();

    {
        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        TMatrix44 mTransform = Unk7F083F24();
        oModel->Unk7F05BBDC(mTransform);
    }
    for (TINT i = 0; i < 3; i++) {
        if (m_aModels19C[i]) {
            TMatrix44 mOther = Unk7F083F24();
            m_aModels19C[i]->Unk7F05BBDC(mOther);
        }
    }
}

void APropCalamitousBarrier::Unk7F08467C(ANTWorldEntity *a_pUnk, void *a_pUnk2)
{
    if (m_iUnk170 == 0) {
        m_iUnk170 = 1;
        m_fUnk174 = 0.0f;
    }
}

void APropCalamitousBarrier::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    TFLOAT fMaxAlpha;
    switch (m_iUnk170) {
    case 1: {
        m_fUnk174 += a_fDeltaTime;
        if (!(m_fUnk174 < 2.0f)) {
            for (TINT i = 0; i < 3; i++) {
                if (m_aModels19C[i])
                    m_aModels19C[i]->Unk7F05C010(0);
            }
            m_iUnk170 = 2;
            Unk7F084614();
            Unk7F0823C4(TFALSE);
            return;
        } else {
            fMaxAlpha = 1.0f - m_fUnk174 * 0.5f;
        }
        break;
    }
    case 2:
        return;
    default:
        fMaxAlpha = 1.0f;
        break;
    }

    if (m_ucUnkB8 & 0x10) {
        m_fUnk17C += a_fDeltaTime;
        TFLOAT fAlpha = (Unk7F312518(0x10, m_fUnk17C * lbl_801984D0 * m_fUnk178) + 1.0f) * 0.5f *
                            (m_fUnk184 - m_fUnk180) + m_fUnk180;
        if (fAlpha > fMaxAlpha)
            fAlpha = fMaxAlpha;

        TRef<AModelInstance> oModel = m_pAnimD0->GetModelRef();
        oModel->Unk7F05C808();
        oModel->Unk7F05C5A0(fAlpha);
        if (oModel->Unk7F05C5C4() == 1) {
            m_oUnk188.Unk7F1F6ED4(a_fDeltaTime);
            oModel->Unk7F05CFAC(0, 0, m_oUnk188.m_fUnk0, m_oUnk188.m_fUnk4);
        }
        for (TINT i = 0; i < 3; i++) {
            if (m_aModels19C[i]) {
                m_aModels19C[i]->Unk7F05C5A0(fAlpha);
                if (m_aModels19C[i]->Unk7F05C5C4() == 1) {
                    m_aUnk1A8[i].Unk7F1F6ED4(a_fDeltaTime);
                    m_aModels19C[i]->Unk7F05CFAC(0, 0, m_aUnk1A8[i].m_fUnk0, m_aUnk1A8[i].m_fUnk4);
                }
            }
        }
    }
}
