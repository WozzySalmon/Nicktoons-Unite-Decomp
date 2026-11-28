// Unit 0x7F2AA514-0x7F2AAF18 (was game/Unk7F2AA514.cpp): TInputInterface
// and its events (include/toshi/TInputInterface.h), as in OpenBarnyard.
// ProcessEvents brackets the devices' updates with two functions of the
// GameCube controller's unit; ReleaseAllDevices returns TTRUE and only
// removes a device from the list when it is in one.

#include <new>
#include "toshi/TInputInterface.h"

// In game/Unk7F2AAF18.cpp (TInputGCDeviceController), not decompiled yet.
void TInputInterface_Unk7F2ABA58() __asm__("fn_7F2ABA58");
void TInputInterface_Unk7F2ABA80() __asm__("fn_7F2ABA80");

// The loops keep their end in a named iterator and compare the two as
// pointers: TNodeList's operator!= is an inline function returning a TBOOL,
// which leaves a 0/1 value to test, and makes GCC jump to the test at the
// end; the original tests the pointers directly, once before the loop.
// Each ProcessEvents loop is in its own block, so the second reuses the
// first one's stack slots (swapped). The `(a != 0) & (b != 0)` of
// AcquireAll and the others is OpenBarnyard's `bResult &= ...` with
// C++ bools.
typedef TNodeList<TInputDevice>::Iterator DeviceIterator;

TDEFINE_CLASS_NORUNTIME(TInputInterface, TObject, 0x10000, 1);

TInputInterface::DeviceStatusEvent::DeviceStatusEvent(TInputDevice *a_pDevice, DEVICESTATUS a_eStatus)
{
    pDevice = a_pDevice;
    eStatus = a_eStatus;
}

TInputInterface::InputEvent::InputEvent(TInputDevice *a_pDevice, TINT a_iDoodad, EVENT_TYPE a_eEventType)
{
    m_pSource = a_pDevice;
    m_iDoodad = a_iDoodad;
    m_eEventType = a_eEventType;
    m_iAxisCount = 0;
    m_bIsMagnitudeFloat = TFALSE;
    m_wszString[0] = 0;
}

TInputInterface::InputEvent::InputEvent(TInputDevice *a_pDevice, TINT a_iDoodad, EVENT_TYPE a_eEventType,
                                        TFLOAT a_fMagnitude1, TFLOAT a_fMagnitude2)
{
    m_pSource = a_pDevice;
    m_iDoodad = a_iDoodad;
    m_eEventType = a_eEventType;
    m_Magnitude.Floats[0] = a_fMagnitude1;
    m_Magnitude.Floats[1] = a_fMagnitude2;
    m_iAxisCount = 2;
    m_bIsMagnitudeFloat = TTRUE;
    m_wszString[0] = 0;
}

TINT TInputInterface::InputEvent::GetMagnitudeInt(TINT a_iAxis) const
{
    if (m_bIsMagnitudeFloat) {
        if (!(m_Magnitude.Floats[a_iAxis] < -0.5f))
            return m_Magnitude.Floats[a_iAxis] > 0.5f;

        return -1;
    }

    return m_Magnitude.Ints[a_iAxis];
}

TFLOAT TInputInterface::InputEvent::GetMagnitudeFloat(TINT a_iAxis) const
{
    if (m_bIsMagnitudeFloat)
        return m_Magnitude.Floats[a_iAxis];

    return (TFLOAT)m_Magnitude.Ints[a_iAxis];
}

// The original has a function here that nothing calls, so the linker left it
// out; its strings are still in .rodata (TSTRIPPED in include/toshi/Defines.h).
// They look like an event's description: the button, the event type and the
// magnitudes.
TSTRIPPED void TInputInterface_StrippedStrings(const TCHAR **a_ppOut)
{
    a_ppOut[0] = "%s - %s";
    a_ppOut[1] = " (";
    a_ppOut[2] = "%f";
    a_ppOut[3] = "%d";
    a_ppOut[4] = ")";
    a_ppOut[5] = ", ";
    a_ppOut[6] = "GONEDOWN";
    a_ppOut[7] = "GONEUP";
    a_ppOut[8] = "REPEAT";
    a_ppOut[9] = "MOVEDABS";
    a_ppOut[10] = "MOVEDREL";
    a_ppOut[11] = "UNKNOWN";
}

