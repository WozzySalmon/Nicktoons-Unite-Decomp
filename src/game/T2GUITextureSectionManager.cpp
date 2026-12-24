// Unit 0x7F2AEBC4-0x7F2AF1E8: T2GUITextureSectionManager
// (include/game/T2GUITextureSectionManager.h), as in OpenBarnyard's.

#include <new>
#include "game/T2GUITextureSectionManager.h"
#include "game/T2GUIRenderer.h"
#include "game/T2GUIElement.h"
#include "toshi/TMemory.h"
#include "toshi/TStringManager.h"
#include "toshi/TVector2.h"

TTRB *T2GUITextureSectionManager::g_trb = TNULL;
T2GUITextureSectionManager::TRBHeader *T2GUITextureSectionManager::g_defblock = TNULL;
T2GUITextureSection *T2GUITextureSectionManager::g_sections = TNULL;

TBOOL T2GUITextureSectionManager::Open(const TCHAR *a_szFileName)
{
    g_trb = new TTRB();
    if (g_trb->Load(a_szFileName, 0) != TTRB::ERROR_OK)
        return TFALSE;
    g_defblock = (TRBHeader *)g_trb->GetSymbolAddress("texturesections");
    g_sections = g_defblock->m_pSections;
    CreateMaterials();
    return TTRUE;
}

void T2GUITextureSectionManager::Close()
{
    if (g_trb) {
        DestroyMaterials();
        g_sections = TNULL;
        g_defblock = TNULL;
        g_trb->Close();
        delete g_trb;
        g_trb = TNULL;
    }
}

T2GUITextureSection *T2GUITextureSectionManager::GetTextureSection(const TCHAR *a_szSectionName)
{
    if (g_sections) {
        T2GUITextureSection *pSection = g_sections;
        for (TINT i = 0; i < g_defblock->m_iNumSections; i++) {
            if (TStringManager::String8Compare(a_szSectionName, pSection->m_szName, -1) == 0)
                return pSection;
            pSection++;
        }
    }
    return TNULL;
}

extern TUnk7F2BA68C *lbl_80196140;

void T2GUITextureSectionManager::CreateMaterials()
{
    T2GUIRenderer *pRenderer = (T2GUIRenderer *)lbl_80196140->GetUnk00();
    T2GUITextureSection *pSection = g_sections;
    for (TINT i = 0; i < g_defblock->m_iNumSections; i++) {
        if (pSection->m_pMaterial == TNULL) {
            void *pTexture = pRenderer->GetTexture(pSection->m_szTextureFile);
            if (pTexture) {
                void *pMaterial = pRenderer->CreateMaterial(pTexture);
                pSection->m_pMaterial = (T2GUIMaterial *)pMaterial;
                TFLOAT fInvWidth = 1.0f / (TFLOAT)pRenderer->GetWidth(pMaterial);
                TFLOAT fInvHeight = 1.0f / (TFLOAT)pRenderer->GetHeight(pSection->m_pMaterial);
                pSection->m_fUnk1C = (TFLOAT)pSection->m_iLeft * fInvWidth;
                pSection->m_fUnk20 = (TFLOAT)pSection->m_iTop * fInvHeight;
                pSection->m_fUnk24 = (TFLOAT)pSection->m_iRight * fInvWidth;
                pSection->m_fUnk28 = (TFLOAT)pSection->m_iTop * fInvHeight;
                pSection->m_fUnk2C = (TFLOAT)pSection->m_iRight * fInvWidth;
                pSection->m_fUnk30 = (TFLOAT)pSection->m_iBottom * fInvHeight;
                pSection->m_fUnk34 = (TFLOAT)pSection->m_iLeft * fInvWidth;
                pSection->m_fUnk38 = (TFLOAT)pSection->m_iBottom * fInvHeight;
            }
        }
        pSection++;
    }
}

void T2GUITextureSectionManager::DestroyMaterials()
{
    T2GUIRenderer *pRenderer = (T2GUIRenderer *)lbl_80196140->GetUnk00();
    T2GUITextureSection *pSection = g_sections;
    for (TINT i = 0; i < g_defblock->m_iNumSections; i++) {
        if (pSection->m_pMaterial) {
            pRenderer->DestroyMaterial(pSection->m_pMaterial);
            pSection->m_pMaterial = TNULL;
        }
        pSection++;
    }
}

void T2GUITextureSectionManager::UpdateMaterials()
{
    if (g_sections) {
        T2GUIRenderer *pRenderer = (T2GUIRenderer *)lbl_80196140->GetUnk00();
        T2GUITextureSection *pSection = g_sections;
        for (TINT i = 0; i < g_defblock->m_iNumSections; i++) {
            void *pTexture = pRenderer->GetTexture(pSection->m_szTextureFile);
            if (pSection->m_pMaterial != TNULL) {
                if (pTexture == TNULL) {
                    pRenderer->DestroyMaterial(pSection->m_pMaterial);
                    pSection->m_pMaterial = TNULL;
                }
            } else if (pTexture) {
                void *pMaterial = pRenderer->CreateMaterial(pTexture);
                pSection->m_pMaterial = (T2GUIMaterial *)pMaterial;
                TFLOAT fInvWidth = 1.0f / (TFLOAT)pRenderer->GetWidth(pMaterial);
                TFLOAT fInvHeight = 1.0f / (TFLOAT)pRenderer->GetHeight(pSection->m_pMaterial);
                pSection->m_fUnk1C = (TFLOAT)pSection->m_iLeft * fInvWidth;
                pSection->m_fUnk20 = (TFLOAT)pSection->m_iTop * fInvHeight;
                pSection->m_fUnk24 = (TFLOAT)pSection->m_iRight * fInvWidth;
                pSection->m_fUnk28 = (TFLOAT)pSection->m_iTop * fInvHeight;
                pSection->m_fUnk2C = (TFLOAT)pSection->m_iRight * fInvWidth;
                pSection->m_fUnk30 = (TFLOAT)pSection->m_iBottom * fInvHeight;
                pSection->m_fUnk34 = (TFLOAT)pSection->m_iLeft * fInvWidth;
                pSection->m_fUnk38 = (TFLOAT)pSection->m_iBottom * fInvHeight;
            }
            pSection++;
        }
    }
}
