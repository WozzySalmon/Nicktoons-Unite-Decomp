// Unit 0x7F23A0D8-0x7F23C9A4: ASSeqController. It loads the scripts named
// in an .ini file, plays them, hands actors to them and fades the screen.

#include <new>
#include "toshi/TRenderName.h"
#include "toshi/TTextureFactory.h"
#include "toshi/TPString8Static.h"
#include "toshi/TStringManager.h"
#include "toshi/TMemory.h"
#include "toshi/TModel.h"
#include "game/ANTWorldEntity.h"
#include "game/AApplication.h"
#include "game/ASSeqController.h"
#include "game/TUnk80195960.h"
#include "game/ANTEntityManager.h"
#include "game/AActor.h"
#include "game/ASSeqState.h"

// The inline virtual functions of TUnk7F23A0D8 (ANTWorldEntity's first base).
TUnk7F23A0D8::~TUnk7F23A0D8() {}

TString8 *TUnk7F23A0D8::Unk7F23A12C() { return &m_strUnk8; }

void TUnk7F23A0D8::Unk7F23A134(const TCHAR *a_szName) { m_strUnk8 = a_szName; }

TINT TUnk7F23A0D8::Unk7F23A158() { return 0; }

void TUnk7F23A0D8::Unk7F23A160() {}

// Strings owned by this unit.
const TCHAR s_strASSeqControllerIni[] = "Data/Common/Actors.ini";
const TCHAR s_strASSeqControllerName[] = "ASSeqController";
const TCHAR s_strASSeqControllerActorListText[] = "ActorList";
const TCHAR s_strASSeqControllerMeshText[] = "mesh";
const TCHAR s_strASSeqControllerIdText[] = "id";

TClass *ASSeqController::GetClass() const { return &ms_oClass; }
TObject *ASSeqController::CreateTObject() { return new ASSeqController(); }
TObject *ASSeqController::CreateTObjectInPlace(void *a_pPtr) { return new (a_pPtr) ASSeqController(); }
void ASSeqController::InitialiseClass() {}
void ASSeqController::DeinitialiseClass() {}
TClass ASSeqController::ms_oClass(s_strASSeqControllerName, &TObject::ms_oClass,
                                  ASSeqController::CreateTObject,
                                  ASSeqController::CreateTObjectInPlace,
                                  ASSeqController::InitialiseClass,
                                  ASSeqController::DeinitialiseClass, 0x10000,
                                  sizeof(ASSeqController), 16);

TPString8Static s_strASSeqControllerActorList = s_strASSeqControllerActorListText;
TPString8Static s_strASSeqControllerMesh = s_strASSeqControllerMeshText;
TPString8Static s_strASSeqControllerId = s_strASSeqControllerIdText;

ASSeqController::ASSeqController()
    : m_vecUnk08(&lbl_80197624, 8, 8), m_vecUnk20(&lbl_80197624, 2, 2),
      m_vecUnk44(&lbl_80197624, 4, 4), m_oTree(&lbl_80197624)
{
    // Not decompiled yet: the original is 0x18C bytes.
}

ASSeqController::~ASSeqController()
{
    // Not decompiled yet: the original is 0x14C bytes.
}

void ASSeqController::Unk7F23A4AC(TFLOAT a_fDeltaTime)
{
    // Not decompiled yet: the original is 0x1CC bytes.
}

void ASSeqController::Unk7F23A678()
{
    // Not decompiled yet: the original is 0x224 bytes.
}

TBOOL ASSeqController::Unk7F23A89C(const TCHAR *a_szFileName)
{
    // Not decompiled yet: the original is 0x2F8 bytes.
}

ASSeq *ASSeqController::Unk7F23AB94(const TCHAR *a_szName, const TCHAR *a_szFileName)
{
    // Not decompiled yet: the original is 0xAC bytes.
}

TBOOL ASSeqController::Unk7F23AC40() { return m_vecUnk20.IsEmpty() ? TFALSE : TTRUE; }

ASSeq *ASSeqController::Unk7F23AC6C(const TCHAR *a_szName)
{
    ASSeq *pScript = Unk7F23ACBC(m_vecUnk08, a_szName);
    if (pScript == TNULL)
        pScript = Unk7F23ACBC(m_vecUnk20, a_szName);
    return pScript;
}

ASSeq *ASSeqController::Unk7F23ACBC(T2DynamicVector<ASSeq *> &a_rScripts, const TCHAR *a_szName)
{
    // Not decompiled yet: the original is 0xC0 bytes.
}

