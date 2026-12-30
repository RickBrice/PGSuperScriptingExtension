#pragma once
#include <AgentTools.h>

#include <IFace\Intervals.h>
#include <IFace\Bridge.h>
#include <IFace\AnalysisResults.h>

// Wrappers for PGSuper's interval, girder geometry and analysis results interfaces. Each holds its
// interface weakly; Get() returns it, or raises a Python error if the project is closed.
//
// These return WBFL types from the wbfl package (pyWBFL): wbfl.geometry.Point2d for strand and tendon
// eccentricities and stress points, and wbfl.system.SectionValue for shears.

template <class Interface>
class CPyInterfaceWrapper
{
public:
   void Init(std::weak_ptr<WBFL::EAF::Broker> pBroker, const IID& iid)
   {
      m_pInterface = pBroker.lock()->FindInterface<Interface>(iid);
   }
   void Reset() { m_pInterface.reset(); }
   std::shared_ptr<Interface> Get() const { return Lock(m_pInterface); }

private:
   std::weak_ptr<Interface> m_pInterface;
};

class CPyIntervals : public CPyInterfaceWrapper<IIntervals>
{
public:
   void Init(std::weak_ptr<WBFL::EAF::Broker> pBroker) { CPyInterfaceWrapper::Init(pBroker, IID_IIntervals); }
};

class CPyStrandGeometry : public CPyInterfaceWrapper<IStrandGeometry>
{
public:
   void Init(std::weak_ptr<WBFL::EAF::Broker> pBroker) { CPyInterfaceWrapper::Init(pBroker, IID_IStrandGeometry); }
};

class CPySectionProperties : public CPyInterfaceWrapper<ISectionProperties>
{
public:
   void Init(std::weak_ptr<WBFL::EAF::Broker> pBroker) { CPyInterfaceWrapper::Init(pBroker, IID_ISectionProperties); }
};

// Girder (PGSplice) and segment tendons together
class CPyTendonGeometry
{
public:
   void Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
   {
      m_GirderTendons.Init(pBroker, IID_IGirderTendonGeometry);
      m_SegmentTendons.Init(pBroker, IID_ISegmentTendonGeometry);
   }
   void Reset() { m_GirderTendons.Reset(); m_SegmentTendons.Reset(); }
   std::shared_ptr<IGirderTendonGeometry> GirderTendons() const { return m_GirderTendons.Get(); }
   std::shared_ptr<ISegmentTendonGeometry> SegmentTendons() const { return m_SegmentTendons.Get(); }

private:
   CPyInterfaceWrapper<IGirderTendonGeometry> m_GirderTendons;
   CPyInterfaceWrapper<ISegmentTendonGeometry> m_SegmentTendons;
};

class CPyProductForces : public CPyInterfaceWrapper<IProductForces>
{
public:
   void Init(std::weak_ptr<WBFL::EAF::Broker> pBroker) { CPyInterfaceWrapper::Init(pBroker, IID_IProductForces); }
};

class CPyCombinedForces : public CPyInterfaceWrapper<ICombinedForces>
{
public:
   void Init(std::weak_ptr<WBFL::EAF::Broker> pBroker) { CPyInterfaceWrapper::Init(pBroker, IID_ICombinedForces); }
};

class CPyLimitStateForces : public CPyInterfaceWrapper<ILimitStateForces>
{
public:
   void Init(std::weak_ptr<WBFL::EAF::Broker> pBroker) { CPyInterfaceWrapper::Init(pBroker, IID_ILimitStateForces); }
};

void export_analysis_types(py::module_& m);
