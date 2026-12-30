#pragma once

#include "PyProjectProperties.h"
#include "PyEnvironment.h"
#include "PyRoadway.h"
#include "PyViews.h"
#include "PyGraphManager.h"
#include "PyReportManager.h"
#include "PyLoadModifiers.h"
#include "PyBridge.h"
#include "PyPointOfInterest.h"
#include "PyLimits.h"
#include "PyEffectiveFlangeWidth.h"
#include "PyLossParameters.h"
#include "PyMomentCapacity.h"
#include "PyAnalysis.h"

#include <IFace\VersionInfo.h>
#include "PyEdit.h"
#include "StatusItem.h"


class CPyPGSuper
{
public:
   void Init(std::weak_ptr<WBFL::EAF::Broker> pBroker);
   void Reset();

   std::string GetVersionString() const;
   std::string GetVersionStringWithBuildNumber() const;

   std::string GetVersion() const;
   std::string GetVersionWithBuildNumber() const;

   /// Several changes as one step in the Undo list. See CPyEdit
   std::shared_ptr<CPyEdit> Edit(const std::_tstring& name);

   /// The items of the Status Center, as a list of Scripting::StatusItem
   py::list Status();

   CPyProjectProperties Properties();
   CPyEnvironment Environment();
   CPyRoadway Roadway();
   CPyViews Views();
   CPyGraphManager Graphs();
   CPyReportManager Reports();
   CPyLoadModifiers LoadModifiers();
   CPyBridge Bridge();
   CPyPointOfInterest PointOfInterest();
   CPyLimits Limits();
   CPyEffectiveFlangeWidth EffectiveFlangeWidth();
   CPyLossParameters LossParameters();
   CPyMomentCapacity MomentCapacity();

   CPyIntervals Intervals();
   CPyStrandGeometry StrandGeometry();
   CPySectionProperties SectionProperties();
   CPyTendonGeometry TendonGeometry();
   CPyProductForces ProductForces();
   CPyCombinedForces CombinedForces();
   CPyLimitStateForces LimitStateForces();

private:
   std::weak_ptr<WBFL::EAF::Broker> m_pBroker;
   std::weak_ptr<IVersionInfo> m_pVersionInfo;

   CPyProjectProperties m_Properties;
   CPyEnvironment m_Environment;
   CPyRoadway m_Roadway;
   CPyViews m_Views;
   CPyGraphManager m_GraphManager;
   CPyReportManager m_ReportManager;
   CPyLoadModifiers m_LoadModifiers;
   CPyBridge m_Bridge;
   CPyPointOfInterest m_PointOfInterest;
   CPyLimits m_Limits;
   CPyEffectiveFlangeWidth m_EffectiveFlangeWidth;
   CPyLossParameters m_LossParameters;
   CPyMomentCapacity m_MomentCapacity;

   CPyIntervals m_Intervals;
   CPyStrandGeometry m_StrandGeometry;
   CPySectionProperties m_SectionProperties;
   CPyTendonGeometry m_TendonGeometry;
   CPyProductForces m_ProductForces;
   CPyCombinedForces m_CombinedForces;
   CPyLimitStateForces m_LimitStateForces;
};
