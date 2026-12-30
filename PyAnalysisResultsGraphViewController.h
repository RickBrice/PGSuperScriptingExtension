#pragma once

#include "PyViewControllerBase.h"
#include <EAF\EAFViewController.h>
#include <Graphs\AnalysisResultsGraphViewController.h>

class CPyAnalysisResultsGraphViewController : public CPyViewControllerBase
{
public:
   void Init(const std::shared_ptr<IAnalysisResultsGraphViewController>& pViewController);

   void SetGraphMode(IAnalysisResultsGraphViewController::GraphMode mode);
   IAnalysisResultsGraphViewController::GraphMode GetGraphMode() const;

   const CGirderKey& GetGirder() const;
   void SelectGirder(const CGirderKey& girderKey);

   std::vector<ActionType> GetActionTypes() const;
   std::_tstring GetActionName(ActionType action) const;

   void SetResultsType(ResultsType resultsType);
   ResultsType GetResultsType() const;

   void SetActionType(ActionType actionType);
   ActionType GetActionType() const;

   void SetAnalysisType(pgsTypes::AnalysisType analysisType);
   pgsTypes::AnalysisType GetAnalysisType() const;

   IndexType GetGraphTypeCount() const;
   std::_tstring GetGraphType(IndexType idx) const;
   void SelectGraphTypeByIndex(IndexType idx);
   void SelectGraphTypeByName(const std::_tstring& strType);

   IndexType GetGraphCount() const;
   IndexType GetSelectedGraphCount() const;
   std::vector<IndexType> GetSelectedGraphs() const;
   std::_tstring GetGraphName(IndexType graphIdx) const;
   void SelectGraphByIndex(IndexType graphIdx);
   void SelectGraphByName(const std::_tstring& strGraphName);
   void SelectGraphsByIndex(const std::vector<IndexType>& vGraphs);
   void SelectGraphsByName(const std::vector<std::_tstring>& vGraphNames);

   void SetIncludeElevationAdjustment(bool bInclude);
   bool GetIncludeElevationAdjustment() const;

   void SetIncludeUnrecoverableDefl(bool bInclude);
   bool GetIncludeUnrecoverableDefl() const;


   void SetShowGrid(bool bShow);
   bool GetShowGrid() const;

   void SetShowGirder(bool bShow);
   bool GetShowGirder() const;

   void SelectStressLocation(pgsTypes::StressLocation location, bool bSelect);
   bool IsStressLocationSelected(pgsTypes::StressLocation location) const;


private:
   std::shared_ptr<IAnalysisResultsGraphViewController> m_pMyViewController;
};

