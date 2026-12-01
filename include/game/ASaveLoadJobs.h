#ifndef GAME_ASAVELOADJOBS_H
#define GAME_ASAVELOADJOBS_H

#include "toshi/T2DList.h"
#include "toshi/TFileStream.h"
#include "toshi/TManagedModel.h"
#include "toshi/TString8.h"
#include "toshi/TRefCounted.h"

class TKeyframeLibrary;

// OpenBarnyard's AMainThreadJob: an intrusive-list node, a finished flag,
// then the vtable pointer. The older game has only BeginJob and RunJob.
class AMainThreadJob : public T2DList<AMainThreadJob>::Node {
public:
    virtual ~AMainThreadJob();
    virtual void BeginJob() = 0;
    virtual TBOOL RunJob() = 0;

    TBOOL m_bIsFinished;
};

// OpenBarnyard's AModelLoaderJob, before the cancel callback was added.
class AModelLoaderJob : public AMainThreadJob {
public:
    AModelLoaderJob();
    virtual ~AModelLoaderJob();

    virtual void BeginJob();
    virtual TBOOL RunJob();
    void InitJob(TManagedModel *a_pModelRef, TTRB *a_pTRB, const TCHAR *a_szFileName);

    TTRBStreamJob m_oStreamJob;
    TManagedModel *m_pModelRef;
    TModel *m_pModel;
    TString8 m_FileName;
    TBOOL m_bCanBeCanceled;
};

// OpenBarnyard's AMatLibLoaderJob, before the output and memory-block
// pointers were added.
class AMatLibLoaderJob : public AMainThreadJob {
public:
    AMatLibLoaderJob();
    virtual ~AMatLibLoaderJob();

    virtual void BeginJob();
    virtual TBOOL RunJob();
    void InitJob(const TCHAR *a_szFileName, TTRB *a_pTRB);

    TTRBStreamJob m_oStreamJob;
    TString8 m_FileName;
    TTRB *m_pTRB;
    void *m_pMatLib;
};

// OpenBarnyard's AKeyframeLibStreamJob.
class AKeyframeLibStreamJob : public TFileStreamJob {
public:
    AKeyframeLibStreamJob();
    virtual ~AKeyframeLibStreamJob();
    virtual void Process();

    TKeyframeLibrary *m_pLibrary;
    TCHAR m_szName[64];
};

// The other stream jobs in this unit have no counterparts in the available
// Toshi sources. They are named after their Process functions. The classes
// with a TTRBStreamJob and a second TFileStreamJob base keep both bases, as
// shown by the two vtable pointers their destructors restore.
class TUnk7F23F36CBase : public TFileStreamJob {
public:
    TUnk7F23F36CBase() : TFileStreamJob(TNULL) {}
};

class TUnk7F23F36C : public TTRBStreamJob {
public:
    virtual ~TUnk7F23F36C();
    virtual void Process();

    TUINT8 m_unk50[0x18];
    TUINT32 m_unk68;
    T2GenericDList::Node m_oNode6C;
    TUINT8 m_unk74[8];
    TUnk7F23F36C *m_pSelf7C;
    TFileStreamJob *m_pUnk80;
};

class TUnk7F23F3BC : public TRefCounted, public TFileStreamJob {
public:
    TUnk7F23F3BC() : TFileStreamJob(TNULL) {}
    virtual ~TUnk7F23F3BC();
    virtual void Process();

    TTRBStreamJob *m_pUnk10;
};

class TUnk7F23F2D8 : public TTRBStreamJob {
public:
    virtual ~TUnk7F23F2D8();
    virtual void Process();

    void *m_unk50;
    T2GenericDList::Node m_oNode54;
    TUINT8 m_unk5C[8];
    TUnk7F23F2D8 *m_pSelf64;
};

class TUnk7F23F340 : public TRefCounted, public TFileStreamJob {
public:
    TUnk7F23F340() : TFileStreamJob(TNULL) {}
    virtual ~TUnk7F23F340();
    virtual void Process();

    TTRBStreamJob *m_pUnk10;
};

class TUnk7F23F250 : public TTRBStreamJob {
public:
    virtual ~TUnk7F23F250();
    virtual void Process();

    void *m_unk50;
    T2GenericDList::Node m_oNode54;
    TUINT8 m_unk5C[8];
    TUnk7F23F250 *m_pSelf64;
};

class TUnk7F23F294 : public TRefCounted, public TFileStreamJob {
public:
    TUnk7F23F294() : TFileStreamJob(TNULL) {}
    virtual ~TUnk7F23F294();
    virtual void Process();

    TTRBStreamJob *m_pUnk10;
};

#endif
