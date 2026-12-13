// Unit 0x7F021D50-0x7F022AB0: TUnk7F021D50 (split from game/Unk7F02132C.cpp).
#include <new>
#include "game/AAnimationBreakpoint.h"
#include "game/AAnimationBreakpointSound.h"
#include "game/AApplication.h"
#include "game/TUnk7F021D50.h"
#include "game/AAnimatableObject.h"
#include "game/AModelInstance.h"
#include "game/TUnk7F05EF50.h"
#include "game/ATimmyWeapon.h"
#include "game/ANamedAnimationSet.h"
#include "toshi/PPropertyReader.h"
#include "toshi/TStringManager.h"
#include "toshi/TTRB.h"
#include "toshi/TFile.h"
#include "toshi/TManagedModel.h"
#include "toshi/TModel.h"
#include "toshi/T2DList.h"

// The pooled property names, filled in by TPString8Initialiser tables.
extern TPString8 g_strInclude __asm__("lbl_80196C94");
extern TPString8 g_strName __asm__("lbl_80196CFC");
extern TPString8 g_strNamedAnimation __asm__("lbl_80196CF4");
extern TPString8 g_strNamedAnimationSet __asm__("lbl_80196D04");
extern TPString8 g_strSound __asm__("lbl_80196D6C");
extern TPString8 g_strType __asm__("lbl_80196DD8");
extern TPString8 g_strTime __asm__("lbl_80196DCC");
extern TPString8 g_strAnimatableObjectType __asm__("lbl_80196BB0");

template <> void T2Vector<TRef<ANamedAnimationSet>, 4>::PushBack(const TRef<ANamedAnimationSet> &a_rItem);
template <> void T2Vector<TRef<ANamedAnimationSet>, 4>::Clear();

TUnk7F021D50::TUnk7F021D50()
{
    m_pUnk20 = TNULL;
}

TUnk7F021D50::~TUnk7F021D50()
{
    Unk7F0227B8();
}

// The model and model type folders.
const TCHAR *g_szUnk80195688 __asm__("lbl_80195688") = "data\\models\\";
const TCHAR *g_szUnk8019568C __asm__("lbl_8019568C") = "data\\modeltypes\\";

TBOOL TUnk7F021D50::Unk7F021E68(TFile *a_pFile, const TCHAR *a_szName)
{
    TTRB oTrb;
    if (oTrb.Load(a_pFile, 0) != TTRB::ERROR_OK)
        return TFALSE;
    void *pSymbol = oTrb.GetSymbolAddress("Main");
    if (pSymbol == TNULL)
        return TFALSE;
    PProperties oProps;
    TUnk7F05EF50 *pModels = TUnk7F05EF50::ms_pUnk801958A0;
    if (((const TString8 *)m_strName)->Length() <= 0)
        m_strName = TPString8::Create(TUnk80196050::GetTPString8Pool(), a_szName, 0);
    if (PProperties::Unk7F2854F0(pSymbol, oProps)) {
        PProperties *pType = oProps.Unk7F2862CC(g_strAnimatableObjectType);
        TPString8 strName;
        pType->GetRequiredPropertyValue(strName, g_strName);
        {
            TPString8 strModel = strName;
            pType->GetOptionalPropertyValue(strModel, g_strNamedAnimation);
            TString8 strPath;
            strPath.Format("%s", strModel.GetString8().m_pBuffer);
            TPString8 strPooled;
            strPooled = TPString8::Create(TUnk80196050::GetTPString8Pool(), strPath, 0);
            m_pUnk20 = pModels->Unk7F05F088(TString8(strPooled.GetString8().m_pBuffer, 0));
        }
        TBOOL bFound = TFALSE;
        PProperties *pSet;
        TDList<PProperty>::Iterator it(pType->m_llProperties.Begin());
        TPString8 strInclude;
        if (pType->GetOptionalPropertyValue(strInclude, g_strInclude)) {
            TString8 strPath;
            strPath.Format("%s%s.ini", g_szUnk8019568C, strInclude.GetString8().m_pBuffer);
            PPropertyReader oReader;
            PProperties oIncluded;
            if (oReader.Load(strPath, oIncluded, TFALSE)) {
                it = oIncluded.m_llProperties.Begin();
                while ((pSet = oIncluded.Unk7F285CBC(g_strNamedAnimationSet, (void **)&it)) != TNULL) {
                    Unk7F022520(pSet);
                    bFound = TTRUE;
                }
                it = oIncluded.m_llProperties.Begin();
            }
        }
        it = pType->m_llProperties.Begin();
        while ((pSet = pType->Unk7F285CBC(g_strNamedAnimationSet, (void **)&it)) != TNULL) {
            Unk7F022520(pSet);
            bFound = TTRUE;
        }
        if (!bFound)
            Unk7F022520(TNULL);
    } else {
        TString8 strPath;
        strPath.Format("%s%s", g_szUnk80195688, m_strName.GetString8().m_pBuffer);
        TPString8 strPooled;
        strPooled = TPString8::Create(TUnk80196050::GetTPString8Pool(), strPath, 0);
        m_pUnk20 = pModels->Unk7F05F088(TString8(strPooled.GetString8().m_pBuffer, 0));
        Unk7F022520(TNULL);
    }
    return TTRUE;
}

