// Unit 0x7F11399C-0x7F11A790: ACalamitous (include/game/ACalamitous.h),
// the final boss with four turrets and four shields.

#include <new>
// The original's .rodata has this header's "[ERROR]" message and the HAL
// names between "bad_alloc" and this unit's strings.
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/ACalamitous.h"
#include "game/ACalamitousTurret.h"
#include "game/ACalamitousCollisionEntity.h"
#include "game/ANTEntityManager.h"
#include "game/TUnk7F074AB4.h"
#include "game/AShield.h"
#include "game/AShieldCalamitous.h"
#include "game/AShieldCalamitousCrocker.h"
#include "game/AShieldCalamitousPlankton.h"
#include "game/AShieldCalamitousVlad.h"
#include "game/ACalamitousBehaviour.h"
#include "game/ACalamitousSchedule.h"
#include "game/AAIBehaviour.h"
#include "game/AAISchedule.h"
#include "game/TUnk80195C20.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/ALetterBoxHudElement.h"
#include "game/TUnk80195AE0.h"
#include "game/TUnk80195D14.h"
#include "game/APlayerEntity.h"
#include "game/ARandom.h"
#include "game/ASoundManager.h"
#include "toshi/TStringManager.h"
#include "game/TUnk7F0C4380.h"
#include "game/TUnk7F11A3C0.h"
#include "toshi/TMemory.h"
#include "toshi/TRandom.h"
#include "toshi/TMath.h"

TClass ACalamitous::ms_oClass("ACalamitous", &AEnemyBoss::ms_oClass, ACalamitous::CreateTObject, ACalamitous::CreateTObjectInPlace,
                              ACalamitous::InitialiseClass, ACalamitous::DeinitialiseClass, 0x10000, sizeof(ACalamitous), 16);

// The pooled strings at 0x80129D0C..0x80129DA8, built in this unit's
// static initialiser.
TPString8Static s_strACalamitousBoss("calamitousboss");
TPString8Static s_strACalamitousVladIn("Vlad_In");
TPString8Static s_strACalamitousVladOut("Vlad_Out");
TPString8Static s_strACalamitousPlanktonIn("Plankton_In");
TPString8Static s_strACalamitousPlanktonOut("Plankton_Out");
TPString8Static s_strACalamitousCrockerIn("Crocker_In");
TPString8Static s_strACalamitousCrockerOut("Crocker_Out");
TPString8Static s_strACalamitousCalamitousIn("Calamitous_In");
TPString8Static s_strACalamitousCalamitousOut("Calamitous_Out");
TPString8Static s_strACalamitousB1("calamitousb1");
TPString8Static s_strACalamitousB2("calamitousb2");
TPString8Static s_strACalamitousB3("calamitousb3");
TPString8Static s_strACalamitousB4("calamitousb4");
TPString8Static s_strACalamitousInteraction("Interaction");

// Written out rather than TDEFINE_CLASS: the constructor and destructor sit
// between the create functions and the initialise functions in this unit.
TClass *ACalamitous::GetClass() const { return &ms_oClass; }
TObject *ACalamitous::CreateTObject() { return new ACalamitous(); }
TObject *ACalamitous::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ACalamitous(); }

void Unk7F1E291C(void *a_pOut, TINT a_iFlag) __asm__("fn_7F1E291C");
void Unk7F1E98E8(void *a_pOut, TINT a_iFlag) __asm__("_._12TUnk7F1E939C");
void Unk7F28FBE8(TFLOAT *a_pValue) __asm__("fn_7F28FBE8");
TINT Unk7F113A34(TINT a_iUnk);
TINT Unk7F118A0C(TINT a_iUnk);
TINT Unk7F118A38(TINT a_iUnk);

ACalamitous::ACalamitous()
    : AEnemyBoss(s_strACalamitousBoss.m_oString)
{
    // Not decompiled yet past the base constructor: the original is 0xD94 bytes.
}

ACalamitous::~ACalamitous()
{
    for (TINT i = 0; i < 4; i++) {
        if (m_apShield[i])
            delete m_apShield[i];
        if (m_apTurret[i])
            delete m_apTurret[i];
    }
    m_pCollision854 = TNULL;
    Unk7F1E291C(&m_aUnk560, 2);
    Unk7F1E98E8(&m_aUnk500, 2);
}

TINT Unk7F113A34(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 8: return 2;
    case 0x17: return 1;
    default: return 8;
    }
}

