#pragma once

#include <EAF/EAFGraphManager.h>
#include <AgentTools.h>
class CPyGraphManager
{
public:
   void Init(std::weak_ptr<WBFL::EAF::Broker> pBroker);
   void Reset();

   IndexType GetGraphBuilderCount();
   std::vector<std::_tstring> GetGraphNames();

private:
   std::weak_ptr<IEAFGraphManager> m_pGraphManager;
};