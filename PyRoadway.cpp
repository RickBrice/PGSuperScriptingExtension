#include "stdafx.h"
#include "PyRoadway.h"

void CPyRoadway::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   auto broker = pBroker.lock();
   m_pAlignment = broker->FindInterface<IRoadwayData>(IID_IRoadwayData);
}

void CPyRoadway::Reset()
{
   m_pAlignment.reset();
}

void CPyRoadway::SetAlignmentData(const AlignmentData2& data)
{
   Lock(m_pAlignment)->SetAlignmentData2(data);
}

AlignmentData2 CPyRoadway::GetAlignmentData() const
{
   return Lock(m_pAlignment)->GetAlignmentData2();
}

void CPyRoadway::SetProfileData(const ProfileData2& data)
{
   Lock(m_pAlignment)->SetProfileData2(data);
}

ProfileData2 CPyRoadway::GetProfileData() const
{
   return Lock(m_pAlignment)->GetProfileData2();
}

void CPyRoadway::SetRoadwaySectionData(const RoadwaySectionData& data)
{
   Lock(m_pAlignment)->SetRoadwaySectionData(data);
}

RoadwaySectionData CPyRoadway::GetRoadwaySectionData() const
{
   return Lock(m_pAlignment)->GetRoadwaySectionData();
}

