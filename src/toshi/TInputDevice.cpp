// Unit 0x7F2A7F80-0x7F2A872C (the end of the old game/Unk7F2A7E70.cpp):
// TInputDevice (include/toshi/TInputInterface.h), as in OpenBarnyard.

#include <new>
#include "toshi/TInputInterface.h"

TDEFINE_CLASS_NORUNTIME(TInputDevice, TObject, 0x10000, 1);

TInputDevice::TInputDevice()
    : m_Repeats(0, 16), m_Array2(0, 16)
{
    m_bUnknown = TFALSE;
    m_bIsAcquired = TFALSE;
    m_pInputInterface = TNULL;
}

TInputDevice::~TInputDevice()
{
}

void TInputDevice::SetInputInterface(TInputInterface *a_pInterface)
{
    m_pInputInterface = a_pInterface;
}

TBOOL TInputDevice::StartRepeat(Doodad a_iDoodad, TFLOAT a_fFirstRepeatTime, TFLOAT a_fRepeatTime)
{
    TArray<RepeatInfo>::Iterator it = m_Repeats.Begin();
    TArray<RepeatInfo>::Iterator itEnd = m_Repeats.End();
    for (; it.Index() != itEnd.Index(); ++it) {
        if ((*it).iDoodad == a_iDoodad) {
            (*it).fRepeatTime = a_fRepeatTime;
            return TTRUE;
        }
    }

    RepeatInfo oInfo;
    oInfo.iDoodad = a_iDoodad;
    oInfo.fLeftTime = a_fFirstRepeatTime;
    oInfo.fRepeatTime = a_fRepeatTime;
    m_Repeats.Push(oInfo);
    return TTRUE;
}

void TInputDevice::StopRepeat(Doodad a_iDoodad)
{
    TArray<RepeatInfo>::Iterator it = m_Repeats.Begin();
    TArray<RepeatInfo>::Iterator itEnd = m_Repeats.End();
    for (; it.Index() != itEnd.Index(); ++it) {
        if ((*it).iDoodad == a_iDoodad) {
            if (m_Repeats.Size() > 1)
                *it = m_Repeats[m_Repeats.Size() - 1];
            if (m_Repeats.Size() > 0)
                m_Repeats.Pop();
            return;
        }
    }
}

void TInputDevice::StopAllRepeats()
{
    m_Repeats.Clear();
}

TINT TInputDevice::ProcessRepeats(EventEmitter &a_rEmitter, TFLOAT a_fDeltaTime)
{
    TINT iNumProcessed = 0;

    for (TINT i = 0; i < m_Repeats.Size();) {
        RepeatInfo &rRepeat = m_Repeats[i];

        if (!IsDown(rRepeat.iDoodad)) {
            if (m_Repeats.Size() > 1)
                rRepeat = m_Repeats[m_Repeats.Size() - 1];
            if (m_Repeats.Size() > 0)
                m_Repeats.Pop();
        } else {
            rRepeat.fLeftTime -= a_fDeltaTime;
            if (!(rRepeat.fLeftTime > 0.0f)) {
                rRepeat.fLeftTime = rRepeat.fRepeatTime;
                ThrowRepeatEvent(a_rEmitter, &rRepeat, a_fDeltaTime);
                iNumProcessed += 1;
            }
            i++;
        }
    }

    return iNumProcessed;
}

void TInputDevice::ThrowRepeatEvent(EventEmitter &a_rEmitter, RepeatInfo *a_pRepeatInfo, TFLOAT a_fDeltaTime)
{
    a_rEmitter.Throw(TInputInterface::InputEvent(this, a_pRepeatInfo->iDoodad, TInputInterface::EVENT_TYPE_REPEAT));
}
