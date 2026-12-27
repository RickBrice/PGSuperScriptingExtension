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
   m_pViews = GetBroker()->FindInterface<IViews>(IID_IViews); // can't use GET_IFACE because it will create a local variable that goes out of scope
}

void CPyViews::Reset()
{
}

CPyBridgeModelView CPyViews::CreateBridgeModelView()
{
   auto controller = m_pViews.lock()->CreateBridgeModelView();

   GET_IFACE2(GetBroker(),ISelection, pSelection);
   CPyBridgeModelView view;
   view.Init(controller, pSelection);
   return view;
}

CPyGirderModelView CPyViews::CreateGirderView()
{
   auto controller = m_pViews.lock()->CreateGirderView(CGirderKey(ALL_GROUPS, 0));

   CPyGirderModelView view;
   view.Init(controller);
   return view;
}

CPyLoadsView CPyViews::CreateLoadsView()
{
   auto controller = m_pViews.lock()->CreateLoadsView();

   CPyLoadsView view;
   view.Init(controller);
   return view;
}

void CPyViews::CreateLibraryEditorView()
{
   m_pViews.lock()->CreateLibraryEditorView();
}

void CPyViews::CreateGraphView(IndexType idx)
{
   m_pViews.lock()->CreateGraphView(idx);
}

CPyViewControllerBase* CPyViews::CreateGraphViewByName(LPCSTR strName)
{
   USES_CONVERSION;
   auto controller = m_pViews.lock()->CreateGraphView(A2T(strName));

   return CreateGraphContollerWrapper(controller);
}

void CPyViews::CreateReport(IndexType idx,bool bPrompt)
{
   m_pViews.lock()->CreateReportView(idx, bPrompt);
}

CPyViewControllerBase* CPyViews::CreateGraphContollerWrapper(const std::shared_ptr<IEAFViewController>& pController) const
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
      return controller.release();
   }
   else if (effectivePrestressGraphController)
   {
      auto controller = std::make_unique<CPyEffectivePrestressGraphViewController>();
      controller->Init(effectivePrestressGraphController);
      return controller.release();
   }
   else if (concretePropertiesController)
   {
      auto controller = std::make_unique<CPyConcretePropertiesGraphViewController>();
      controller->Init(concretePropertiesController);
      return controller.release();
   }
   else if (deflectionHistoryController)
   {
      auto controller = std::make_unique<CPyDeflectionHistoryGraphViewController>();
      controller->Init(deflectionHistoryController);
      return controller.release();
   }
   else if (stressHistoryController)
   {
      auto controller = std::make_unique<CPyStressHistoryGraphViewController>();
      controller->Init(stressHistoryController);
      return controller.release();
   }
   else if (analysisResultsController)
   {
      auto controller = std::make_unique<CPyAnalysisResultsGraphViewController>();
      controller->Init(analysisResultsController);
      return controller.release();
   }
   else if (segmentAnalysisResultsController)
   {
      auto controller = std::make_unique<CPySegmentAnalysisResultsGraphViewController>();
      controller->Init(segmentAnalysisResultsController);
      return controller.release();
   }
   else if (girderPropertiesController)
   {
      auto controller = std::make_unique<CPyGirderPropertiesGraphViewController>();
      controller->Init(girderPropertiesController);
      return controller.release();
   }
   else
   {
      ATLASSERT(false); // should never get here... is there a new type of graph controller?
      PyErr_SetString(PyExc_NameError, "Graph controller not available");
      PyErr_Print();
      return nullptr;
   }
}