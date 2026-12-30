#include "stdafx.h"
#include "PyEnvironment.h"

void CPyEnvironment::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   auto broker = pBroker.lock();
   m_pEnvironment = broker->FindInterface<IEnvironment>(IID_IEnvironment);
}

void CPyEnvironment::Reset()
{
   m_pEnvironment.reset();
}

pgsTypes::ExposureCondition CPyEnvironment::GetExposureCondition() const
{
   return Lock(m_pEnvironment)->GetExposureCondition();
}

void CPyEnvironment::SetExposureCondition(pgsTypes::ExposureCondition newVal)
{
   Lock(m_pEnvironment)->SetExposureCondition(newVal);
}

Float64 CPyEnvironment::GetRelHumidity() const
{
   return Lock(m_pEnvironment)->GetRelHumidity();
}

void CPyEnvironment::SetRelHumidity(Float64 newVal)
{
   Lock(m_pEnvironment)->SetRelHumidity(newVal);
}