ASSeq *ASSeqController::Unk7F23AD7C(T2DynamicVector<ASSeq *> &a_rScripts, const TCHAR *a_szFileName)
{
    // Not decompiled yet: the original is 0xBC bytes.
}

void ASSeqController::Unk7F23AE38(TINT a_iCount)
{
    m_iNumActors = a_iCount;
    m_apActors = (ANTWorldEntity **)TMalloc(a_iCount * 4);
    for (TINT i = 0; i < m_iNumActors; i++)
        m_apActors[i] = TNULL;
    m_apUnk40 = (TUINT *)TMalloc(m_iNumActors * 4);
}

void ASSeqController::Unk7F23AECC()
{
    if (m_apActors != TNULL)
        TFree(m_apActors);
    m_apActors = TNULL;
    TFree(m_apUnk40);
    m_apUnk40 = TNULL;
    m_iNumActors = 0;
}

void *ASSeqController::Unk7F23AF1C(TINT a_iIndex, ANTWorldEntity *a_pActor, TBOOL a_bUpdate)
{
    // Not decompiled yet: the original is 0xEC bytes.
}

ANTWorldEntity *ASSeqController::GetActor(TINT a_iIndex) { return m_apActors[a_iIndex]; }

void ASSeqController::Unk7F23B018()
{
    for (TINT i = 0; i < m_iNumActors; i++)
        m_apUnk40[i] = 0;
}

TBOOL ASSeqController::Unk7F23B050(TINT a_iIndex, TINT a_iFlag) const
{
    TINT iMask = 1 << a_iFlag;
    if (m_apUnk40[a_iIndex] & iMask)
        return 1;
    return 0;
}

void ASSeqController::Unk7F23B078(TINT a_iIndex, TINT a_iFlag)
{
    m_apUnk40[a_iIndex] |= 1 << a_iFlag;
}

void ASSeqController::Unk7F23B098(TINT a_iActor, TINT a_iUnk)
{
    // Not decompiled yet: the original is 0xC4 bytes.
}

void ASSeqController::Unk7F23B15C()
{
    for (TINT i = 0; i < m_iNumActors; i++) {
        if (i >= m_iUnk74 && i <= m_iUnk78) {
            Unk7F23AF1C(i, static_cast<ANTWorldEntity *>(TUnk80195960::ms_pSingleton), 0);
        } else if (i == 0) {
            Unk7F23AF1C(i, TNULL, 0);
        } else {
            ANTWorldEntity *pFound = ANTEntityManager::ms_pSingleton->Unk7F081718(i);
            ANTWorldEntity *pActor = GetActor(i);
            Unk7F23AF1C(i, pFound ? pFound : pActor, 0);
        }
    }
}

void ASSeqController::Unk7F23B224(const TCHAR *a_szFileName)
{
    // Not decompiled yet: the original is 0x37C bytes.
}

void ASSeqController::Unk7F23B5A0()
{
    // Not decompiled yet: the original is 0x988 bytes.
}

TUnk7F23BF28 *ASSeqController::Unk7F23BF28()
{
    for (TINT i = 0; i < 16; i++) {
        if (m_aUnkA0[i].m_iUnk04 == 0) {
            m_aUnkA0[i].m_iUnk04 = 1;
            return &m_aUnkA0[i];
        }
    }
    return TNULL;
}

void ASSeqController::Unk7F23BF64(TUnk7F23BF28 *a_pSlot)
{
    TUnk7F23BF28 *pSlot = m_aUnkA0;
    if (pSlot->m_cUnk00 == a_pSlot->m_cUnk00) {
        pSlot->m_iUnk04 = 0;
        return;
    }
    for (TINT i = 1; i <= 15; i++) {
        pSlot = &m_aUnkA0[i];
        if (pSlot->m_cUnk00 == a_pSlot->m_cUnk00) {
            pSlot->m_iUnk04 = 0;
            return;
        }
    }
}

void ASSeqController::Unk7F23BFB0(ASSeq *a_pScript)
{
    if (TStringManager::String8CompareNoCase(a_pScript->GetName(), "L1_CS1") == 0) {
        m_bUnk60 = 1;
        m_strUnk64 = "L1_CS_TXT1";
    }
}

TUnk7F23C050::TUnk7F23C050(T2Allocator *a_pAllocator)
    : T2RedBlackTree<TUnk7F23B224, TUnk7F23B224>(a_pAllocator)
{
}

TUnk7F23C050::~TUnk7F23C050() {}

