#include "stdafx.h"
#include "PyGirderModelView.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void CPyGirderModelView::Init(const std::shared_ptr<IGirderModelViewController>& pViewController)
{
   m_pMyViewController = pViewController;
   CPyViewControllerBase::Init(pViewController);
}

bool CPyGirderModelView::GetSyncWithBridgeModelView() const
{
   return Open(m_pMyViewController)->SyncWithBridgeModelView();
}

void CPyGirderModelView::SetSyncWithBridgeModelView(bool bSync)
{
   Open(m_pMyViewController)->SyncWithBridgeModelView();
}

const CGirderKey& CPyGirderModelView::GetGirder() const
{
   return Open(m_pMyViewController)->GetGirder();
}

void CPyGirderModelView::SelectGirder(const CGirderKey& girderKey)
{
   Open(m_pMyViewController)->SelectGirder(girderKey);
}

EventIndexType CPyGirderModelView::GetEvent() const
{
   return Open(m_pMyViewController)->GetEvent();
}

bool CPyGirderModelView::SetEvent(EventIndexType eventIdx)
{
   return Open(m_pMyViewController)->SetEvent(eventIdx);
}

Float64 CPyGirderModelView::GetCutLocation() const
{
   return Open(m_pMyViewController)->GetCutLocation();
}

void CPyGirderModelView::CutAt(Float64 Xg)
{
   Open(m_pMyViewController)->CutAt(Xg);
}

void CPyGirderModelView::CutAtNext()
{
   Open(m_pMyViewController)->CutAtNext();
}

void CPyGirderModelView::CutAtPrev()
{
   Open(m_pMyViewController)->CutAtPrev();
}

Float64 CPyGirderModelView::GetMinCutLocation() const
{
   Float64 min, max;
   Open(m_pMyViewController)->GetCutRange(&min, &max);
   return min;
}

Float64 CPyGirderModelView::GetMaxCutLocation() const
{
   Float64 min, max;
   Open(m_pMyViewController)->GetCutRange(&min, &max);
   return max;
}

void CPyGirderModelView::SetShowStrands(bool bShow)
{
   Open(m_pMyViewController)->ShowStrands(bShow);
}

bool CPyGirderModelView::GetShowStrands() const
{
   return Open(m_pMyViewController)->ShowStrands();
}

void CPyGirderModelView::SetShowStrandCG(bool bShow)
{
   Open(m_pMyViewController)->ShowStrandCG(bShow);
}

bool CPyGirderModelView::GetShowStrandCG() const
{
   return Open(m_pMyViewController)->ShowStrandCG();
}

void CPyGirderModelView::SetShowCG(bool bShow)
{
   Open(m_pMyViewController)->ShowCG(bShow);
}

bool CPyGirderModelView::GetShowCG() const
{
   return Open(m_pMyViewController)->ShowCG();
}

void CPyGirderModelView::SetShowSectionProperties(bool bShow)
{
   Open(m_pMyViewController)->ShowSectionProperties(bShow);
}

bool CPyGirderModelView::GetShowSectionProperties() const
{
   return Open(m_pMyViewController)->ShowSectionProperties();
}

void CPyGirderModelView::SetShowDimensions(bool bShow)
{
   Open(m_pMyViewController)->ShowDimensions(bShow);
}

bool CPyGirderModelView::GetShowDimensions() const
{
   return Open(m_pMyViewController)->ShowDimensions();
}

void CPyGirderModelView::SetShowLongitudinalReinforcement(bool bShow)
{
   Open(m_pMyViewController)->ShowLongitudinalReinforcement(bShow);
}

bool CPyGirderModelView::GetShowLongitudinalReinforcement() const
{
   return Open(m_pMyViewController)->ShowLongitudinalReinforcement();
}

void CPyGirderModelView::SetShowTransverseReinforcement(bool bShow)
{
   Open(m_pMyViewController)->ShowTransverseReinforcement(bShow);
}

bool CPyGirderModelView::GetShowTransverseReinforcement() const
{
   return Open(m_pMyViewController)->ShowTransverseReinforcement();
}

void CPyGirderModelView::SetShowLoads(bool bShow)
{
   Open(m_pMyViewController)->ShowLoads(bShow);
}

bool CPyGirderModelView::GetShowLoads() const
{
   return Open(m_pMyViewController)->ShowLoads();
}

void CPyGirderModelView::SetSchematic(bool bSchematic)
{
   Open(m_pMyViewController)->Schematic(bSchematic);
}

bool CPyGirderModelView::GetSchematic() const
{
   return Open(m_pMyViewController)->Schematic();
}
