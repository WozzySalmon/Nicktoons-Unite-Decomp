// Unit 0x7F132904-0x7F1339CC: APropPortal (include/game/APropPortal.h).

#include <new>
// The original's .rodata has TRenderName.h's "[ERROR] %s is to long..."
// string between "bad_alloc" and the portal's strings.
#include "toshi/TRenderName.h"
#include "game/APropPortal.h"
#include "game/ACameraCollisionEdge.h"
#include "game/TUnk7F05EF50.h"
#include "game/TUnk7F069E78.h"
#include "game/TUnk7F1337D8.h"
#include "game/AAnimatableObject.h"
#include "toshi/TStringManager.h"
#include "toshi/TPString8.h"
#include "toshi/TRef.h"

extern TUnk7F05EF50 *lbl_801958A0 __asm__("lbl_801958A0");

TDEFINE_CLASS(APropPortal, AWorldPropAnimated, 0x10000, 16);

APropPortal::APropPortal()
    : AWorldPropAnimated(TPString8::Create(TUnk80196050::GetTPString8Pool(), "fx_portal")),
      m_fUnk170(0.0f),
      m_iUnk174(0),
      m_oUnk178(-0.75f, 0.0f)
{
    m_fUnk190 = 0.0f;
    m_iUnk194 = 2;

    TUnk7F05EF50 *pManager = lbl_801958A0;
    {
        TString8 strModel("fx_portal_02");
        m_refUnk18C = pManager->Unk7F05F25C(strModel);
    }
    m_refUnk18C->Unk7F05BBDC(TMatrix44::IDENTITY);
    m_refUnk18C->Unk7F05C808();
    m_refUnk18C->Unk7F05C010(1);
    m_refUnk18C->Unk7F05CD80(1);

    m_strUnk8 = "portal";
}

APropPortal::~APropPortal()
{
    if (m_refUnk18C) {
        AModelInstance *pModel = m_refUnk18C.Get();
        m_refUnk18C = TNULL;
        lbl_801958A0->Unk7F05F410(pModel);
    }
}

void APropPortal::Unk7F0828CC(TUnk7F069E78 *a_pProperties)
{
    AWorldPropAnimated::Unk7F0828CC(a_pProperties);

    TVector4 vScale(0.1f, 0.1f, 0.1f, 1.0f);
    Unk7F082B04(vScale);
    Unk7F0827A0();

    TFLOAT fScale = 1.0f;
    if (a_pProperties->Unk7F069C10(fScale, "Scale") && fScale != 1.0f) {
        {
            TRef<AModelInstance> ref(m_pAnimD0->GetModelInstance());
            ref->m_vUnk20.Set(fScale, fScale, fScale, 1.0f);
        }
        if (m_refUnk18C.Get())
            m_refUnk18C->m_vUnk20.Set(fScale, fScale, fScale, 1.0f);
    }

    TPString8 strType;
    if (a_pProperties->Unk7F069F8C(strType, "Type")) {
        if (TStringManager::String8CompareNoCase("ghost", strType.GetString8()) == 0) {
            m_iUnk174 = 1;
            {
                TRef<AModelInstance> ref(m_pAnimD0->GetModelInstance());
                ref->Unk7F05D9BC(1, 0.0f);
            }
            if (m_refUnk18C.Get())
                m_refUnk18C->Unk7F05C010(0);
        } else if (TStringManager::String8CompareNoCase("reality", strType.GetString8()) == 0) {
            m_iUnk174 = 0;
        }
    }

    m_pUnk20->m_vUnk20 = vScale;
}

void APropPortal::Unk7F084654()
{
    ANTWorldEntityAnimated::Unk7F084654();

    {
        TRef<AModelInstance> ref(m_pAnimD0->GetModelInstance());
        TMatrix44 m = Unk7F083F24();
        ref->Unk7F05BBDC(m);
    }
    {
        TRef<AModelInstance> ref(m_pAnimD0->GetModelInstance());
        TINT iGhost;
        if (m_iUnk174 == 1) {
            ref = m_pAnimD0->GetModelInstance();
            iGhost = 1;
        } else {
            ref = m_pAnimD0->GetModelInstance();
            iGhost = 0;
        }
        ref->Unk7F05CEC8(0, iGhost);
    }
    {
        TRef<AModelInstance> ref(m_pAnimD0->GetModelInstance());
        ref->Unk7F05C808();
    }
    {
        TRef<AModelInstance> ref(m_pAnimD0->GetModelInstance());
        ref->Unk7F05CD80(1);
    }
    if (m_refUnk18C.Get()) {
        TMatrix44 m2 = Unk7F083F24();
        m_refUnk18C->Unk7F05BBDC(m2);
    }
    Unk7F08461C(1);
}

