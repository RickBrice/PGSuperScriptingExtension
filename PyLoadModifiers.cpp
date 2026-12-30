#include "stdafx.h"
#include "PyLoadModifiers.h"

void CPyLoadModifiers::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   auto broker = pBroker.lock();
   m_pLoadModifiers = broker->FindInterface<ILoadModifiers>(IID_ILoadModifiers);
}

void CPyLoadModifiers::Reset()
{
   m_pLoadModifiers.reset();
}

void CPyLoadModifiers::SetDuctilityModifier(ILoadModifiers::Level level, Float64 value)
{
   Lock(m_pLoadModifiers)->SetDuctilityFactor(level, value);
}

ILoadModifiers::Level CPyLoadModifiers::GetDuctilityLevel() const
{
   return Lock(m_pLoadModifiers)->GetDuctilityLevel();
}

Float64 CPyLoadModifiers::GetDuctilityFactor() const
{
   return Lock(m_pLoadModifiers)->GetDuctilityFactor();
}

void CPyLoadModifiers::SetImportanceModifier(ILoadModifiers::Level level, Float64 value)
{
   Lock(m_pLoadModifiers)->SetImportanceFactor(level, value);
}

ILoadModifiers::Level CPyLoadModifiers::GetImportanceLevel() const
{
   return Lock(m_pLoadModifiers)->GetImportanceLevel();
}

Float64 CPyLoadModifiers::GetImportanceFactor() const
{
   return Lock(m_pLoadModifiers)->GetImportanceFactor();
}

void CPyLoadModifiers::SetRedundancyModifier(ILoadModifiers::Level level, Float64 value)
{
   Lock(m_pLoadModifiers)->SetRedundancyFactor(level, value);
}

ILoadModifiers::Level CPyLoadModifiers::GetRedundancyLevel() const
{
   return Lock(m_pLoadModifiers)->GetRedundancyLevel();
}

Float64 CPyLoadModifiers::GetRedundancyFactor() const
{
   return Lock(m_pLoadModifiers)->GetRedundancyFactor();
}
