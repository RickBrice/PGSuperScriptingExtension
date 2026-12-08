#include "stdafx.h"
#include "PyConcretePropertiesGraphViewController.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void CPyConcretePropertiesGraphViewController::Init(const std::shared_ptr<IConcretePropertiesGraphViewController>& pViewController)
{
   m_pMyViewController = pViewController;
   CPyViewControllerBase::Init(pViewController);
}

void CPyConcretePropertiesGraphViewController::SetGraphType(IConcretePropertiesGraphViewController::GraphType type)
{
   Open(m_pMyViewController)->SetGraphType(type);
}

IConcretePropertiesGraphViewController::GraphType CPyConcretePropertiesGraphViewController::GetGraphType() const
{
   return Open(m_pMyViewController)->GetGraphType();
}

void CPyConcretePropertiesGraphViewController::SetElementType(IConcretePropertiesGraphViewController::ElementType type)
{
   Open(m_pMyViewController)->SetElementType(type);
}

IConcretePropertiesGraphViewController::ElementType CPyConcretePropertiesGraphViewController::GetElementType() const
{
   return Open(m_pMyViewController)->GetElementType();
}

void CPyConcretePropertiesGraphViewController::SetXAxisType(IConcretePropertiesGraphViewController::XAxisType type)
{
   Open(m_pMyViewController)->SetXAxisType(type);
}

IConcretePropertiesGraphViewController::XAxisType CPyConcretePropertiesGraphViewController::GetXAxisType() const
{
   return Open(m_pMyViewController)->GetXAxisType();
}

void CPyConcretePropertiesGraphViewController::SetSegment(const CSegmentKey& segmentKey)
{
   Open(m_pMyViewController)->SetSegment(segmentKey);
}

const CSegmentKey& CPyConcretePropertiesGraphViewController::GetSegment() const
{
   return Open(m_pMyViewController)->GetSegment();
}

void CPyConcretePropertiesGraphViewController::SetClosureJoint(const CClosureKey& closureKey)
{
   Open(m_pMyViewController)->SetClosureJoint(closureKey);
}

const CClosureKey& CPyConcretePropertiesGraphViewController::GetClosureJoint() const
{
   return Open(m_pMyViewController)->GetClosureJoint();
}

void CPyConcretePropertiesGraphViewController::SetShowGrid(bool bShow)
{
   Open(m_pMyViewController)->ShowGrid(bShow);
}

bool CPyConcretePropertiesGraphViewController::GetShowGrid() const
{
   return Open(m_pMyViewController)->ShowGrid();
}

