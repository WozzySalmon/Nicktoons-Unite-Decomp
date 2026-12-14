// Unit 0x7F0E86AC-0x7F0EAAFC: AGoddardISD (include/game/AGoddardISD.h).

#include <new>
// The original's .rodata has these headers' strings after "bad_alloc".
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "game/AGoddardISD.h"
#include "game/AGoddardISDBehaviour.h"
#include "game/AGoddardISDSchedule.h"
#include "game/AAIPathFinder.h"
#include "game/AAnimationBreakpointFrame.h"
#include "game/APlayerBehaviour.h"
#include "game/TUnk80195B4C.h"
#include "game/TUnk80195C20.h"
#include "game/TUnk80195DB8.h"
#include "game/TUnk80195D48.h"
#include "game/TUnk801958E8.h"
#include "game/ASoundManager.h"
#include "game/AModelInstance.h"
#include "game/AAnimatableObject.h"
#include "game/ANTWorldEntityAnimated.h"
#include "game/ACameraCollisionEdge.h"
#include "game/AWeaponGhostFist.h"
#include "toshi/T2SList.h"
#include "toshi/TString8.h"
#include "toshi/TPString8Static.h"

// Functions of units that are still the original's code.
TINT Unk7F0777D0(TINT a_iState) __asm__("fn_7F0777D0");
void *Unk7F0C13B8(TINT a_iGroup, TINT a_iState) __asm__("Unk7F0C13B8__15AEnemyBehaviouri"); // AEnemyBehaviour::Unk7F0C13B8

extern TPString8 lbl_80196F14 __asm__("lbl_80196F14");
extern TPString8 lbl_80196F18 __asm__("lbl_80196F18");

// The pooled names built by the static initialiser, in the original's order.
static TPString8Static s_strGoddardisd("goddardisd");
static TPString8Static s_strRecoil("recoil");
static TPString8Static s_strDeath("death");
static TPString8Static s_strImpactStart("ImpactStart");
static TPString8Static s_strSoundImpactGISD("SoundImpact");
static TPString8Static s_strGoddardClaw("goddard_claw");
static TPString8Static s_strGoddardPulse("goddard_pulse");
static TPString8Static s_strGoddardBeam("goddard_beam");
static TPString8Static s_strGoddardSpawn("goddard_spawn");
static TPString8Static s_strGoddardSpawnOut("goddard_spawnout");
static TPString8Static s_strSpin("spin");
static TPString8Static s_strShootRight("shoot_right");
static TPString8Static s_strShootLeft("shoot_left");
static TPString8Static s_strShootBeam("shoot_beam");
static TPString8Static s_strShootMove("shoot_move");
static TPString8Static s_strShootEnd("shoot_end");
static TPString8Static s_strLaserFlash("laser_flash");
static TPString8Static s_strGoddardImmShield("Goddard_Imm_Shield");

// A wrapper with the bone name as a literal; the model call is fn_7F05C1C0.
static inline TINT BoneIndex(AModelInstance *a_pModel, const TCHAR *a_szName)
{
    TString8 sName(a_szName);
    return a_pModel->Unk7F05C1C0(sName);
}

TClass *AGoddardISD::GetClass() const { return &ms_oClass; }
TObject *AGoddardISD::CreateTObject() { return new AGoddardISD(); }
TObject *AGoddardISD::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) AGoddardISD(); }

void AGoddardISD::InitialiseClass() {}
void AGoddardISD::DeinitialiseClass() {}