TInputInterface::TInputInterface()
    : m_bIsExclusiveMode(TFALSE), m_InputEventEmitter(this), m_DeviceStatusEmitter(this)
{
}

TInputInterface::~TInputInterface()
{
}

// The current device's iterator starts at TNULL (a dead store in the
// original) and is the one used throughout the loop's body.
TBOOL TInputInterface::ReleaseAllDevices()
{
    DeviceIterator it = TNULL;
    DeviceIterator end = m_DeviceList.End();
    DeviceIterator next = m_DeviceList.Begin();
    for (it = next; (TInputDevice *)it != end; it = next) {
        next++;

        it->Unacquire();
        it->Release();
        if (it->IsLinked())
            it->Remove();
        delete (TInputDevice *)it;
    }
    return TTRUE;
}

TBOOL TInputInterface::AcquireAll()
{
    TBOOL bResult = TTRUE;
    for (DeviceIterator it = m_DeviceList.Begin(), end = m_DeviceList.End(); (TInputDevice *)it != end; it++)
        bResult = (bResult != TFALSE) & (it->Acquire() != TFALSE);
    return bResult;
}

TBOOL TInputInterface::UnacquireAll()
{
    TBOOL bResult = TTRUE;
    for (DeviceIterator it = m_DeviceList.Begin(), end = m_DeviceList.End(); (TInputDevice *)it != end; it++)
        bResult = (bResult != TFALSE) & (it->Unacquire() != TFALSE);
    return bResult;
}

TBOOL TInputInterface::FlushAll()
{
    TBOOL bResult = TTRUE;
    for (DeviceIterator it = m_DeviceList.Begin(), end = m_DeviceList.End(); (TInputDevice *)it != end; it++)
        bResult = (bResult != TFALSE) & (it->Flush() != TFALSE);
    return bResult;
}

TINT TInputInterface::ProcessEvents(TFLOAT a_fDeltaTime)
{
    TInputInterface_Unk7F2ABA58();
    TINT iNumProcessed = 0;

    {
        for (DeviceIterator it = m_DeviceList.Begin(), end = m_DeviceList.End(); (TInputDevice *)it != end; it++) {
            if (it->IsAcquired())
                it->Update(a_fDeltaTime);
        }
    }

    TInputInterface_Unk7F2ABA80();

    for (DeviceIterator it = m_DeviceList.Begin(), end = m_DeviceList.End(); (TInputDevice *)it != end; it++) {
        if (it->IsAcquired())
            iNumProcessed += it->ProcessEvents(m_InputEventEmitter, a_fDeltaTime);
    }

    return iNumProcessed;
}

void TInputInterface::StopAllRepeats()
{
    for (DeviceIterator it = m_DeviceList.Begin(), end = m_DeviceList.End(); (TInputDevice *)it != end; it++)
        it->StopAllRepeats();
}

void TInputInterface::SetExclusiveMode(TBOOL a_bIsExclusive)
{
    m_bIsExclusiveMode = a_bIsExclusive;
}

TBOOL TInputInterface::GetExclusiveMode() const
{
    return m_bIsExclusiveMode;
}

void TInputInterface::AddDevice(TInputDevice *a_pDevice)
{
    if (a_pDevice != TNULL) {
        m_DeviceList.InsertTail(a_pDevice);
        a_pDevice->SetInputInterface(this);
    }
}

TBOOL TInputInterface::InputEvent::StartRepeat(TFLOAT a_fFirstRepeatTime, TFLOAT a_fRepeatTime) const
{
    return m_pSource->StartRepeat(m_iDoodad, a_fFirstRepeatTime, a_fRepeatTime);
}

TBOOL TInputInterface::InputEvent::StartRepeat() const
{
    return m_pSource->StartRepeat(m_iDoodad, 0.0f, 0.0f);
}

TInputDevice *TInputInterface::GetDeviceByIndex(const TClass *a_pClass, TUINT a_uiIndex)
{
    for (DeviceIterator it = m_DeviceList.Begin(), end = m_DeviceList.End(); (TInputDevice *)it != end; it++) {
        TInputDevice *pDevice = it;
        if (pDevice->GetClass()->IsA(a_pClass)) {
            if (a_uiIndex-- == 0)
                return pDevice;
        }
    }
    return TNULL;
}
