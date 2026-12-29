#include "stdafx.h"
#include "ExceptionHandlers.h"
#include <EAF\EAFUIBoundary.h>

void handle_unwind_exception(CXUnwind* pException)
{
   USES_CONVERSION;
   std::_tstring strMsg;
   pException->GetErrorMessage(&strMsg);
   PyErr_SetString(PyExc_RuntimeError, T2A(strMsg.c_str()));
   //PyErr_Print();
   //throw pException;
}

void handle_unwind_exception(const WBFL::EAF::XUnwind& e)
{
   USES_CONVERSION;
   // The message is for the user. Without this, Python would get the text of std::exception, which is for the log.
   PyErr_SetString(PyExc_RuntimeError, T2A(e.GetUserMessage().c_str()));
}

void handle_shutdown_exception(const WBFL::EAF::XShutDown& e)
{
   USES_CONVERSION;
   WBFL::EAF::UI::ReportException(std::current_exception(), _T("Python script"));
   PyErr_SetString(PyExc_RuntimeError, T2A(e.GetUserMessage().c_str()));
}
