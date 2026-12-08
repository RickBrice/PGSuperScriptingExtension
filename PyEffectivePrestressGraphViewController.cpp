#include "stdafx.h"
#include "PyEffectivePrestressGraphViewController.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void CPyEffectivePrestressGraphViewController::Init(const std::shared_ptr<IEffectivePrestressGraphViewController>& pViewController)
{
   m_pMyViewController = pViewController;
   CPyViewControllerBase::Init(pViewController);
}

IntervalIndexType CPyEffectivePrestressGraphViewController::GetMinimumInterval() const
{
   IntervalIndexType minIntervalIdx, maxIntervalIdx;
   Open(m_pMyViewController)->GetIntervalRange(&minIntervalIdx, &maxIntervalIdx);
   return minIntervalIdx;
}

IntervalIndexType CPyEffectivePrestressGraphViewController::GetMaximumInterval() const
{
   IntervalIndexType minIntervalIdx, maxIntervalIdx;
   Open(m_pMyViewController)->GetIntervalRange(&minIntervalIdx, &maxIntervalIdx);
   return maxIntervalIdx;
}

void CPyEffectivePrestressGraphViewController::SelectInterval(IntervalIndexType intervalIdx)
{
   Open(m_pMyViewController)->SelectInterval(intervalIdx);
}

void CPyEffectivePrestressGraphViewController::SelectIntervals(const std::vector<IntervalIndexType>& vIntervals)
{
   Open(m_pMyViewController)->SelectIntervals(vIntervals);
}

std::vector<IntervalIndexType> CPyEffectivePrestressGraphViewController::GetSelectedIntervals() const
{
   return Open(m_pMyViewController)->GetSelectedIntervals();
}

const CGirderKey& CPyEffectivePrestressGraphViewController::GetGirder() const
{
   return Open(m_pMyViewController)->GetGirder();
}

void CPyEffectivePrestressGraphViewController::SelectGirder(const CGirderKey& girderKey)
{
   Open(m_pMyViewController)->SelectGirder(girderKey);
}

void CPyEffectivePrestressGraphViewController::SetViewMode(IEffectivePrestressGraphViewController::ViewMode mode)
{
   Open(m_pMyViewController)->SetViewMode(mode);
}

IEffectivePrestressGraphViewController::ViewMode CPyEffectivePrestressGraphViewController::GetViewMode() const
{
   return Open(m_pMyViewController)->GetViewMode();
}

void CPyEffectivePrestressGraphViewController::SetStrandType(IEffectivePrestressGraphViewController::StrandType strandType)
{
   Open(m_pMyViewController)->SetStrandType(strandType);
}

IEffectivePrestressGraphViewController::StrandType CPyEffectivePrestressGraphViewController::GetStrandType() const
{
   return Open(m_pMyViewController)->GetStrandType();
}

void CPyEffectivePrestressGraphViewController::SetDuct(IEffectivePrestressGraphViewController::DuctType ductType, DuctIndexType ductIdx)
{
   Open(m_pMyViewController)->SetDuct(ductType,ductIdx);
}

DuctIndexType CPyEffectivePrestressGraphViewController::GetDuct() const
{
   return Open(m_pMyViewController)->GetDuct();
}

IEffectivePrestressGraphViewController::DuctType CPyEffectivePrestressGraphViewController::GetDuctType() const
{
   return Open(m_pMyViewController)->GetDuctType();
}

void CPyEffectivePrestressGraphViewController::SetShowGrid(bool bShow)
{
   Open(m_pMyViewController)->ShowGrid(bShow);
}

bool CPyEffectivePrestressGraphViewController::GetShowGrid() const
{
   return Open(m_pMyViewController)->ShowGrid();
}

void CPyEffectivePrestressGraphViewController::SetShowGirder(bool bShow)
{
   Open(m_pMyViewController)->ShowGirder(bShow);
}

bool CPyEffectivePrestressGraphViewController::GetShowGirder() const
{
   return Open(m_pMyViewController)->ShowGirder();
}