void APropPortal::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AWorldPropAnimated::Unk7F082B5C(a_fDeltaTime);

    m_fUnk170 += a_fDeltaTime;
    if (m_ucUnkB8 & 0x10) {
        TUnk7F1F6E64 *pEffect = &m_oUnk178;
        pEffect->Unk7F1F6ED4(a_fDeltaTime);
        {
            TRef<AModelInstance> ref(m_pAnimD0->GetModelInstance());
            TINT iGhost;
            if (m_iUnk174 == 1) {
                ref = m_pAnimD0->GetModelInstance();
                iGhost = 1;
            } else {
                ref = m_pAnimD0->GetModelInstance();
                iGhost = 0;
            }
            ref->Unk7F05CFAC(0, iGhost, pEffect->m_fUnkC, pEffect->m_fUnkC);
        }
        if (m_refUnk18C.Get()) {
            TMatrix44 m = Unk7F083F24();
            m.Unk7F293358(-m_fUnk170 * 6.2831855f * 0.25f);
            m_refUnk18C->Unk7F05BBDC(m);
        }
    }

    switch (m_iUnk194) {
    case 0:
        m_fUnk190 += a_fDeltaTime;
        if (!(m_fUnk190 < 0.25f)) {
            m_iUnk194 = 4;
            m_fUnk190 = 0.0f;
            return;
        }
        Unk7F1336C4(m_fUnk190 * 5.2f);
        return;
    case 4:
        m_fUnk190 += a_fDeltaTime;
        if (!(m_fUnk190 < 0.1f))
            m_iUnk194 = 2;
        Unk7F1336C4(1.3f - m_fUnk190 * 2.9999995f);
        return;
    case 1:
        m_fUnk190 += a_fDeltaTime;
        if (!(m_fUnk190 < 0.25f)) {
            m_iUnk194 = 3;
            Unk7F08461C(0);
            return;
        }
        Unk7F1336C4(1.3f - m_fUnk190 * 5.2f);
        return;
    case 5:
        m_fUnk190 += a_fDeltaTime;
        if (!(m_fUnk190 < 0.1f)) {
            m_iUnk194 = 1;
            m_fUnk190 = 0.0f;
            return;
        }
        Unk7F1336C4(m_fUnk190 * 2.9999995f + 1.0f);
        return;
    default:
        Unk7F1336C4(1.0f);
        return;
    }
}

void APropPortal::Unk7F08461C(TINT a_iUnk)
{
    ANTWorldEntityAnimated::Unk7F08461C(a_iUnk);
    if (m_iUnk174 != 1 && m_refUnk18C.Get())
        m_refUnk18C->Unk7F05C010(a_iUnk);
}

void APropPortal::Unk7F1336C4(TFLOAT a_fScale)
{
    TRef<AModelInstance> ref(m_pAnimD0->GetModelInstance());
    ref->m_vUnk20.Set(a_fScale, a_fScale, a_fScale, 1.0f);
    if (m_refUnk18C.Get())
        m_refUnk18C->m_vUnk20.Set(a_fScale, a_fScale, a_fScale, 1.0f);
}

TBOOL APropPortal::Unk5(TINT a_iUnk, void *a_pUnk)
{
    TUnk7F1337D8 *pMessage = (TUnk7F1337D8 *)a_pUnk;
    if (a_iUnk == 10) {
        if (TStringManager::String8CompareNoCase(pMessage->m_pUnk0C, "open") == 0) {
            Unk7F133878();
            return TTRUE;
        }
        if (TStringManager::String8CompareNoCase(pMessage->m_pUnk0C, "close") == 0) {
            Unk7F1338C4();
            return TTRUE;
        }
    }
    return ANTWorldEntityAnimated::Unk5(a_iUnk, a_pUnk);
}

void APropPortal::Unk7F133878()
{
    m_iUnk194 = 0;
    m_fUnk190 = 0.0f;
    Unk7F08461C(1);
}

void APropPortal::Unk7F1338C4()
{
    m_iUnk194 = 5;
    m_fUnk190 = 0.0f;
}
