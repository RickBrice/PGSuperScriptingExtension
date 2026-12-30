#include "stdafx.h"
#include "PyPointOfInterest.h"

void CPyPointOfInterest::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   auto broker = pBroker.lock();
   m_pPoi = broker->FindInterface<IPointOfInterest>(IID_IPointOfInterest);
}

void CPyPointOfInterest::Reset()
{
   m_pPoi.reset();
}

std::vector<pgsPointOfInterest> CPyPointOfInterest::GetPointsOfInterest(const CSegmentKey& segmentKey) const
{
   PoiList poiList;
   Lock(m_pPoi)->GetPointsOfInterest(segmentKey, &poiList);
   std::vector<pgsPointOfInterest> vPoi;
   MakePoiVector(poiList, &vPoi);
   return vPoi;
}

std::vector<pgsPointOfInterest> CPyPointOfInterest::GetSpanPointsOfInterest(const CSpanKey& spanKey) const
{
   PoiList poiList;
   Lock(m_pPoi)->GetPointsOfInterest(spanKey, &poiList);
   std::vector<pgsPointOfInterest> vPoi;
   MakePoiVector(poiList, &vPoi);
   return vPoi;
}
