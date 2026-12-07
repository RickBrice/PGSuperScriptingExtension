#pragma once

#include "PyViewControllerBase.h"
#include <EAF\EAFViewController.h>
#include <Graphs\StabilityGraphViewController.h>

class CPyStabilityGraphViewController : public CPyViewControllerBase
{
public:
   void Init(const std::shared_ptr<IStabilityGraphViewController>& pViewController);

   const CSegmentKey& GetSegment() const;
   void SelectSegment(const CSegmentKey& segmentKey);

   void SetViewMode(IStabilityGraphViewController::ViewMode mode);
   IStabilityGraphViewController::ViewMode GetViewMode() const;

   void SetShowGrid(bool bShow);
   bool GetShowGrid() const;

   static CPyStabilityGraphViewController* GetGraphController(CPyViewControllerBase* pController);

private:
   std::shared_ptr<IStabilityGraphViewController> m_pMyViewController;
};