AGoddardISD::AGoddardISD()
    : AEnemy(s_strGoddardisd.m_oString)
{
    m_iUnk400 = 0;
    m_iUnk418 = -1;
    m_oUnk430.Unk7F1DC898();
    m_pModel4F0 = TNULL;
    m_iSound4F4 = -1;
    m_oUnk430.Unk7F1DC960(
        0, 0.1f,
        g_pUnk80195B4C->m_pUnk4->m_afUnk0[2] + g_pUnk80195B4C->m_pUnk4->m_afUnk0[0] - 0.2f,
        0.1f);
    m_oUnk430.m_pOwner = this;

    ANTCharEntity *pEntity = this;
    pEntity->Unk7F08461C(1);
    pEntity->Unk7F079494();
    pEntity->Unk7F079564();
    pEntity->Unk7F082720();
    pEntity->Unk7F08461C(1);
    pEntity->Unk7F07A5C4(0);

    TVector4 vColour(0.4f, 0.7f, 0.4f, 1.0f);
    Unk7F082B04(vColour);
    pEntity->m_fUnk158 = g_pUnk80195B4C->m_pUnk0->m_afUnk04[1];
    pEntity->m_fUnk15C = g_pUnk80195B4C->m_pUnk0->m_afUnk04[2];

    Unk7F0EA0B8(1);

    AAIPathFinder *pPath = TNULL;
    T2SList<ANTEntityComponent>::Iterator it = m_oComponentList.m_oRoot.Next();
    while (it != T2SList<ANTEntityComponent>::Iterator(&m_oComponentList.m_oRoot)) {
        if (it->GetClass()->IsA(&AAIPathFinder::ms_oClass) == TTRUE) {
            pPath = (AAIPathFinder *)(ANTEntityComponent *)it;
            break;
        }
        it++;
    }
    pPath->m_iUnk1C = 4;

    pEntity->m_iUnk17C = g_pUnk80195B4C->m_pUnk0->m_iUnk00;
    pEntity->m_iUnk180 = g_pUnk80195B4C->m_pUnk0->m_iUnk00;

    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_iBone408 = BoneIndex(oModel.Get(), "ch_slow_missile");
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_iBone40C = BoneIndex(oModel.Get(), "cb_l_finger02");
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_iBone410 = BoneIndex(oModel.Get(), "cb_r_finger02");
    }
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        m_iBone414 = BoneIndex(oModel.Get(), "cb_body");
    }
    pEntity->m_iUnk2C0 = m_iBone414;

    m_pModel4F0 = new ANTWorldEntityAnimated(s_strGoddardImmShield.m_oString);
    Unk7F0EA0B8(0);
    TUnk80195D40::ms_pSingleton->Unk7F1D947C(pEntity, 0.85f);
}

AGoddardISD::~AGoddardISD()
{
    Unk7F0E91A4(0);
    if (m_pModel4F0 != TNULL)
        delete m_pModel4F0;
    m_oUnk430.Unk7F1DCBC0(2);
}

void *AGoddardISD::Unk7F079730()
{
    ANTCharEntity *pOwner = this;
    AEnemyBehaviour *pBehaviour = (AEnemyBehaviour *)AGoddardISDBehaviour::ms_oClass.CreateObject();
    pBehaviour->Unk10(pOwner);
    pBehaviour->m_pUnk0C = pOwner;
    pBehaviour->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pBehaviour);
    return pBehaviour;
}

void AGoddardISD::Unk7F0797A4()
{
    ANTCharEntity *pOwner = this;
    AEnemySchedule *pSchedule = (AEnemySchedule *)AGoddardISDSchedule::ms_oClass.CreateObject();
    pSchedule->Unk10(pOwner);
    pSchedule->m_pUnk0C = pOwner;
    pSchedule->InsertAfter(&m_oComponentList.m_oRoot);
    m_oComponents.Unk7F074AB4(pSchedule);
}

void AGoddardISD::Unk7F0BCCC0(TINT a_iUnk)
{
    if (a_iUnk)
        Unk7F0EA0B8(1);
    else
        Unk7F0E91A4(0);
    m_oUnk430.Unk7F1DDA30();
    AEnemy::Unk7F0BCCC0(a_iUnk);
}

void AGoddardISD::Unk7F084690()
{
    Unk7F0E91A4(0);
    Unk7F0BE268(0);
    TUnk80195DB8::GetSingleton()->Unk7F1FF90C(Unk7F0847A8(),
        lbl_80196F18, lbl_80196F14,
        TString8("fx_ddaytrooperexplosion"), TString8("fx_ddaytrooperexplosionadd"), 0,
        TVector4(0.992156982421875f, 0.5568600296974182f, 0.2980389893054962f, 1.0f), 1, 0.75f);
    AEnemy::Unk7F084690();
    Unk7F0C07D8();
}