void ACalamitous::Unk7F1153D0(void *a_pArg)
{
    static_cast<ACalamitous *>(a_pArg)->Unk7F084708();
}

void ACalamitous::InitialiseClass() {}
void ACalamitous::DeinitialiseClass() {}

TINT Unk7F118A0C(TINT a_iUnk)
{
    switch (a_iUnk) {
    case 8: return 2;
    case 0x17: return 3;
    default: return 1;
    }
}

TINT Unk7F118A38(TINT a_iUnk)
{
    TINT iValue = Unk7F113A34(a_iUnk);
    return iValue - TUnk80195AE0::ms_pSingleton->Unk7F0C4794(a_iUnk);
}

void ACalamitous::Unk7F118A78(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x2E0 bytes.
}

ACalamitousTurret *ACalamitous::Unk7F11A3B0(TINT a_iUnk)
{
    return m_apTurret[a_iUnk];
}

void ACalamitous::Unk7F11A3C0(TINT a_iUnk)
{
    // The entity's words at 0x3C and 0x40 hold object pointers here, but
    // APropStamper reads 0x3C as a type number (1 or 2). ANTWorldEntity.h
    // keeps an int and a byte array there until the fields are understood,
    // so this function casts.
    TUnk7F11A3C0Node *pNode = (TUnk7F11A3C0Node *)m_iUnk3C;
    if (pNode && pNode->m_iUnk20 == 5)
        pNode->Unk9(a_iUnk);
    pNode = *(TUnk7F11A3C0Node **)m_aUnk40;
    if (pNode && pNode->m_iUnk20 == 5)
        pNode->Unk9(a_iUnk);
}

TINT ACalamitous::Unk145() { return 0x1A; }

TVector4 ACalamitous::Unk7F0847A8()
{
    return m_vecUnk440;
}

TFLOAT ACalamitous::Unk7F0C3D00() { return m_fUnk85C; }

TINT ACalamitous::Unk7F0C0840()
{
    return m_fUnk858 == 0.0f;
}

void Unk7F1EA844(void *a_pOut) __asm__("Unk7F1EA844__12TUnk7F1E939C");
// The sign of a_fValue (-1, 0 or 1).
TFLOAT Unk7F28FCE8(TFLOAT a_fValue) __asm__("fn_7F28FCE8");
void *Unk7F0835F0(TPooledString8 **a_ppString) __asm__("fn_7F0835F0");

void ACalamitous::Unk7F117F2C()
{
    m_apTurret[m_iUnk41C]->Unk7F11C1CC();
}

void ACalamitous::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk) {}

void ACalamitous::Unk7F07C86C(TFLOAT a_fDeltaTime) {}

void ACalamitous::Unk7F1196E8(TFLOAT a_fDeltaTime)
{
    TFLOAT fDiff = m_fUnk858 - m_fUnk85C;
    if (!(TMath::Abs(fDiff) >= a_fDeltaTime))
        m_fUnk85C = m_fUnk858;
    else
        m_fUnk85C = Unk7F28FCE8(fDiff) * a_fDeltaTime + m_fUnk85C;
}

void ACalamitous::Unk7F083414(void *a_pUnk, TINT a_iUnk)
{
    this->AEnemyBoss::Unk7F083414(a_pUnk, a_iUnk);
    for (TINT i = 0; i < 4; i++) {
        if (m_apShield[i] && m_apShield[i]->Unk7F1ED4DC())
            m_apShield[i]->Unk7F083C50();
    }
    Unk7F1EA844(&m_aUnk500);
}

void ACalamitous::Unk7F118144()
{
    // Not decompiled yet: the original is 0x470 bytes.
}

void ACalamitous::Unk7F1185B4()
{
    // Not decompiled yet: the original is 0x458 bytes.
}

void ACalamitous::Unk7F07C2F0(TINT a_iUnk)
{
    // Near miss: the original tests 0xA5 (bgt), 0xA3 (bge) and 0xA1 (blt);
    // ProDG turns these tests into > 0xA2 and <= 0xA0.
    if (a_iUnk <= 0xA5) {
        if (a_iUnk < 0xA3) {
            if (a_iUnk >= 0xA1) {
                switch (m_iUnk41C) {
                case 0:
                    m_pAnimD0->PlayAnimation(s_strACalamitousVladOut.m_oString);
                    break;
                case 2:
                    m_pAnimD0->PlayAnimation(s_strACalamitousCrockerOut.m_oString);
                    break;
                case 1:
                    m_pAnimD0->PlayAnimation(s_strACalamitousPlanktonOut.m_oString);
                    break;
                case 3:
                    m_pAnimD0->PlayAnimation(s_strACalamitousCalamitousOut.m_oString);
                    break;
                }
            }
        }
    }
}

