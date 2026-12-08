#include "stdafx.h"
#include "PyScriptEngine.h"
#include "PythonOutput.h"
#include "resource.h"
#include <EAF/EAFUtilities.h>
#include <EAF/EAFMainFrame.h>


#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



void CPyScriptEngine::Reset()
{
   // Start the next document clean: no output from this one, and no macro globals. Macros run in
   // __main__, so objects they leave in globals (view and graph wrappers, for example) would otherwise
   // outlive the document's agents they point into.
   py::gil_scoped_acquire gil;
   try
   {
      py::dict globals = py::module_::import("__main__").attr("__dict__");
      for (auto key : py::list(globals.attr("keys")()))
      {
         if (!key.cast<std::string>().starts_with("__"))
         {
            PyDict_DelItem(globals.ptr(), key.ptr());
         }
      }
   }
   catch (py::error_already_set& e)
   {
      e.discard_as_unraisable("clearing macro globals");
   }

   CPythonOutput::Instance().Clear();
}

void CPyScriptEngine::Run(LPCTSTR lpszScriptFile)
{
   // Run macros in BridgeLink's MFC module state, like BridgeLink's own commands. The Macro Manager is a
   // modeless dialog of this DLL, so its handlers run in this DLL's state. Macros run from there saw
   // BridgeLink's windows only as temporary CWnd objects: EAF's graph views couldn't find their frames
   // (crash in CreateGraphView), and UpdateAllViews asserted in CWnd::AssertValid on the console view.
   // Binding code that needs this DLL's resources must switch back with AFX_MANAGE_STATE itself.
   AFX_MANAGE_STATE(AfxGetAppModuleState());

   auto& output = CPythonOutput::Instance();
   output.Write(std::wstring(L"\nRunning ") + lpszScriptFile + L"\n");

   // Python opens the file itself. Passing it a FILE* from this DLL (PyRun_SimpleFile) crashes in
   // Debug builds: this DLL uses the debug C runtime and python3XX.dll the release one, and a FILE*
   // from one runtime is garbage to the other. runpy also gives each macro its own fresh globals.
   bool bFailed = false;
   {
      py::gil_scoped_acquire gil;
      try
      {
         py::module_::import("runpy").attr("run_path")(std::wstring(lpszScriptFile), py::arg("run_name") = "__main__");
      }
      catch (py::error_already_set& e)
      {
         bFailed = true;
         if (e.matches(PyExc_SystemExit))
         {
            // PyErr_Print would end the process for SystemExit, so don't hand it this one
            output.Write(L"The macro called exit(). That ends the macro, not BridgeLink.\n");
         }
         else
         {
            e.restore();
            PyErr_Print(); // the traceback goes to sys.stderr, which is the Python Console
         }
      }
      catch (std::exception& e)
      {
         bFailed = true;
         output.Write(std::wstring(CA2W(e.what())) + L"\n");
      }
   }

   if (bFailed)
   {
      // Show the error. The command is posted, not called, so the console view opens on BridgeLink's
      // normal command path, outside this DLL's MFC module state (EAF's CreateView requires that).
      EAFGetMainFrame()->PostMessage(WM_COMMAND, IDC_SHOWCONSOLE);
   }
}

void CPyScriptEngine::Edit(LPCTSTR lpszScriptFile)
{
   AfxMessageBox(_T("Edit.... not implemented"));
}

void CPyScriptEngine::Debug(LPCTSTR lpszScriptFile)
{
   AfxMessageBox(_T("Debug.... not implemented"));
}
