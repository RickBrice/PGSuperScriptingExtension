#include "stdafx.h"
#include "PyReportManager.h"

void CPyReportManager::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   auto broker = pBroker.lock();
   m_pReportManager = broker->FindInterface<IEAFReportManager>(IID_IEAFReportManager);
}

void CPyReportManager::Reset()
{
   m_pReportManager.reset();
}

IndexType CPyReportManager::GetReportBuilderCount()
{
   return Lock(m_pReportManager)->GetReportBuilderCount();
}

std::vector<std::_tstring> CPyReportManager::GetReportNames()
{
   return Lock(m_pReportManager)->GetReportNames();
}