#pragma once

#include <EAF\EAFViewController.h>

class CPyViewControllerBase
{
public:
   // virtual so Python sees the most-derived controller type
   virtual ~CPyViewControllerBase() = default;

   void Init(const std::shared_ptr<IEAFViewController>& pViewController);

   void Close();
   bool IsOpen() const;

   void Minimize();
   void Maximize();
   void Restore();

protected:
   // Use for every call to the view. If the user has closed the view, this raises a Python RuntimeError
   // instead of letting the call reach a destroyed window.
   template <class T>
   const std::shared_ptr<T>& Open(const std::shared_ptr<T>& p) const
   {
      if (!IsOpen())
      {
         throw std::runtime_error("This view has been closed");
      }
      return p;
   }

private:
   std::shared_ptr<IEAFViewController> m_pViewController;
};

