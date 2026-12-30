#include "stdafx.h"
#include "PyLimits.h"

void CPyLimits::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   auto broker = pBroker.lock();
   m_pLimits = broker->FindInterface<ILimits>(IID_ILimits);
}

void CPyLimits::Reset()
{
   m_pLimits.reset();
}

Float64 CPyLimits::GetMaxSlabFc(pgsTypes::ConcreteType concType) const
{
   return Lock(m_pLimits)->GetMaxSlabFc(concType);
}

Float64 CPyLimits::GetMaxSegmentFci(pgsTypes::ConcreteType concType) const
{
   return Lock(m_pLimits)->GetMaxSegmentFci(concType);
}

Float64 CPyLimits::GetMaxSegmentFc(pgsTypes::ConcreteType concType) const
{
   return Lock(m_pLimits)->GetMaxSegmentFc(concType);
}

Float64 CPyLimits::GetMaxClosureFci(pgsTypes::ConcreteType concType) const
{
   return Lock(m_pLimits)->GetMaxClosureFci(concType);
}

Float64 CPyLimits::GetMaxClosureFc(pgsTypes::ConcreteType concType) const
{
   return Lock(m_pLimits)->GetMaxClosureFc(concType);
}

Float64 CPyLimits::GetMaxConcreteUnitWeight(pgsTypes::ConcreteType concType) const
{
   return Lock(m_pLimits)->GetMaxConcreteUnitWeight(concType);
}

Float64 CPyLimits::GetMaxConcreteAggSize(pgsTypes::ConcreteType concType) const
{
   return Lock(m_pLimits)->GetMaxConcreteAggSize(concType);
}
