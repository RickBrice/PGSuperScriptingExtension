#include "stdafx.h"
#include "PyStabilityGraphViewController.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void CPyStabilityGraphViewController::Init(const std::shared_ptr<IStabilityGraphViewController>& pViewController)
{
   m_pMyViewController = pViewController;
   CPyViewControllerBase::Init(pViewController);
}

const CSegmentKey& CPyStabilityGraphViewController::GetSegment() const
{
   return Open(m_pMyViewController)->GetSegment();
}

void CPyStabilityGraphViewController::SelectSegment(const CSegmentKey& segmentKey)
{
   Open(m_pMyViewController)->SelectSegment(segmentKey);
}

void CPyStabilityGraphViewController::SetViewMode(IStabilityGraphViewController::ViewMode mode)
{
   Open(m_pMyViewController)->SetViewMode(mode);
}

IStabilityGraphViewController::ViewMode CPyStabilityGraphViewController::GetViewMode() const
{
   return Open(m_pMyViewController)->GetViewMode();
}

void CPyStabilityGraphViewController::SetShowGrid(bool bShow)
{
   Open(m_pMyViewController)->ShowGrid(bShow);
}

bool CPyStabilityGraphViewController::GetShowGrid() const
{
   return Open(m_pMyViewController)->ShowGrid();
}