void AGoddardISD::Unk7F082B5C(TFLOAT a_fDeltaTime)
{
    AEnemy::Unk7F082B5C(a_fDeltaTime);
    if (m_pModel4F0 != TNULL) {
        TMatrix44 oMatrix;
        {
            TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
            oModel->Unk7F05C25C(m_iBone414, oMatrix);
        }
        m_pModel4F0->Unk7F084118(oMatrix.GetTranslation());
    }
    TBOOL bPulse = TFALSE;
    switch (Unk7F084624()) {
    case 0x4A:
        Unk7F0E9270(a_fDeltaTime);
        break;
    case 0:
    case 1:
        bPulse = TTRUE;
        break;
    }
    // Far away (level of detail 2) the pulse is switched off.
    ANTCharEntity *pEntity = this;
    if (pEntity->m_iUnkCC == 2)
        Unk7F0E91A4(TFALSE);
    else if (bPulse == TTRUE)
        Unk7F0E91A4(TTRUE);
    if (m_iSound4F4 != -1)
        ASoundManager::ms_pSingleton->Unk7F03D92C(m_iSound4F4, m_vTranslation, 0.0f);
}

void AGoddardISD::Unk7F0E91A4(TBOOL a_bOn)
{
    if (a_bOn == 1) {
        if (m_iSound4F4 == -1)
            m_iSound4F4 = ASoundManager::ms_pSingleton->Unk7F03CE84(0x123, m_vTranslation.AsVector3(), -1.0f);
    } else if (m_iSound4F4 != -1) {
        ASoundManager::ms_pSingleton->Unk7F03D078(m_iSound4F4);
        m_iSound4F4 = -1;
    }
}

void AGoddardISD::Unk7F083C50()
{
    ANTCharEntity::Unk7F083C50();
    TUnk80195D40 *pUnk = &m_oUnk430;
    TBOOL bActive = pUnk->m_iUnk6C != 0;
    if (bActive != 0)
        pUnk->Unk7F1DD880();
}

void AGoddardISD::Unk7F0E9270(TFLOAT a_fDeltaTime)
{
    static TFLOAT s_fAttackRatio = 0.0f;
    static TINT s_bAttackRatioInitialised = 0;
    if (s_bAttackRatioInitialised == 0) {
        s_bAttackRatioInitialised = 1;
        s_fAttackRatio = g_pUnk80195B4C->m_pUnk0->m_afUnk04[3] / g_pUnk80195B4C->m_pUnk4->m_afUnk0[4];
    }
    TMatrix44 oBoneMatrix;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C25C(m_iBone408, oBoneMatrix);
    }
    TVector4 vStart;
    vStart = oBoneMatrix.GetTranslation();
    TVector4 vTarget;
    AModelInstance *pTargetModel = (AModelInstance *)m_oComponents.m_pBehaviour->Unk7F1B9338();
    if (pTargetModel == TNULL) {
        TVector4 vDirection;
        vDirection = Unk7F084050();
        vDirection = vDirection * 3.0f;
        vTarget = m_vTranslation + vDirection;
    } else {
        vTarget = pTargetModel->m_vUnk60;
    }
    TVector4 vDelta;
    vDelta = vTarget - vStart;
    vDelta.RotateY(g_pUnk80195B4C->m_pUnk0->m_afUnk04[1] * -0.5f);
    vDelta.NormaliseXZ();
    m_oComponents.m_pMotor->Unk25(vDelta);
}

void AGoddardISD::Unk7F0E966C()
{
    AModelInstance *pTargetModel = (AModelInstance *)m_oComponents.m_pBehaviour->Unk7F1B9338();
    TMatrix44 oBoneMatrix;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C25C(m_iBone408, oBoneMatrix);
    }
    TVector4 vStart;
    vStart = oBoneMatrix.GetTranslation();
    ANTCharEntity *pEntity = this;
    TINT iState = pEntity->Unk7F084614();
    TVector4 vTarget;
    if (pTargetModel == TNULL) {
        TVector4 vDirection;
        vDirection = Unk7F084050();
        vDirection = vDirection * 3.0f;
        vTarget = m_vTranslation + vDirection;
    } else {
        vTarget = pTargetModel->m_vUnk60;
        TFLOAT fDistance = 5.0f;
        TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063D0C(vTarget, TVector4::VEC_POSY, fDistance,
                    m_pUnk20, TNULL, 1, -0xB1, 0);
        if (pHit && pHit->m_iUnk3C == 0)
            vTarget.y += fDistance;
    }
    TVector4 vDelta;
    vDelta = vTarget - vStart;
    m_vUnk420 = vDelta;
    m_vUnk420.RotateY(g_pUnk80195B4C->m_pUnk0->m_afUnk04[1] * -0.5f);
    m_oUnk430.Unk7F1DCDE4(&vStart, &m_vUnk420);
}

