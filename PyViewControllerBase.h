#pragma once

#include <EAF\EAFViewController.h>

class CPyViewControllerBase
{
public:
   void Init(const std::shared_ptr<IEAFViewController>& pViewController);

   void Close();
   bool IsOpen() const;

   void Minimize();
   void Maximize();
   void Restore();

private:
   std::shared_ptr<IEAFViewController> m_pViewController;
};

