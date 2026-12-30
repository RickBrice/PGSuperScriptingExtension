#include "stdafx.h"
#include "bindings.h"

void CPyPGSuper::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   m_pBroker = pBroker;
   auto broker = pBroker.lock();
   m_pVersionInfo = broker->FindInterface<IVersionInfo>(IID_IVersionInfo);

   m_Properties.Init(pBroker);
   m_Environment.Init(pBroker);
   m_Roadway.Init(pBroker);

   m_Views.Init(pBroker);
   m_GraphManager.Init(pBroker);
   m_ReportManager.Init(pBroker);

   m_LoadModifiers.Init(pBroker);

   m_Bridge.Init(pBroker);
   m_PointOfInterest.Init(pBroker);

   m_Limits.Init(pBroker);

   m_EffectiveFlangeWidth.Init(pBroker);

   m_LossParameters.Init(pBroker);

   m_MomentCapacity.Init(pBroker);

   m_Intervals.Init(pBroker);
   m_StrandGeometry.Init(pBroker);
   m_SectionProperties.Init(pBroker);
   m_TendonGeometry.Init(pBroker);
   m_ProductForces.Init(pBroker);
   m_CombinedForces.Init(pBroker);
   m_LimitStateForces.Init(pBroker);
}

void CPyPGSuper::Reset()
{
   m_pBroker.reset();
   m_Properties.Reset();
   m_Environment.Reset();
   m_Roadway.Reset();
   m_Limits.Reset();

   m_Views.Reset();
   m_GraphManager.Reset();
   m_ReportManager.Reset();

   m_LoadModifiers.Reset();

   m_Bridge.Reset();
   m_PointOfInterest.Reset();

   m_EffectiveFlangeWidth.Reset();

   m_LossParameters.Reset();

   m_MomentCapacity.Reset();

   m_Intervals.Reset();
   m_StrandGeometry.Reset();
   m_SectionProperties.Reset();
   m_TendonGeometry.Reset();
   m_ProductForces.Reset();
   m_CombinedForces.Reset();
   m_LimitStateForces.Reset();
   m_pVersionInfo.reset();
}

std::string CPyPGSuper::GetVersionString() const
{
   USES_CONVERSION;
   return T2A(Lock(m_pVersionInfo)->GetVersionString(false));
}

std::string CPyPGSuper::GetVersionStringWithBuildNumber() const
{
   USES_CONVERSION;
   return T2A(Lock(m_pVersionInfo)->GetVersionString(true));
}

std::string CPyPGSuper::GetVersion() const
{
   USES_CONVERSION;
   return T2A(Lock(m_pVersionInfo)->GetVersion(false));
}

std::string CPyPGSuper::GetVersionWithBuildNumber() const
{
   USES_CONVERSION;
   return T2A(Lock(m_pVersionInfo)->GetVersion(true));
}

CPyProjectProperties CPyPGSuper::Properties()
{
   return m_Properties;
}

CPyEnvironment CPyPGSuper::Environment()
{
   return m_Environment;
}

CPyRoadway CPyPGSuper::Roadway()
{
   return m_Roadway;
}

CPyViews CPyPGSuper::Views()
{
   return m_Views;
}

CPyGraphManager CPyPGSuper::Graphs()
{
   return m_GraphManager;
}

CPyReportManager CPyPGSuper::Reports()
{
   return m_ReportManager;
}

CPyLoadModifiers CPyPGSuper::LoadModifiers()
{
   return m_LoadModifiers;
}

std::shared_ptr<CPyEdit> CPyPGSuper::Edit(const std::_tstring& name)
{
   return std::make_shared<CPyEdit>(m_pBroker, name);
}

py::list CPyPGSuper::Status()
{
   return Scripting::StatusItem::GetItems(m_pBroker);
}

CPyBridge CPyPGSuper::Bridge()
{
   return m_Bridge;
}

CPyPointOfInterest CPyPGSuper::PointOfInterest()
{
   return m_PointOfInterest;
}

CPyLimits CPyPGSuper::Limits()
{
   return m_Limits;
}

CPyEffectiveFlangeWidth CPyPGSuper::EffectiveFlangeWidth()
{
   return m_EffectiveFlangeWidth;
}

CPyLossParameters CPyPGSuper::LossParameters()
{
   return m_LossParameters;
}

CPyMomentCapacity CPyPGSuper::MomentCapacity()
{
   return m_MomentCapacity;
}

CPyIntervals CPyPGSuper::Intervals() { return m_Intervals; }
CPyStrandGeometry CPyPGSuper::StrandGeometry() { return m_StrandGeometry; }
CPySectionProperties CPyPGSuper::SectionProperties() { return m_SectionProperties; }
CPyTendonGeometry CPyPGSuper::TendonGeometry() { return m_TendonGeometry; }
CPyProductForces CPyPGSuper::ProductForces() { return m_ProductForces; }
CPyCombinedForces CPyPGSuper::CombinedForces() { return m_CombinedForces; }
CPyLimitStateForces CPyPGSuper::LimitStateForces() { return m_LimitStateForces; }
