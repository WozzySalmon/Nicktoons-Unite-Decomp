#ifndef GAME_ASAVELOADJOBS_H
#define GAME_ASAVELOADJOBS_H

#include "toshi/T2DList.h"
#include "toshi/TFileStream.h"
#include "toshi/TManagedModel.h"
#include "toshi/TString8.h"
#include "toshi/TRefCounted.h"

class TKeyframeLibrary;

// The classes are in the original's order (it sets the order of the
// vtables and of the inline destructors in game/AAssetStreaming.cpp). The
// stream jobs that aren't OpenBarnyard's have no counterparts in the
// available Toshi sources; they are named after their Process functions. Each is a
// TTRBStreamJob that, once its file is read on the stream thread, queues one
// or two steps (ASaveLoadJob) to run on the main thread. A step points back
// at its job. All their destructors are inline: the original emits them at
// the end of the unit, and a job's destructor inlines its steps' and its
// bases' (the derived vtable stores are dead and dropped). The jobs declare
// no destructor: with a declared empty one the register numbers differ.

// A main-thread step: a list node, a flag, then the vtable pointer at 0xC,
// with one pure virtual. Its vtable is _vt.12ASaveLoadJob (_vt.12ASaveLoadJob).
class ASaveLoadJob : public T2GenericDList::Node {
public:
    virtual ~ASaveLoadJob() {}
    virtual void Process() = 0;

    TBOOL m_bUnk8; // 0x8
};

// OpenBarnyard's AMainThreadJob: an intrusive-list node, a finished flag,
// then the vtable pointer. The older game has only BeginJob and RunJob.
class AMainThreadJob : public T2DList<AMainThreadJob>::Node {
public:
    AMainThreadJob() : m_bIsFinished(TFALSE) {}
    virtual ~AMainThreadJob() {}
    virtual void BeginJob() = 0;
    virtual TBOOL RunJob() = 0;

    TBOOL IsFinished() const { return m_bIsFinished; }

    TBOOL m_bIsFinished;
};

// OpenBarnyard's AKeyframeLibStreamJob.
class AKeyframeLibStreamJob : public TFileStreamJob {
public:
    AKeyframeLibStreamJob();
    virtual ~AKeyframeLibStreamJob() {}
    virtual void Process();

    TKeyframeLibrary *m_pLibrary;
    TCHAR m_szName[64];
};

// Builds the job's object from its TRB (AStreamTexturesStep::Process).
class AStreamTexturesStep : public ASaveLoadJob {
public:
    virtual ~AStreamTexturesStep() {}
    virtual void Process();

    class AStreamTexturesJob *m_pJob; // 0x10
};

class AStreamTexturesJob : public TTRBStreamJob {
public:
    virtual void Process();

    void *m_pTextures;              // 0x50
    AStreamTexturesStep m_oLoadStep;     // 0x54
};

// Loads the job's model from its TRB (AStreamModelStep::Process).
class AStreamModelStep : public ASaveLoadJob {
public:
    virtual ~AStreamModelStep() {}
    virtual void Process();

    class AStreamModelJob *m_pJob; // 0x10
};

class AStreamModelJob : public TTRBStreamJob {
public:
    virtual void Process();

    TModel *m_pModel;         // 0x50: made by CreateModel from the file name
    AStreamModelStep m_oLoadStep;     // 0x54
};

// Gives the loaded model to the job's managed model and marks the job done
// (AStreamManagedModelStep::Process).
class AStreamManagedModelStep : public ASaveLoadJob {
public:
    virtual ~AStreamManagedModelStep() {}
    virtual void Process();

    class AStreamManagedModelJob *m_pJob; // 0x10
};

class AStreamManagedModelJob : public AStreamModelJob {
public:
    virtual void Process();

    TManagedModel *m_pModelRef;  // 0x68
    AStreamManagedModelStep m_oAssignStep;        // 0x6C
    T2GenericDList::Node *m_pNextStep; // 0x80: another step to queue, if any
};

// OpenBarnyard's AModelLoaderJob, before the cancel callback was added: it
// keeps the TRB to load into and makes the model itself in BeginJob.
class AModelLoaderJob : public AMainThreadJob {
public:
    AModelLoaderJob();
    virtual ~AModelLoaderJob();

    virtual void BeginJob();
    virtual TBOOL RunJob();
    void InitJob(TManagedModel *a_pModelRef, TTRB *a_pTRB, const TCHAR *a_szFileName);

    TTRBStreamJob m_oStreamJob;  // 0x10
    TManagedModel *m_pModelRef;  // 0x60
    TTRB *m_pTRB;                // 0x64
    TString8 m_FileName;         // 0x68
    TModel *m_pModel;            // 0x74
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

#endif
