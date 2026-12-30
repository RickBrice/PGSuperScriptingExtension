#pragma once

#include "PyViewControllerBase.h"
#include <EAF\EAFViewController.h>
#include <Graphs\EffectivePrestressGraphViewController.h>


class CPyEffectivePrestressGraphViewController : public CPyViewControllerBase
{
public:
   void Init(const std::shared_ptr<IEffectivePrestressGraphViewController>& pViewController);

   IntervalIndexType GetMinimumInterval() const;
   IntervalIndexType GetMaximumInterval() const;

   void SelectInterval(IntervalIndexType intervalIdx);

   void SelectIntervals(const std::vector<IntervalIndexType>& vIntervals);
   std::vector<IntervalIndexType> GetSelectedIntervals() const;

   const CGirderKey& GetGirder() const;
   void SelectGirder(const CGirderKey& girderKey);

   void SetViewMode(IEffectivePrestressGraphViewController::ViewMode mode);
   IEffectivePrestressGraphViewController::ViewMode GetViewMode() const;

   void SetStrandType(IEffectivePrestressGraphViewController::StrandType strandType);
   IEffectivePrestressGraphViewController::StrandType GetStrandType() const;

   // set the duct index to -1 to show effective prestress of pretensioned strands
   void SetDuct(IEffectivePrestressGraphViewController::DuctType ductType, DuctIndexType ductIdx);
   DuctIndexType GetDuct() const;
   IEffectivePrestressGraphViewController::DuctType GetDuctType() const;

   void SetShowGrid(bool bShow);
   bool GetShowGrid() const;

   void SetShowGirder(bool bShow);
   bool GetShowGirder() const;


private:
   std::shared_ptr<IEffectivePrestressGraphViewController> m_pMyViewController;
};

