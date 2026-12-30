#include "stdafx.h"
#include "PyViewControllerBase.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

void CPyViewControllerBase::Init(const std::shared_ptr<IEAFViewController>& pViewController)
{
   m_pViewController = pViewController;
}

void CPyViewControllerBase::Close()
{
   if (IsOpen()) // closing a closed view does nothing
   {
      m_pViewController->Close();
   }
}

bool CPyViewControllerBase::IsOpen() const
{
   return m_pViewController && m_pViewController->IsOpen();
}

void CPyViewControllerBase::Minimize()
{
   Open(m_pViewController)->Minimize();
}

void CPyViewControllerBase::Maximize()
{
   Open(m_pViewController)->Maximize();
}

void CPyViewControllerBase::Restore()
{
   Open(m_pViewController)->Restore();
}

