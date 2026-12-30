#include "stdafx.h"
#include "PyProjectProperties.h"

void CPyProjectProperties::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   auto broker = pBroker.lock();
   m_pProjectProperties = broker->FindInterface<IProjectProperties>(IID_IProjectProperties);
}

void CPyProjectProperties::Reset()
{
   m_pProjectProperties.reset();
}

std::_tstring CPyProjectProperties::GetBridgeName() const
{
   return std::_tstring(Lock(m_pProjectProperties)->GetBridgeName());
}

void CPyProjectProperties::SetBridgeName(const std::_tstring& strName)
{
   Lock(m_pProjectProperties)->SetBridgeName(strName.c_str());
}

std::_tstring CPyProjectProperties::GetBridgeID() const
{
   return std::_tstring(Lock(m_pProjectProperties)->GetBridgeID());
}

void CPyProjectProperties::SetBridgeID(const std::_tstring& strID)
{
   Lock(m_pProjectProperties)->SetBridgeID(strID.c_str());
}

std::_tstring CPyProjectProperties::GetJobNumber() const
{
   return std::_tstring(Lock(m_pProjectProperties)->GetJobNumber());
}

void CPyProjectProperties::SetJobNumber(const std::_tstring& strJobNumber)
{
   Lock(m_pProjectProperties)->SetJobNumber(strJobNumber.c_str());
}

std::_tstring CPyProjectProperties::GetEngineer() const
{
   return std::_tstring(Lock(m_pProjectProperties)->GetEngineer());
}

void CPyProjectProperties::SetEngineer(const std::_tstring& strEngineer)
{
   Lock(m_pProjectProperties)->SetEngineer(strEngineer.c_str());
}

std::_tstring CPyProjectProperties::GetCompany() const
{
   return std::_tstring(Lock(m_pProjectProperties)->GetCompany());
}

void CPyProjectProperties::SetCompany(const std::_tstring& strCompany)
{
   Lock(m_pProjectProperties)->SetCompany(strCompany.c_str());
}

std::_tstring CPyProjectProperties::GetComments() const
{
   return std::_tstring(Lock(m_pProjectProperties)->GetComments());
}

void CPyProjectProperties::SetComments(const std::_tstring& strComments)
{
   Lock(m_pProjectProperties)->SetComments(strComments.c_str());
}
