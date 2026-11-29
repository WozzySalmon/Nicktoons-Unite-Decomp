// Unit 0x7F0DF328-0x7F0DFAB0 (was game/Unk7F0DF328.cpp): AGhostGeneric
// (include/game/AGhostGeneric.h, include/game/AGhost.h).

#include <new>
// Nothing here uses these directly, but the original's .rodata has their
// strings after "bad_alloc" (TRenderName.h's "", the message and the two
// HAL names), so the file includes it or a header that does.
#include "toshi/TTextureFactory.h"
#include "game/AGhostGeneric.h"
#include "game/AWeaponGhostMace.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "toshi/TPString8Static.h"

// Pooled string (a TPString8Static fills it in).
static TPString8Static s_strGhostGen = "ghostgen";

// The matrix is the first argument and the model the second; this is a free
// helper in the model's unit (fn_7F05BBDC), not a member of the ghost.
static void Unk7F05BBDC(TMatrix44 &a_rMatrix, AModelInstance *a_pModel) __asm__("fn_7F05BBDC");

TDEFINE_CLASS(AGhostGeneric, AGhost, 0x10000, 16);

AGhostGeneric::AGhostGeneric()
    : AGhost(s_strGhostGen.m_oString)
{
    Unk7F0D6570();
    Unk7F0D65B0();

    {
        TRef<AModelInstance> ref(m_pUnkE0->GetModelInstance());
        AModelInstance *pUnk = ref.Get();
        TString8 sLocator("ch_r_locator");
        m_iUnk404 = pUnk->Unk7F05C1C0(sLocator);
    }

    m_pUnk400 = new AWeaponGhostMace();
    m_pUnk400->Unk7F18BA14((ANTCharEntity *)this);

    TBOOL bUnk = (m_iUnk430 == 3) ? TFALSE : TTRUE;
    m_pUnk400->Unk7F1940D4(bUnk);
    this->AGhostGeneric::Unk7F084708();

    AModelInstance *pModel = m_pUnk400->Unk7F18B468();
    {
        TString8 sSecondLocator("locator_01");
        m_iUnk41C = pModel->Unk7F05C1C0(sSecondLocator);
    }

    m_uiUnk420 = 0x30E62EFF;
    m_fUnk424 = 0.9f;
    m_iUnk414 = 1;
    m_iUnk410 = 0;

    {
        TRef<AModelInstance> ref(m_pUnkE0->GetModelInstance());
        AModelInstance *pUnk = ref.Get();
        pUnk->Unk7F05D948(&AGhostGeneric::Unk7F0DF95C, this);
    }
}

AGhostGeneric::~AGhostGeneric()
{
    delete m_pUnk400;
}

void AGhostGeneric::Unk7F084708()
{
    TMatrix44 mBone, mLocal, mMiddle, mOut, mResult;

    {
        TRef<AModelInstance> ref(m_pUnkE0->GetModelInstance());
        AModelInstance *pUnk = ref.Get();
        pUnk->Unk7F05C214(m_iUnk404, mBone);
    }
    {
        TRef<AModelInstance> ref(m_pUnkE0->GetModelInstance());
        AModelInstance *pUnk = ref.Get();
        pUnk->m_pUnk04->GetLocalMatrixImp(mLocal);
    }

    mResult.Multiply(mLocal, mBone);
    mMiddle = mResult;
    mOut = mMiddle;

    Unk7F05BBDC(mOut, m_pUnk400->Unk7F18B468());
}

// The model's callback (registered in the constructor): a_pArg is the ghost.
void AGhostGeneric::Unk7F0DF95C(void *a_pArg)
{
    static_cast<AGhostGeneric *>(a_pArg)->Unk7F084708();
}

// Inline in the original: emitted after the static initialiser.
inline TINT AGhostGeneric::Unk145()
{
    return 0x10;
}
