#ifndef TOSHI_TGUICOMPONENTCACHE_H
#define TOSHI_TGUICOMPONENTCACHE_H

#include "toshi/TObject.h"
#include "toshi/TDList.h"

class TGUIComponent;

class TGUIComponentCache
{
public:
    struct Data : public TGenericDList::TNode
    {
        const TGUIComponent *pComponent; // 0x08
        void *pData;                     // 0x0C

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

    TINT GetUnk8() const { return m_uiUnk8; }
    TINT GetUnkC() const { return m_uiUnkC; }

    static TINT ms_iNumCaches;

private:
    TUINT m_uiUnk0;        // 0x00
    TUINT m_uiUnk4;        // 0x04
    TUINT m_uiUnk8;        // 0x08
    TUINT m_uiUnkC;        // 0x0C
    TDList<Data> m_oList;  // 0x10
};

#endif // TOSHI_TGUICOMPONENTCACHE_H
