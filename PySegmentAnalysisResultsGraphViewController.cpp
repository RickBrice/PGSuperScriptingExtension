#include "stdafx.h"
#include "PySegmentAnalysisResultsGraphViewController.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void CPySegmentAnalysisResultsGraphViewController::Init(const std::shared_ptr<ISegmentAnalysisResultsGraphViewController>& pViewController)
{
   m_pMyViewController = pViewController;
   CPyViewControllerBase::Init(pViewController);
}

void CPySegmentAnalysisResultsGraphViewController::SetGraphMode(ISegmentAnalysisResultsGraphViewController::GraphMode mode)
{
   Open(m_pMyViewController)->SetGraphMode(mode);
}

ISegmentAnalysisResultsGraphViewController::GraphMode CPySegmentAnalysisResultsGraphViewController::GetGraphMode() const
{
   return Open(m_pMyViewController)->GetGraphMode();
}

CSegmentKey CPySegmentAnalysisResultsGraphViewController::GetSegment() const
{
   return Open(m_pMyViewController)->GetSegment();
}

void CPySegmentAnalysisResultsGraphViewController::SelectSegment(const CSegmentKey& segmentKey)
{
   Open(m_pMyViewController)->SelectSegment(segmentKey);
}

void CPySegmentAnalysisResultsGraphViewController::SetResultsType(ResultsType resultsType)
{
   Open(m_pMyViewController)->SetResultsType(resultsType);
}

ResultsType CPySegmentAnalysisResultsGraphViewController::GetResultsType() const
{
   return Open(m_pMyViewController)->GetResultsType();
}

std::vector<ActionType> CPySegmentAnalysisResultsGraphViewController::GetActionTypes() const
{
   return Open(m_pMyViewController)->GetActionTypes();
}

std::_tstring CPySegmentAnalysisResultsGraphViewController::GetActionName(ActionType action) const
{
   return Open(m_pMyViewController)->GetActionName(action);
}

void CPySegmentAnalysisResultsGraphViewController::SetActionType(ActionType actionType)
{
   Open(m_pMyViewController)->SetActionType(actionType);
}

ActionType CPySegmentAnalysisResultsGraphViewController::GetActionType() const
{
   return Open(m_pMyViewController)->GetActionType();
}

void CPySegmentAnalysisResultsGraphViewController::SetAnalysisType(pgsTypes::AnalysisType analysisType)
{
   Open(m_pMyViewController)->SetAnalysisType(analysisType);
}

pgsTypes::AnalysisType CPySegmentAnalysisResultsGraphViewController::GetAnalysisType() const
{
   return Open(m_pMyViewController)->GetAnalysisType();
}

void CPySegmentAnalysisResultsGraphViewController::SelectStressLocation(pgsTypes::StressLocation location, bool bSelect)
{
   Open(m_pMyViewController)->SelectStressLocation(location, bSelect);
}

bool CPySegmentAnalysisResultsGraphViewController::IsStressLocationSelected(pgsTypes::StressLocation location) const
{
   return Open(m_pMyViewController)->IsStressLocationSelected(location);
}

IndexType CPySegmentAnalysisResultsGraphViewController::GetGraphTypeCount() const
{
   return Open(m_pMyViewController)->GetGraphTypeCount();
}

std::_tstring CPySegmentAnalysisResultsGraphViewController::GetGraphType(IndexType idx) const
{
   return std::_tstring(Open(m_pMyViewController)->GetGraphType(idx).GetString());
}

void CPySegmentAnalysisResultsGraphViewController::SelectGraphTypeByIndex(IndexType idx)
{
   Open(m_pMyViewController)->SelectGraphType(idx);
}

void CPySegmentAnalysisResultsGraphViewController::SelectGraphTypeByName(const std::_tstring& strType)
{
   Open(m_pMyViewController)->SelectGraphType(strType.c_str());
}

IndexType CPySegmentAnalysisResultsGraphViewController::GetGraphCount() const
{
   return Open(m_pMyViewController)->GetGraphCount();
}

IndexType CPySegmentAnalysisResultsGraphViewController::GetSelectedGraphCount() const
{
   return Open(m_pMyViewController)->GetSelectedGraphCount();
}

std::vector<IndexType> CPySegmentAnalysisResultsGraphViewController::GetSelectedGraphs() const
{
   return Open(m_pMyViewController)->GetSelectedGraphs();
}

std::_tstring CPySegmentAnalysisResultsGraphViewController::GetGraphName(IndexType graphIdx) const
{
   return std::_tstring(Open(m_pMyViewController)->GetGraphName(graphIdx).GetString());
}

void CPySegmentAnalysisResultsGraphViewController::SelectGraphByIndex(IndexType graphIdx)
{
   Open(m_pMyViewController)->SelectGraph(graphIdx);
}

void CPySegmentAnalysisResultsGraphViewController::SelectGraphByName(const std::_tstring& strGraphName)
{
   Open(m_pMyViewController)->SelectGraph(strGraphName.c_str());
}

void CPySegmentAnalysisResultsGraphViewController::SelectGraphsByIndex(const std::vector<IndexType>& vGraphs)
{
   Open(m_pMyViewController)->SelectGraphs(vGraphs);
}

void CPySegmentAnalysisResultsGraphViewController::SelectGraphsByName(const std::vector<std::_tstring>& vGraphNames)
{
   std::vector<CString> vGraphs;
   for (const auto& name : vGraphNames) vGraphs.emplace_back(name.c_str());
   Open(m_pMyViewController)->SelectGraphs(vGraphs);
}

void CPySegmentAnalysisResultsGraphViewController::SetShowGrid(bool bShow)
{
   Open(m_pMyViewController)->ShowGrid(bShow);
}

bool CPySegmentAnalysisResultsGraphViewController::GetShowGrid() const
{
   return Open(m_pMyViewController)->ShowGrid();
}

void CPySegmentAnalysisResultsGraphViewController::SetShowGirder(bool bShow)
{
   Open(m_pMyViewController)->ShowGirder(bShow);
}

bool CPySegmentAnalysisResultsGraphViewController::GetShowGirder() const
{
   return Open(m_pMyViewController)->ShowGirder();
}

