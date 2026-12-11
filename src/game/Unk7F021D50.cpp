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
extern TPString8 *lbl_80195688 __asm__("lbl_80195688");
extern TPString8 *lbl_8019568C __asm__("lbl_8019568C");

template <> void T2Vector<TRef<ANamedAnimationSet>, 4>::Clear()
{
    for (TINT i = 0; i < m_iNumElements; i++)
        m_aItems[i] = TRef<ANamedAnimationSet>((ANamedAnimationSet *)TNULL);
    m_iNumElements = 0;
}

TUnk7F021D50::TUnk7F021D50()
{
    m_pUnk20 = TNULL;
}

TUnk7F021D50::~TUnk7F021D50()
{
    Unk7F0227B8();
}

// The original's .rodata has these two paths before Unk7F021E68's strings,
// from a function the linker stripped.
static TSTRIPPED const TCHAR *Unk7F021D50_StrippedPath(TBOOL a_bTypes)
{
    if (!a_bTypes)
        return "data\\models\\";
    return "data\\modeltypes\\";
}

void TUnk7F021D50::Unk7F021E68(TFile *a_pFile, const TCHAR *a_szName)
{
    TTRB oTrb;
    if (oTrb.Load(a_pFile, 0) != TTRB::ERROR_OK)
        return;
    void *pSymbol = oTrb.GetSymbolAddress("Main");
    if (pSymbol == TNULL)
        return;
    PProperties oProps;
    {
        const TString8 *pName = m_strName;
        if ((TUINT)pName->m_iExcessLen >> 8 <= 0) {
            TPString8 strNew = TPString8::Create(TUnk80196050::GetTPString8Pool(), a_szName, 0);
            m_strName = strNew;
        }
    }
    {
        if (PProperties::Unk7F2854F0(pSymbol, oProps) != TFALSE) {
            PProperties *pInclude = oProps.Unk7F2862CC(g_strInclude);
            TPString8 strName;
            pInclude->GetRequiredPropertyValue(strName, g_strName);
            TString8 strPath;
            strPath.Format("%s%s.ini", lbl_80195688[0].GetString8().m_pBuffer, strName.GetString8().m_pBuffer);
            TPString8 strPooled = TPString8::Create(TUnk80196050::GetTPString8Pool(), strPath, 0);
            TString8 strFile(strPooled.GetString8().m_pBuffer, 0);
            m_pUnk20 = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F088(strFile);

            TBOOL bFound = TFALSE;
            TPString8 strSubName;
            void *pState = oProps.m_llProperties.Begin();
            if (pInclude->GetRequiredPropertyValue(strSubName, g_strInclude) != TFALSE) {
                TString8 strSubPath;
                strSubPath.Format("%s%s", lbl_8019568C[0].GetString8().m_pBuffer, strSubName.GetString8().m_pBuffer);
                PPropertyReader oReader;
                PProperties oIncluded;
                if (oReader.Load(strSubPath, oIncluded, TFALSE) != TFALSE) {
                    void *pSubState = oIncluded.m_llProperties.Begin();
                    PProperties *pSet;
                    while ((pSet = oIncluded.Unk7F285CBC(g_strNamedAnimationSet, &pSubState)) != TNULL) {
                        Unk7F022520(pSet);
                        bFound = TTRUE;
                    }
                }
            }
            pState = oProps.m_llProperties.Begin();
            PProperties *pSet;
            while ((pSet = oProps.Unk7F285CBC(g_strNamedAnimationSet, &pState)) != TNULL) {
                Unk7F022520(pSet);
                bFound = TTRUE;
            }
            if (bFound == TFALSE)
                Unk7F022520(TNULL);
        } else {
            TString8 strPath;
            strPath.Format("%s.trb", lbl_80195688[0].GetString8().m_pBuffer, a_szName);
            TPString8 strPooled = TPString8::Create(TUnk80196050::GetTPString8Pool(), strPath, 0);
            TString8 strFile(strPooled.GetString8().m_pBuffer, 0);
            m_pUnk20 = TUnk7F05EF50::ms_pUnk801958A0->Unk7F05F088(strFile);
            Unk7F022520(TNULL);
        }
    }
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
    for (TINT i = 0; i < m_oSets.Size(); i++) {
        if (m_oSets.At(i)->m_strName == *a_pName)
            return m_oSets.At(i);
    }
    return SetRef();
}

TBOOL Unk7F0228EC(ANamedAnimationSet *a_pSet, const TRef<ANamedAnimationSet> &a_rRef)
{
    return a_rRef.Get() == a_pSet;
}
