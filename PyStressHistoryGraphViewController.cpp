#include "stdafx.h"
#include "PyStressHistoryGraphViewController.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void CPyStressHistoryGraphViewController::Init(const std::shared_ptr<IStressHistoryGraphViewController>& pViewController)
{
   m_pMyViewController = pViewController;
   CPyViewControllerBase::Init(pViewController);
}

void CPyStressHistoryGraphViewController::SelectLocation(const pgsPointOfInterest& poi)
{
   Open(m_pMyViewController)->SelectLocation(poi);
}

const pgsPointOfInterest& CPyStressHistoryGraphViewController::GetLocation() const
{
   return Open(m_pMyViewController)->GetLocation();
}

void CPyStressHistoryGraphViewController::SetXAxisType(IStressHistoryGraphViewController::XAxisType type)
{
   Open(m_pMyViewController)->SetXAxisType(type);
}

IStressHistoryGraphViewController::XAxisType CPyStressHistoryGraphViewController::GetXAxisType() const
{
   return Open(m_pMyViewController)->GetXAxisType();
}

void CPyStressHistoryGraphViewController::SelectStressLocation(pgsTypes::StressLocation stressLocation, bool bEnable)
{
   Open(m_pMyViewController)->Stresses(stressLocation, bEnable);
}

bool CPyStressHistoryGraphViewController::IsStressLocationSelected(pgsTypes::StressLocation stressLocation) const
{
   return Open(m_pMyViewController)->Stresses(stressLocation);
}

void CPyStressHistoryGraphViewController::SetShowGrid(bool bShow)
{
   Open(m_pMyViewController)->ShowGrid(bShow);
}

bool CPyStressHistoryGraphViewController::GetShowGrid() const
{
   return Open(m_pMyViewController)->ShowGrid();
}

