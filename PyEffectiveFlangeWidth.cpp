#include "stdafx.h"
#include "PyEffectiveFlangeWidth.h"

void CPyEffectiveFlangeWidth::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   auto broker = pBroker.lock();
   m_pEffectiveFlangeWidth = broker->FindInterface<IEffectiveFlangeWidth>(IID_IEffectiveFlangeWidth);
}

void CPyEffectiveFlangeWidth::Reset()
{
   m_pEffectiveFlangeWidth.reset();
}

bool CPyEffectiveFlangeWidth::GetIgnoreEffectiveFlangeWidthLimits() const
{
   return Lock(m_pEffectiveFlangeWidth)->IgnoreEffectiveFlangeWidthLimits();
}

void CPyEffectiveFlangeWidth::SetIgnoreEffectiveFlangeWidthLimits(bool bIgnore)
{
   Lock(m_pEffectiveFlangeWidth)->IgnoreEffectiveFlangeWidthLimits(bIgnore);
}
