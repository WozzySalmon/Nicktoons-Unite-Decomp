// Unit 0x7F2B9E7C-0x7F2BA68C: the GameCube renderer, TRenderGCInterface
// (include/toshi/TRenderGCInterface.h).

#include <new>
#include "toshi/TRenderGCInterface.h"
#include "toshi/TViewport.h"
// The original's .rodata has "" and "[ERROR] %s is to long..." after
// "bad_alloc" (the "" hides in the padding): TRenderName.h's inline SetName
// writes them. Including it puts our vtable and class name at the same
// offsets.
#include "toshi/TRenderName.h"
#include "dolphin/gx.h"

// Helpers in other units, called directly by the renderer's code. Their
// names are addresses because no Toshi decompilation gives them one.
extern void Unk7F2B3458(void *) __asm__("fn_7F2B3458");
extern void Unk80041DFC(void) __asm__("fn_80041DFC");
extern void Unk80041F0C(void) __asm__("fn_80041F0C");
extern TINT lbl_80196138 __asm__("lbl_80196138");

TDEFINE_CLASS(TRenderGCInterface, TRenderInterface, 0x10000, 16);

TRenderGCInterface::TRenderGCInterface()
    : m_p6B4(TNULL)
{
}

TRenderGCInterface::~TRenderGCInterface()
{
    Unk11();
}

TINT TRenderGCInterface::Unk10()
{
    if (TRenderInterface::Unk10() != 0) {
        m_p6B4 = new TUnk7F2B5658();
        return 1;
    }
    return 0;
}

TINT TRenderGCInterface::Unk11()
{
    if (IsCreated() == 0)
        return 1;

    FlushDyingResources();
    Unk36();
    if (m_p6B4 != TNULL)
        m_p6B4->Unk7F2B5790(3);
    m_p6B4 = TNULL;
    Unk04();
    return TRenderInterface::Unk11();
}

TINT TRenderGCInterface::Unk27() { return 0; }

TINT TRenderGCInterface::Unk03()
{
    m_oMode6A0.m_ui04 = lbl_800E8550.m_uUnk1C;
    m_oMode6A0.m_ui00 = lbl_800E8550.m_uUnk18;
    m_uiUnk14 = 1;
    return 1;
}

TINT TRenderGCInterface::Unk04()
{
    if (IsDisplayCreated() == 0)
        return 1;
    return TRenderInterface::Unk04();
}

TINT TRenderGCInterface::Unk05()
{
    TRenderInterface::Unk05();
    return 1;
}

void TRenderGCInterface::Unk7F2BA138() { Unk8003A67C(); }

TINT TRenderGCInterface::Unk06()
{
    if (TRenderInterface::Unk06() == 1) {
        m_uiUnk0C = 1;
        lbl_80196138 = 1;

        TUnk7F2BA158 oData;

        ((TGenericEmitter *)((TUINT8 *)this + 0x16C))->Throw(&oData);
        Unk80041DFC();
    }
    return 1;
}

TINT TRenderGCInterface::Unk07()
{
    TUnk7F2BA1AC oData;

    ((TGenericEmitter *)((TUINT8 *)this + 0x178))->Throw(&oData);
    Unk80041F0C();
    m_uiUnk0C = 0;
    TRenderInterface::Unk07();
    return 1;
}

TRenderDevice *TRenderGCInterface::GetCurrentDevice() { return TNULL; }

TRenderDisplayMode *TRenderGCInterface::Unk09() { return (TRenderDisplayMode *)&m_oMode6A0; }

void *TRenderGCInterface::Unk22() { return new TUnk7F2BD170; }

void TRenderGCInterface::Unk23(void *a_pUnk)
{
    TUnk7F2BA23C *p = (TUnk7F2BA23C *)a_pUnk;
    p->Unk02(p);
    if (p != TNULL)
        p->Unk00(3);
}

void *TRenderGCInterface::CreateRenderContext() { return new TUnk7F2B3F60(this); }

void TRenderGCInterface::ConnectDefaultViewportHandlers(void *a_pViewport)
{
    TRenderInterface::ConnectDefaultViewportHandlers(a_pViewport);
}

TModel *TRenderGCInterface::CreateModel(const TCHAR *a_szName, TINT a_iUnk)
{
    TUnk7F2BCCAC *p = new TUnk7F2BCCAC();
    if (p != TNULL && p->Unk00((TINT)a_szName, a_iUnk) == 0) {
        p->Unk02();
        return TNULL;
    }
    return (TModel *)p;
}

TModel *TRenderGCInterface::CreateModel2(void *a_pUnk, TINT a_iUnk)
{
    TUnk7F2BCCAC *p = new TUnk7F2BCCAC();
    TUnk7F2BCCAC *pResult = p;
    if (p->Unk01((TINT)a_pUnk, a_iUnk) == 0) {
        p->Unk02();
        pResult = TNULL;
    }
    return (TModel *)pResult;
}

TModel *TRenderGCInterface::CreateModelTRB(const TCHAR *a_szName, TINT a_iUnk)
{
    TUnk7F2BCCAC *p = new TUnk7F2BCCAC();
    TUnk7F2BCCAC *pResult = p;
    if (p->Unk7F2BCE00((TINT)a_szName, a_iUnk) == 0) {
        p->Unk02();
        pResult = TNULL;
    }
    return (TModel *)pResult;
}

void TRenderGCInterface::Unk33() {}

void TRenderGCInterface::Unk34() {}

void Unk7F2BA4B0(TUnk30 *a_pOut, const TMatrix44 *a_pMatrix)
{
    for (TINT i = 0; i <= 2; i++) {
        for (TINT j = 0; j < 4; j++)
            *((TFLOAT *)a_pOut + i * 4 + j) = *((const TFLOAT *)a_pMatrix + i + j * 4);
    }
    a_pOut->m_af[4] = -a_pOut->m_af[4];
    a_pOut->m_af[5] = -a_pOut->m_af[5];
    a_pOut->m_af[6] = -a_pOut->m_af[6];
    a_pOut->m_af[7] = -a_pOut->m_af[7];
    a_pOut->m_af[8] = -a_pOut->m_af[8];
    a_pOut->m_af[9] = -a_pOut->m_af[9];
    a_pOut->m_af[10] = -a_pOut->m_af[10];
    a_pOut->m_af[11] = -a_pOut->m_af[11];

}
void TRenderGCInterface::Unk7F2BA554()
{
    TGenericDList::TNode *pNode = m_oList6B8.Begin();
    TGenericDList::TNode *pEnd = m_oList6B8.End();

    if (pNode != pEnd) {
        do {
            Unk7F2B3458(pNode);
            pNode = pNode->m_pNext;
        } while (pNode != pEnd);
    }
}