void AGoddardISD::Unk7F0E9A24(const TVector4 &a_rFrom, const TVector4 &a_rDirection, TVector4 &a_rOut)
{
    TVector4 vDirection = a_rDirection;
    vDirection.Normalise();
    TFLOAT fDistance = g_pUnk80195B4C->m_pUnk8->m_afUnk0[14] + 3.0f;
    TUnk7F068444 *pHit = TUnk801958E8::ms_pSingleton->Unk7F063D0C(a_rFrom, vDirection, fDistance, m_pUnk20, TNULL,
                                                                    0, -0xB1, 0x27);
    if (pHit != TNULL) {
        if ((TUINT32)(pHit->m_iUnk3C - 1) <= 1U) {
            TObject &rObject = *pHit->m_pUnk34;
            ANTWorldEntity &rEntity = static_cast<ANTWorldEntity &>(rObject);
            rEntity.Unk7F084650(static_cast<TObject *>(this), 0x48, const_cast<TVector4 *>(&a_rFrom));
        }
    } else {
        fDistance = g_pUnk80195B4C->m_pUnk8->m_afUnk0[14];
    }
    a_rOut = a_rFrom + vDirection * fDistance;
}

void AGoddardISD::Unk7F0E9BCC()
{
    TUnk80195D40 *pUnk = &m_oUnk430;
    TBOOL bActive = pUnk->m_iUnk6C != 0;
    if (bActive != 0) {
        m_iUnk418 = -1;
        m_oUnk430.Unk7F1DDA30();
    }
}

void AGoddardISD::Unk7F0E9C18(TINT a_iUnk)
{
    TVector4 vDirection;
    TMatrix44 oMatrix;
    {
        TRef<AModelInstance> oModel(m_pAnimD0->GetModelRef());
        oModel->Unk7F05C25C(a_iUnk == 0 ? m_iBone40C : m_iBone410, oMatrix);
    }
    vDirection = oMatrix.AsBasisVector4(BASISVECTOR_UP);
    vDirection.NormaliseXZ();
    vDirection.y = 0.0f;
    vDirection.Multiply(g_pUnk80195B4C->m_pUnk0->m_afUnk04[4]);
    vDirection.w = 1.0f;
    TUnk7F16D7CC *pShot = TUnk80195C20::ms_pSingleton->Unk7F16D5C4(4, oMatrix.GetTranslation(), vDirection);
    if (pShot != TNULL)
        pShot->m_pUnkA4 = this;
}

void AGoddardISD::Unk7F084650(void *a_pUnk, TINT a_iState, TVector4 *a_pOut)
{
    TBOOL bNoTargetChecks = (m_oUnk3D4.m_Values[0] & 8) != 0;
    if (bNoTargetChecks != 0) {
        TBOOL bValid = this->AEnemy::Unk7F0BDF80(a_iState) != 0;
        if (bValid != 0) {
            Unk7F0BE470();
            return;
        }
    }
    if (a_iState > 0x1C) {
        if (a_iState == 0x68 || (a_iState >= 0x8B && a_iState <= 0x8C)) {
            Unk7F0E9BCC();
            AEnemy::Unk7F084650(a_pUnk, a_iState, a_pOut);
            return;
        }
    } else if (a_iState < 0x1A) {
        if ((a_iState >= 4 && a_iState <= 7) && m_iUnk404 == 0) {
            Unk7F0E9BCC();
            AEnemy::Unk7F084650(a_pUnk, a_iState, a_pOut);
            return;
        }
    } else if (m_iUnk404 != 0) {
        Unk7F0E9BCC();
        Unk7F0EA0B8(0);
        return;
    }
    ANTCharEntity *pEntity = this;
    if (pEntity->m_iUnk2B4 != 0 && Unk7F0777D0(a_iState) != 0) {
        ((ANTCharEntity *)pEntity->m_pUnk2B8)->Unk7F084650(a_pUnk, a_iState, a_pOut);
        return;
    }
    if (this->AEnemy::Unk7F0BDF80(a_iState) == 0) {
        AEnemy::Unk7F084650(a_pUnk, a_iState, a_pOut);
        return;
    }
    TVector4 vDirection;
    if (m_iUnk404 == 0) {
        if (Unk7F0C13B8(m_iUnk180, a_iState) != TNULL)
            vDirection = m_vTranslation;
        else
            vDirection = *a_pOut;
    } else {
        TUnk80195D48::ms_pSingleton->Unk7F1D9870(pEntity);
    }
    TVector4 vFacing;
    vFacing = pEntity->Unk7F084050();
    vDirection.NormaliseXZ();
    vFacing.NormaliseXZ();
    TFLOAT fAngle = vFacing.GetAngleBetweenVector(vDirection);
    if ((fAngle >= -lbl_801984CC && fAngle <= lbl_801984CC) || Unk7F084674() != 0) {
        Unk7F0E9BCC();
        AEnemy::Unk7F084650(a_pUnk, a_iState, a_pOut);
        TUnk80195D48::ms_pSingleton->Unk7F1D9870(pEntity);
    }
}

