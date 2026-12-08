#include "stdafx.h"
#include "PyDeflectionHistoryGraphViewController.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void CPyDeflectionHistoryGraphViewController::Init(const std::shared_ptr<IDeflectionHistoryGraphViewController>& pViewController)
{
   m_pMyViewController = pViewController;
   CPyViewControllerBase::Init(pViewController);
}

void CPyDeflectionHistoryGraphViewController::SelectLocation(const pgsPointOfInterest& poi)
{
   Open(m_pMyViewController)->SelectLocation(poi);
}

const pgsPointOfInterest& CPyDeflectionHistoryGraphViewController::GetLocation() const
{
   return Open(m_pMyViewController)->GetLocation();
}

void CPyDeflectionHistoryGraphViewController::SetXAxisType(IDeflectionHistoryGraphViewController::XAxisType type)
{
   Open(m_pMyViewController)->SetXAxisType(type);
}

IDeflectionHistoryGraphViewController::XAxisType CPyDeflectionHistoryGraphViewController::GetXAxisType() const
{
   return Open(m_pMyViewController)->GetXAxisType();
}

void CPyDeflectionHistoryGraphViewController::SetIncludeElevationAdjustment(bool bAdjust)
{
   Open(m_pMyViewController)->IncludeElevationAdjustment(bAdjust);
}

bool CPyDeflectionHistoryGraphViewController::GetIncludeElevationAdjustment() const
{
   return Open(m_pMyViewController)->IncludeElevationAdjustment();
}

void CPyDeflectionHistoryGraphViewController::SetIncludeUnrecoverableDefl(bool bInclude)
{
   Open(m_pMyViewController)->IncludeUnrecoverableDefl(bInclude);
}

bool CPyDeflectionHistoryGraphViewController::GetIncludeUnrecoverableDefl() const
{
   return Open(m_pMyViewController)->IncludeUnrecoverableDefl();
}

void CPyDeflectionHistoryGraphViewController::SetShowGrid(bool bShow)
{
   Open(m_pMyViewController)->ShowGrid(bShow);
}

bool CPyDeflectionHistoryGraphViewController::GetShowGrid() const
{
   return Open(m_pMyViewController)->ShowGrid();
}

