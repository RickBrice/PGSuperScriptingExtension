#include "stdafx.h"
#include "PyAnalysisResultsGraphViewController.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void CPyAnalysisResultsGraphViewController::Init(const std::shared_ptr<IAnalysisResultsGraphViewController>& pViewController)
{
   m_pMyViewController = pViewController;
   CPyViewControllerBase::Init(pViewController);
}

void CPyAnalysisResultsGraphViewController::SetGraphMode(IAnalysisResultsGraphViewController::GraphMode mode)
{
   Open(m_pMyViewController)->SetGraphMode(mode);
}

IAnalysisResultsGraphViewController::GraphMode CPyAnalysisResultsGraphViewController::GetGraphMode() const
{
   return Open(m_pMyViewController)->GetGraphMode();
}

const CGirderKey& CPyAnalysisResultsGraphViewController::GetGirder() const
{
   return Open(m_pMyViewController)->GetGirder();
}

void CPyAnalysisResultsGraphViewController::SelectGirder(const CGirderKey& girderKey)
{
   Open(m_pMyViewController)->SelectGirder(girderKey);
}

void CPyAnalysisResultsGraphViewController::SetResultsType(ResultsType resultsType)
{
   Open(m_pMyViewController)->SetResultsType(resultsType);
}

ResultsType CPyAnalysisResultsGraphViewController::GetResultsType() const
{
   return Open(m_pMyViewController)->GetResultsType();
}

std::vector<ActionType> CPyAnalysisResultsGraphViewController::GetActionTypes() const
{
   return Open(m_pMyViewController)->GetActionTypes();
}

std::_tstring CPyAnalysisResultsGraphViewController::GetActionName(ActionType action) const
{
   return Open(m_pMyViewController)->GetActionName(action);
}

void CPyAnalysisResultsGraphViewController::SetActionType(ActionType actionType)
{
   Open(m_pMyViewController)->SetActionType(actionType);
}

ActionType CPyAnalysisResultsGraphViewController::GetActionType() const
{
   return Open(m_pMyViewController)->GetActionType();
}

void CPyAnalysisResultsGraphViewController::SetAnalysisType(pgsTypes::AnalysisType analysisType)
{
   Open(m_pMyViewController)->SetAnalysisType(analysisType);
}

pgsTypes::AnalysisType CPyAnalysisResultsGraphViewController::GetAnalysisType() const
{
   return Open(m_pMyViewController)->GetAnalysisType();
}

void CPyAnalysisResultsGraphViewController::SelectStressLocation(pgsTypes::StressLocation location, bool bSelect)
{
   Open(m_pMyViewController)->SelectStressLocation(location, bSelect);
}

bool CPyAnalysisResultsGraphViewController::IsStressLocationSelected(pgsTypes::StressLocation location) const
{
   return Open(m_pMyViewController)->IsStressLocationSelected(location);
}

IndexType CPyAnalysisResultsGraphViewController::GetGraphTypeCount() const
{
   return Open(m_pMyViewController)->GetGraphTypeCount();
}

std::_tstring CPyAnalysisResultsGraphViewController::GetGraphType(IndexType idx) const
{
   return std::_tstring(Open(m_pMyViewController)->GetGraphType(idx).GetString());
}

void CPyAnalysisResultsGraphViewController::SelectGraphTypeByIndex(IndexType idx)
{
   Open(m_pMyViewController)->SelectGraphType(idx);
}

void CPyAnalysisResultsGraphViewController::SelectGraphTypeByName(const std::_tstring& strType)
{
   Open(m_pMyViewController)->SelectGraphType(strType.c_str());
}

IndexType CPyAnalysisResultsGraphViewController::GetGraphCount() const
{
   return Open(m_pMyViewController)->GetGraphCount();
}

IndexType CPyAnalysisResultsGraphViewController::GetSelectedGraphCount() const
{
   return Open(m_pMyViewController)->GetSelectedGraphCount();
}

std::vector<IndexType> CPyAnalysisResultsGraphViewController::GetSelectedGraphs() const
{
   return Open(m_pMyViewController)->GetSelectedGraphs();
}

std::_tstring CPyAnalysisResultsGraphViewController::GetGraphName(IndexType graphIdx) const
{
   return std::_tstring(Open(m_pMyViewController)->GetGraphName(graphIdx).GetString());
}

void CPyAnalysisResultsGraphViewController::SelectGraphByIndex(IndexType graphIdx)
{
   Open(m_pMyViewController)->SelectGraph(graphIdx);
}

void CPyAnalysisResultsGraphViewController::SelectGraphByName(const std::_tstring& strGraphName)
{
   Open(m_pMyViewController)->SelectGraph(strGraphName.c_str());
}

void CPyAnalysisResultsGraphViewController::SelectGraphsByIndex(const std::vector<IndexType>& vGraphs)
{
   Open(m_pMyViewController)->SelectGraphs(vGraphs);
}

void CPyAnalysisResultsGraphViewController::SelectGraphsByName(const std::vector<std::_tstring>& vGraphNames)
{
   std::vector<CString> vGraphs;
   for (const auto& name : vGraphNames) vGraphs.emplace_back(name.c_str());
   Open(m_pMyViewController)->SelectGraphs(vGraphs);
}

void CPyAnalysisResultsGraphViewController::SetIncludeElevationAdjustment(bool bInclude)
{
   Open(m_pMyViewController)->IncludeElevationAdjustment(bInclude);
}

bool CPyAnalysisResultsGraphViewController::GetIncludeElevationAdjustment() const
{
   return Open(m_pMyViewController)->IncludeElevationAdjustment();
}

void CPyAnalysisResultsGraphViewController::SetIncludeUnrecoverableDefl(bool bInclude)
{
   Open(m_pMyViewController)->IncludeUnrecoverableDefl(bInclude);
}

bool CPyAnalysisResultsGraphViewController::GetIncludeUnrecoverableDefl() const
{
   return Open(m_pMyViewController)->IncludeUnrecoverableDefl();
}

void CPyAnalysisResultsGraphViewController::SetShowGrid(bool bShow)
{
   Open(m_pMyViewController)->ShowGrid(bShow);
}

bool CPyAnalysisResultsGraphViewController::GetShowGrid() const
{
   return Open(m_pMyViewController)->ShowGrid();
}

void CPyAnalysisResultsGraphViewController::SetShowGirder(bool bShow)
{
   Open(m_pMyViewController)->ShowGirder(bShow);
}

bool CPyAnalysisResultsGraphViewController::GetShowGirder() const
{
   return Open(m_pMyViewController)->ShowGirder();
}

