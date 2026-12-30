#include "stdafx.h"
#include "ExceptionHandlers.h"
#include <EAF\EAFUIBoundary.h>

namespace
{
   void RaiseRuntimeError(const std::_tstring& userMessage)
   {
      // The application didn't write a message for every error. The program's own windows use a general one then, too
      py::set_error(PyExc_RuntimeError, py::cast(userMessage.empty() ? std::_tstring(_T("The program can't do this. The log has the details.")) : userMessage));
   }
}

void register_exception_translators()
{
   // The translator is local to this module, because pybind11 tries local translators before the shared ones. The wbfl package
   // (pyWBFL) shares a translator for WBFL::System::XBase, the base class of XUnwind and XShutDown. If that one came first, the
   // user's message would be lost, and the program would go on after an XShutDown.
   py::register_local_exception_translator([](std::exception_ptr p)
      {
         try
         {
            if (p) std::rethrow_exception(p);
         }
         catch (CXUnwind* pException)
         {
            std::_tstring strMsg;
            pException->GetErrorMessage(&strMsg);
            pException->Delete();
            RaiseRuntimeError(strMsg);
         }
         catch (const WBFL::EAF::XShutDown& e)
         {
            WBFL::EAF::UI::ReportException(p, _T("Python script"));
            RaiseRuntimeError(e.GetUserMessage());
         }
         catch (const WBFL::EAF::XUnwind& e)
         {
            RaiseRuntimeError(e.GetUserMessage());
         }
      });
}