TMatrix44 ACalamitous::Unk7F117F5C()
{
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_apTurret[m_iUnk41C]->m_pAnimD0->GetModelRef());
        oModel->Unk7F05C25C(m_aiUnk430[m_iUnk41C], oMatrix);
    }
    return oMatrix;
}

TBOOL ACalamitous::Unk7F118E68()
{
    TVector4 vDiff = m_vecUnk880 - m_vecUnk4B0;
    return vDiff.MagnitudeSq() < 0.01f;
}

TVector4 ACalamitous::Unk7F118D58()
{
    TINT iIndex = ARandom::GetSingleton()->m_oRandom.GetInt(50) + 1;
    TString8 oName;
    if (iIndex <= 9)
        oName.Format("spawn_0%d", iIndex);
    else
        oName.Format("spawn_%d", iIndex);
    ANTWorldEntity *pEntity;
    {
        TPString8 oString = TPString8::Create(TUnk80196050::GetTPString8Pool(), oName);
        pEntity = ANTWorldEntity::Unk7F0835F0(oString);
    }
    return pEntity->m_vTranslation;
}

void ACalamitous::Unk7F084118(const TVector4 &a_rPosition)
{
    ANTCharEntity *pChar = this;
    pChar->ANTWorldEntityAnimated::Unk7F084118(a_rPosition);
    TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
    oModel->Unk7F05BEC0(m_vecUnk880);
}

void ACalamitous::Unk7F11A304(TINT a_iUnk, const TVector3 *a_pPosition)
{
    TINT iSound = -1;
    switch (a_iUnk) {
    case 0: iSound = 0x26B; break;
    case 1: iSound = 0x26A; break;
    case 2: iSound = 0x26C; break;
    case 3: iSound = 0x26D; break;
    }
    if (iSound != -1) {
        if (a_pPosition)
            ASoundManager::ms_pSingleton->Unk7F03CE84(iSound, *a_pPosition, -1.0f);
        else
            ASoundManager::ms_pSingleton->Unk7F03CE84(iSound, m_vTranslation.AsVector3(), -1.0f);
    }
}

// External helpers from units that are still original code. They keep the
// names of their addresses.
void Unk7F2932B8(TMatrix44 &a_rMatrix, TFLOAT a_fAngle) __asm__("fn_7F2932B8");
TFLOAT Unk7F3115AC(TFLOAT a_fX, TFLOAT a_fY) __asm__("fn_7F3115AC");
extern const TFLOAT lbl_801984C8;

void *ACalamitous::Unk7F079730()
{
    ACalamitousBehaviour *pBehaviour = (ACalamitousBehaviour *)ACalamitousBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(static_cast<ANTCharEntity *>(this));
    pBehaviour->m_pUnk0C = static_cast<ANTCharEntity *>(this);
    pBehaviour->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void ACalamitous::Unk7F0797A4()
{
    ACalamitousSchedule *pSchedule = (ACalamitousSchedule *)ACalamitousSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(static_cast<ANTCharEntity *>(this));
    pSchedule->m_pUnk0C = static_cast<ANTCharEntity *>(this);
    pSchedule->InsertAfter(&m_oRoot);
    m_oComponents.Unk7F074AB4(pSchedule);
}

void ACalamitous::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x2F4 bytes.
}

void ACalamitous::Unk7F115194()
{
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C25C(m_aiUnk420[m_iUnk41C], oMatrix);
    }
    m_vecUnk440 = oMatrix.GetTranslation();
    Unk7F084118(m_vecUnk440);
}

void ACalamitous::Unk7F084708()
{
    // Near miss (70 vs 71 instructions): the original indexes the two arrays
    // with two separate counters.
    ANTCharEntity *pChar = this;
    for (TINT i = 0; i < 4; i++) {
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(pChar->m_pAnimD0->GetModelRef());
            oModel->Unk7F05C25C(m_aiUnk420[i], oMatrix);
        }
        Unk7F2932B8(oMatrix, lbl_801984C8);
        m_apTurret[i]->Unk7F083FF4(oMatrix);
    }
}

