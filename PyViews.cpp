#include "stdafx.h"
#include "PyViews.h"

#include "PyStabilityGraphViewController.h"
#include "PyEffectivePrestressGraphViewController.h"
#include "PyConcretePropertiesGraphViewController.h"
#include "PyDeflectionHistoryGraphViewController.h"
#include "PyStressHistoryGraphViewController.h"
#include "PyAnalysisResultsGraphViewController.h"
#include "PySegmentAnalysisResultsGraphViewController.h"
#include "PyGirderPropertiesGraphViewController.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////

void CPyViews::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   m_pBroker = pBroker;
   m_pViews = Lock(m_pBroker)->FindInterface<IViews>(IID_IViews); // can't use GET_IFACE because it will create a local variable that goes out of scope
}

void CPyViews::Reset()
{
   m_pBroker.reset();
   m_pViews.reset();
}

CPyBridgeModelView CPyViews::CreateBridgeModelView()
{
   auto controller = Lock(m_pViews)->CreateBridgeModelView();

   GET_IFACE2(GetBroker(),ISelection, pSelection);
   CPyBridgeModelView view;
   view.Init(controller, pSelection);
   return view;
}

CPyGirderModelView CPyViews::CreateGirderView()
{
   auto controller = Lock(m_pViews)->CreateGirderView(CGirderKey(ALL_GROUPS, 0));

   CPyGirderModelView view;
   view.Init(controller);
   return view;
}

CPyLoadsView CPyViews::CreateLoadsView()
{
   auto controller = Lock(m_pViews)->CreateLoadsView();

   CPyLoadsView view;
   view.Init(controller);
   return view;
}

void CPyViews::CreateLibraryEditorView()
{
   Lock(m_pViews)->CreateLibraryEditorView();
}

void CPyViews::CreateGraphView(IndexType idx)
{
   Lock(m_pViews)->CreateGraphView(idx);
}

std::unique_ptr<CPyViewControllerBase> CPyViews::CreateGraphViewByName(const std::_tstring& strName)
{
   // Check the name here. IViews::CreateGraphView asserts on an unknown name, which is right for its
   // C++ callers, but a script with a typo should get a Python error that says what the choices are.
   auto pGraphMgr = Lock(Lock(m_pBroker)->FindInterface<IEAFGraphManager>(IID_IEAFGraphManager));
   auto names = pGraphMgr->GetGraphNames();
   if (std::find(names.begin(), names.end(), strName) == names.end())
   {
      std::string msg = "There is no graph named \"" + py::cast(strName).cast<std::string>() + "\". The graphs are:";
      for (const auto& name : names)
      {
         msg += "\n   " + py::cast(name).cast<std::string>();
      }
      throw py::value_error(msg);
   }

   auto controller = Lock(m_pViews)->CreateGraphView(strName.c_str());
   if (!controller)
   {
      throw std::runtime_error("The graph view \"" + py::cast(strName).cast<std::string>() + "\" could not be created");
   }

   return CreateGraphContollerWrapper(controller);
}

void CPyViews::CreateReport(IndexType idx,bool bPrompt)
{
   Lock(m_pViews)->CreateReportView(idx, bPrompt);
}

std::unique_ptr<CPyViewControllerBase> CPyViews::CreateGraphContollerWrapper(const std::shared_ptr<IEAFViewController>& pController) const
{
   auto stabilityGraphController = std::dynamic_pointer_cast<IStabilityGraphViewController>(pController);
   auto effectivePrestressGraphController = std::dynamic_pointer_cast<IEffectivePrestressGraphViewController>(pController);
   auto concretePropertiesController = std::dynamic_pointer_cast<IConcretePropertiesGraphViewController>(pController);
   auto deflectionHistoryController = std::dynamic_pointer_cast<IDeflectionHistoryGraphViewController>(pController);
   auto stressHistoryController = std::dynamic_pointer_cast<IStressHistoryGraphViewController>(pController);
   auto analysisResultsController = std::dynamic_pointer_cast<IAnalysisResultsGraphViewController>(pController);
   auto segmentAnalysisResultsController = std::dynamic_pointer_cast<ISegmentAnalysisResultsGraphViewController>(pController);
   auto girderPropertiesController = std::dynamic_pointer_cast<IGirderPropertiesGraphViewController>(pController);

   if (stabilityGraphController)
   {
      auto controller = std::make_unique<CPyStabilityGraphViewController>();
      controller->Init(stabilityGraphController);
      return controller;
   }
   else if (effectivePrestressGraphController)
   {
      auto controller = std::make_unique<CPyEffectivePrestressGraphViewController>();
      controller->Init(effectivePrestressGraphController);
      return controller;
   }
   else if (concretePropertiesController)
   {
      auto controller = std::make_unique<CPyConcretePropertiesGraphViewController>();
      controller->Init(concretePropertiesController);
      return controller;
   }
   else if (deflectionHistoryController)
   {
      auto controller = std::make_unique<CPyDeflectionHistoryGraphViewController>();
      controller->Init(deflectionHistoryController);
      return controller;
   }
   else if (stressHistoryController)
   {
      auto controller = std::make_unique<CPyStressHistoryGraphViewController>();
      controller->Init(stressHistoryController);
      return controller;
   }
   else if (analysisResultsController)
   {
      auto controller = std::make_unique<CPyAnalysisResultsGraphViewController>();
      controller->Init(analysisResultsController);
      return controller;
   }
   else if (segmentAnalysisResultsController)
   {
      auto controller = std::make_unique<CPySegmentAnalysisResultsGraphViewController>();
      controller->Init(segmentAnalysisResultsController);
      return controller;
   }
   else if (girderPropertiesController)
   {
      auto controller = std::make_unique<CPyGirderPropertiesGraphViewController>();
      controller->Init(girderPropertiesController);
      return controller;
   }
   else
   {
      ATLASSERT(false); // should never get here... is there a new type of graph controller?
      throw std::logic_error("This type of graph view is not available to Python scripts");
   }
}