void AGoddardISD::Unk7F0EA0B8(TINT a_iUnk)
{
    m_iUnk404 = a_iUnk;
    if (m_pModel4F0 != TNULL) {
        m_pModel4F0->Unk7F08461C(a_iUnk);
        m_pModel4F0->Unk7F0823C4(a_iUnk);
    }
}


void AGoddardISD::Unk7F08048C()
{
    Unk7F084810(0x4B, -1.0f);
}

void AGoddardISD::Unk7F080490(TINT a_iUnk)
{
    if (a_iUnk == 1) {
        ANTCharEntity *pEntity = this;
        if (pEntity->m_pAnimD0->m_oUnk18.Unk7F024B3C(pEntity->m_pAnimD0->m_oUnk18.m_llAnimRefs, s_strGoddardBeam.m_oString) != 0)
            pEntity->m_pAnimD0->KillAllAnimations();
    } else {
        Unk7F084810(0x49, -1.0f);
    }
}

void AGoddardISD::Unk7F07C2F0(TINT a_iState)
{
    switch (a_iState) {
    case 0x49: Unk7F0BFAB4(s_strGoddardPulse.m_oString); break;
    case 0x4B: Unk7F0BFAB4(s_strGoddardClaw.m_oString); m_iUnk400 = 1; break;
    case 0x4D: Unk7F0BFAB4(s_strGoddardSpawnOut.m_oString); break;
    case 0x4C: Unk7F0BFAB4(s_strGoddardSpawn.m_oString); break;
    case 0x83: Unk7F0BFAB4(s_strDeath.m_oString); break;
    case 0x4A: Unk7F0BFAB4(s_strGoddardBeam.m_oString); m_iUnk418 = 0; break;
    case 0x1F: AEnemy::Unk7F07C2F0(2); break;
    case 0x1E: AEnemy::Unk7F07C2F0(3); break;
    default: AEnemy::Unk7F07C2F0(a_iState); break;
    }
}

static inline TFLOAT DegreesToRadians(TFLOAT a_fDegrees) { return a_fDegrees * 0.017453294f; }

void AGoddardISD::Unk7F080534(AAnimationBreakpoint *a_pBreakpoint, void *a_pUnk)
{
    AAnimationBreakpointFrame *pFrame = (AAnimationBreakpointFrame *)a_pUnk;
    if (pFrame->IsExactly(&AAnimationBreakpointFrame::ms_oClass)) {
        ANTCharEntity *pEntity = this;
        switch (Unk7F084624()) {
        case 0x49:
            if (pFrame->m_strName.m_pPtr == s_strShootLeft.m_oString.m_pPtr)
                Unk7F0E9C18(0);
            else if (pFrame->m_strName.m_pPtr == s_strShootRight.m_oString.m_pPtr)
                Unk7F0E9C18(1);
            break;
        case 0x4B:
            if (pFrame->m_strName.m_pPtr == s_strImpactStart.m_oString.m_pPtr) {
                m_iUnk400 = 1;
                TINT iBone = 0x46;
                if (pEntity->m_iUnk2B4 != 0)
                    iBone = 0x34;
                Unk7F0C00D4(pEntity->Unk7F084050(), 1.7f, Unk7F312390(DegreesToRadians(140.0f)), iBone, 1,
                            TVector4::VEC_ZERO);
            }
            break;
        case 0x4A:
            if (pFrame->m_strName.m_pPtr == s_strShootBeam.m_oString.m_pPtr) {
                Unk7F0E966C();
                m_iUnk418 = 1;
            } else if (pFrame->m_strName.m_pPtr == s_strShootMove.m_oString.m_pPtr) {
                m_iUnk418 = 2;
            } else if (pFrame->m_strName.m_pPtr == s_strShootEnd.m_oString.m_pPtr) {
                m_iUnk400 = 0;
                m_iUnk418 = 3;
                // The original copies the motor's vector and never uses it.
                TVector4 vUnused = pEntity->m_oComponents.GetMotor()->Unk24();
            }
            break;
        }
        if (pFrame->m_strName.m_pPtr == s_strSoundImpactGISD.m_oString.m_pPtr)
            Unk7F0BDF20(0xF9);
    }
}

