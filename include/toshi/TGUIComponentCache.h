#ifndef TOSHI_TGUICOMPONENTCACHE_H
#define TOSHI_TGUICOMPONENTCACHE_H

#include "toshi/TObject.h"
#include "toshi/TDList.h"
#include "toshi/TGUIRectangle.h"

class TGUIComponent;

class TGUIComponentCache
{
public:
    struct Data : public TGenericDList::TNode
    {
        const TGUIComponent *pComponent; // 0x08
        void *pData;                     // 0x0C

        Data() : pComponent(TNULL), pData(TNULL) {}

        Data *Next() const { return static_cast<Data *>(m_pNext); }
        Data *Prev() const { return static_cast<Data *>(m_pPrev); }
    };

    TGUIComponentCache();
    TGUIComponentCache &operator=(const TGUIComponentCache &a_rOther);
    ~TGUIComponentCache();

    void *GetData(const TGUIComponent *a_pComponent) const;
    void SetData(const TGUIComponent *a_pComponent, void *a_pData);
    void Invalidate();

    Data *FindData(const TGUIComponent *a_pComponent) const;
    const TGUIRectangle &GetBBox() const { return m_oBBox; }


    static TINT ms_iNumCaches;

private:
    TGUIRectangle m_oBBox; // 0x00
    TDList<Data> m_oList;  // 0x10
};

#endif // TOSHI_TGUICOMPONENTCACHE_H
