// Unit 0x7F060BF0-0x7F060D94.
#include <new>
#include "toshi/T2GlobalAllocator.h"
#include "game/TUnk7F060BF0.h"

// --- The scene loader: the graphics files and their textures.

TUnk7F060BF0 *TUnk7F060BF0::ms_pSingleton;

TINT TUnk7F060BF0::ms_iUnk801958BC;

// The list's instances, written after the loader's functions as in the original.
template<> void T2DList<TUnk7F060FA4>::PushBack(TUnk7F060FA4 *a_pItem);
template<> T2DList<TUnk7F060FA4>::Iterator T2DList<TUnk7F060FA4>::Begin() const;
template<> T2DList<TUnk7F060FA4>::Iterator T2DList<TUnk7F060FA4>::End() const;

TUnk7F060FA4 *TUnk7F060BF0::LoadTextures(TTRB *a_pTRB, const TCHAR *a_szName)
{
    TUnk7F060FA4 *pFile = new TUnk7F060FA4;
    pFile->m_oName = a_szName;
    if (pFile->Load(a_pTRB) == TFALSE) {
        delete pFile;
        pFile = TNULL;
    }
    m_oFiles.PushBack(pFile);
    return pFile;
}

TUnk7F060FA4Texture *TUnk7F060BF0::FindTexture(const TCHAR *a_szName, TUnk7F060FA4 **a_ppFile, TINT *a_piIndex)
{
    T2DList<TUnk7F060FA4>::Iterator it = m_oFiles.Begin();
    while (it != m_oFiles.End()) {
        TUnk7F060FA4 *pFile = it;
        TINT iIndex = pFile->FindTextureIndex(a_szName);
        if (iIndex != -1) {
            TUnk7F060FA4Texture *pTexture = pFile->GetTextureAt(iIndex);
            if (a_ppFile != TNULL)
                *a_ppFile = pFile;
            if (a_piIndex != TNULL)
                *a_piIndex = iIndex;
            return pTexture;
        }
        ++it;
    }
    return TNULL;
}

template<> void T2DList<TUnk7F060FA4>::PushBack(TUnk7F060FA4 *a_pItem)
{
    T2DList<TUnk7F060FA4>::Node *pRoot = static_cast<T2DList<TUnk7F060FA4>::Node *>(&m_oRoot);
    a_pItem->InsertBefore(pRoot);
}

template<> T2DList<TUnk7F060FA4>::Iterator T2DList<TUnk7F060FA4>::Begin() const
{
    return Iterator(m_oRoot.m_pNext);
}

template<> T2DList<TUnk7F060FA4>::Iterator T2DList<TUnk7F060FA4>::End() const
{
    return Iterator(const_cast<T2GenericDList::Node *>(&m_oRoot));
}