void AGoddardISD::Unk7F07C86C(TFLOAT a_fDeltaTime)
{
    ANTCharEntity *pEntity = this;
    if (pEntity->m_pAnimD0->Unk7F020E64(s_strGoddardBeam.m_oString) != 0) {
        if (m_iUnk418 == 1)
            pEntity->m_pAnimD0->Unk7F021050(s_strGoddardBeam.m_oString, 0.05f / g_pUnk80195B4C->m_pUnk4->m_afUnk0[3]);
        else if (m_iUnk418 == 2)
            pEntity->m_pAnimD0->Unk7F021050(s_strGoddardBeam.m_oString, 0.3f / g_pUnk80195B4C->m_pUnk4->m_afUnk0[4]);
        else
            pEntity->m_pAnimD0->Unk7F021050(s_strGoddardBeam.m_oString, 1.0f);
    }
    ANTCharEntity::Unk7F07C86C(a_fDeltaTime);
}

void AGoddardISD::Unk7F07BB8C(AAnimationBreakpoint *a_pBreakpoint, void *a_pEntry)
{
    AAnimationBreakpointFrame *pFrame = static_cast<AAnimationBreakpointFrame *>(a_pEntry);
    if (pFrame->m_strName.m_pPtr == s_strGoddardClaw.m_oString.m_pPtr) {
        ANTCharEntity *pEntity = this;
        if (pEntity->m_iUnk2B4 != 0)
            Unk7F084810(2, -1.0f);
        m_iUnk400 = 0;
    } else if (pFrame->m_strName.m_pPtr == s_strGoddardPulse.m_oString.m_pPtr) {
        ANTCharEntity *pEntity = this;
        if (pEntity->m_iUnk2B4 != 0 && pEntity->m_pAnimD0->m_oUnk18.Unk7F024BC8() == 0)
            Unk7F084810(2, -1.0f);
    } else {
        AEnemy::Unk7F07BB8C(a_pBreakpoint, a_pEntry);
    }
}

TClass AGoddardISD::ms_oClass("AGoddardISD", &AEnemy::ms_oClass,
                              AGoddardISD::CreateTObject, AGoddardISD::CreateTObjectInPlace,
                              AGoddardISD::InitialiseClass, AGoddardISD::DeinitialiseClass,
                              0x10000, sizeof(AGoddardISD), 16);

// The rest are the original's inline virtual functions: GCC writes them
// after the static initialiser, in the order of these definitions.
inline TINT AGoddardISD::Unk145() { return 0xE; }
inline TFLOAT AGoddardISD::Unk7F080494() { return -1.0f; }
inline TINT AGoddardISD::Unk7F08470C()
{
    TINT iResult = 0;
    if (m_iUnk404 == 0 && AEnemy::Unk7F08470C() != 0)
        iResult = 1;
    return iResult;
}
inline void AGoddardISD::Unk7F0804C4()
{
    m_fUnk178 = g_pUnk80195B4C->m_pUnk0->m_afUnk04[5];
}

// Stand-in for a stripped function: its -1.0f sits after Unk7F07BB8C's
// constants, before the vtables.
static TSTRIPPED void AGoddardISD_Stripped01(TFLOAT *a_pOut) { a_pOut[0] = -1.0f; }
