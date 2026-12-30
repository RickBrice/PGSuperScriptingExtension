#include "stdafx.h"
#include "PyGraphManager.h"

void CPyGraphManager::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   auto broker = pBroker.lock();
   m_pGraphManager = broker->FindInterface<IEAFGraphManager>(IID_IEAFGraphManager);
}

void CPyGraphManager::Reset()
{
   m_pGraphManager.reset();
}

IndexType CPyGraphManager::GetGraphBuilderCount()
{
   return Lock(m_pGraphManager)->GetGraphBuilderCount();
}

std::vector<std::_tstring> CPyGraphManager::GetGraphNames()
{
   return Lock(m_pGraphManager)->GetGraphNames();
}