// The original's .rodata has this format and a 0.0f after Unk7F021E68's,
// from functions the linker stripped.
static TSTRIPPED const TCHAR *Unk7F021D50_StrippedFormat()
{
    return "%s.trb";
}

static TSTRIPPED TFLOAT Unk7F021D50_StrippedZero()
{
    return 0.0f;
}

TBOOL TUnk7F021D50::Unk7F022520(PProperties *a_pProperties)
{
    TSkeleton *pSkeleton = m_pUnk20->m_pModel->GetModel()->m_pSkeleton;
    TRef<ANamedAnimationSet> oSet;

    if (a_pProperties != TNULL) {
        TPString8 strName;
        a_pProperties->GetRequiredPropertyValue(strName, g_strName);
        oSet = Unk7F022838(&strName);
    }
    if (Unk7F0228EC(TNULL, oSet)) {
        oSet = new ANamedAnimationSet(&lbl_80197624);
        m_oSets.PushBack(oSet);
    }
    if (a_pProperties != TNULL)
        return oSet->Unk7F023C48(a_pProperties, pSkeleton);
    return TTRUE;
}

void TUnk7F021D50::Unk7F0227B8()
{
    for (TINT i = 0; i < m_oSets.Size(); i++) {
    }
    m_oSets.Clear();
}

TRef<ANamedAnimationSet> TUnk7F021D50::Unk7F022808()
{
    return TRef<ANamedAnimationSet>(m_oSets.m_aItems[0]);
}

TUnk7F021D50::SetRef TUnk7F021D50::Unk7F022838(const TPString8 *a_pName)
{
    // Never read: the original still stores its two zeros (index and
    // vector) on entry.
    TUnk7F021D50Sets::Iterator it;
    for (TINT i = 0; i < m_oSets.Size(); i++) {
        TRef<ANamedAnimationSet> *pItems = m_oSets.m_aItems;
        if (pItems[i]->m_strName == *a_pName)
            return pItems[i];
    }
    return SetRef();
}

TBOOL Unk7F0228EC(ANamedAnimationSet *a_pSet, const TRef<ANamedAnimationSet> &a_rRef)
{
    return a_rRef.Get() == a_pSet;
}

template <> void T2Vector<TRef<ANamedAnimationSet>, 4>::PushBack(const TRef<ANamedAnimationSet> &a_rItem)
{
    m_aItems[m_iNumElements] = a_rItem;
    m_iNumElements++;
}

template <> void T2Vector<TRef<ANamedAnimationSet>, 4>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        m_aItems[i] = TRef<ANamedAnimationSet>((ANamedAnimationSet *)TNULL);
    m_iNumElements = 0;
}
