#include "stdafx.h"
#include "ExceptionHandlers.h"

void register_exception_translators()
{
   py::register_exception_translator([](std::exception_ptr p)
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
            py::set_error(PyExc_RuntimeError, py::str(py::cast(strMsg)));
         }
      });
}
