#include "stdafx.h"
#include "PyMomentCapacity.h"

void CPyMomentCapacity::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   auto broker = pBroker.lock();
   m_pMomentCapacity = broker->FindInterface<IMomentCapacity>(IID_IMomentCapacity);
}

void CPyMomentCapacity::Reset()
{
   m_pMomentCapacity.reset();
}

const MINMOMENTCAPDETAILS& CPyMomentCapacity::GetMinMomentCapacityDetails(IntervalIndexType intervalIdx, const pgsPointOfInterest& poi, bool bPositiveMoment)
{
   return *(Lock(m_pMomentCapacity)->GetMinMomentCapacityDetails(intervalIdx, poi, bPositiveMoment));
}