void ACalamitous::Unk7F084650(void *a_pUnk, TINT a_iUnk, TVector4 *a_pOut)
{
    // Not decompiled yet: the original is 0x210 bytes.
}

void ACalamitous::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    // Not decompiled yet: the original is 0x30C bytes.
}

void ACalamitous::Unk7F07BFF8(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x298 bytes.
}

void ACalamitous::Unk7F116330()
{
    // Not decompiled yet: the original is 0x220 bytes.
}

void ACalamitous::Unk7F11757C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x134 bytes.
}

void ACalamitous::Unk7F117A0C()
{
    // Not decompiled yet: the original is 0x21C bytes.
}

void ACalamitous::Unk7F119750(TFLOAT a_fUnk1, TFLOAT a_fUnk2)
{
    // Not decompiled yet: the original is 0x210 bytes.
}

TFLOAT ACalamitous::Unk7F11A074(TVector4 &a_rOut, const TVector4 &a_rFrom, const TVector4 &a_rTo)
{
    TVector4 vDiff = a_rTo - a_rFrom;
    a_rOut = vDiff;
    TFLOAT fMagnitude = a_rOut.Magnitude();
    a_rOut.Divide(fMagnitude);
    return fMagnitude;
}

void ACalamitous::Unk7F11A130(TVector4 &a_rOut, const TVector4 &a_rDir, TFLOAT a_fAngle)
{
    TFLOAT fAngleOut = Unk7F3115AC(a_rOut.z, a_rOut.x);
    TFLOAT fAngleDir = Unk7F3115AC(a_rDir.z, a_rDir.x);
    TFLOAT fDiff = fAngleOut - fAngleDir;
    Unk7F28FBE8(&fDiff);
    TFLOAT fNeg = -a_fAngle;
    if (!(fDiff >= fNeg))
        fDiff = fNeg;
    else if (!(fDiff <= a_fAngle))
        fDiff = a_fAngle;
    TMath::SinCos(fAngleDir + fDiff, a_rOut.z, a_rOut.x);
    a_rOut.Normalise();
}

TFLOAT ACalamitous::Unk7F11A1F0(const TVector4 &a_rDir, const TVector4 &a_rFrom, const TVector4 &a_rTo)
{
    TVector4 vDiff = a_rTo - a_rFrom;
    TFLOAT fResult = vDiff.Unk7F299154(a_rDir);
    if (!(fResult >= 0.0f))
        fResult = 0.0f;
    return fResult;
}

void ACalamitous::Unk7F11A28C(TVector4 &a_rDir, TFLOAT a_fAngle)
{
    TMatrix44 oMatrix;
    oMatrix.Unk7F2933F8(a_rDir, TVector4::VEC_NEGY);
    oMatrix.Unk7F293218(a_fAngle);
    a_rDir = oMatrix.AsBasisVector4(BASISVECTOR_FORWARD);
}

void ACalamitous::Unk7F084654()
{
    // Not decompiled yet: the original is 0x4E4 bytes.
}

void ACalamitous::Unk7F084810(TINT a_iState, TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x4A4 bytes.
}

APlayerEntity *ACalamitous::Unk7F116118()
{
    // Not decompiled yet: the original is 0x218 bytes.
}

void ACalamitous::Unk7F116550(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x33C bytes.
}

void ACalamitous::Unk7F11688C(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x3FC bytes.
}

void ACalamitous::Unk7F116C88()
{
    // Not decompiled yet: the original is 0x29C bytes.
}

APlayerEntity *ACalamitous::Unk7F116F24()
{
    // Not decompiled yet: the original is 0x4A4 bytes.
}

void ACalamitous::Unk7F1173C8()
{
    // Not decompiled yet: the original is 0x1B4 bytes.
}

void ACalamitous::Unk7F1176B0()
{
    // Not decompiled yet: the original is 0x35C bytes.
}

void ACalamitous::Unk7F117C28()
{
    // Not decompiled yet: the original is 0x304 bytes.
}

TBOOL ACalamitous::Unk6(TINT a_iUnk1, ASSeq *a_pUnk2, TINT a_iUnk3)
{
    // Not decompiled yet: the original is 0x70C bytes.
}

void ACalamitous::Unk7F119960(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x138 bytes.
}

void ACalamitous::Unk7F119A98()
{
    // Not decompiled yet: the original is 0x340 bytes.
}

void ACalamitous::Unk7F119DD8(TVector4 &a_rPosition)
{
    // Not decompiled yet: the original is 0x29C bytes.
}
