#include "stdafx.h"
#include "PythonOutput.h"

// Experimental code for creating Python bindings to PGSuper, using pybind11
// (https://pybind11.readthedocs.io)
#pragma warning (disable : 4267)

#include "resource.h"

#include <initguid.h>
#include "dllmain.h"
#include "CLSID.h"
#include "PGSuperScriptingAgentImp.h"
#include "PGSuperCatCom.h"
#include "PGSpliceCatCom.h"
#include <EAF\EAFUIIntegration.h>
#include <EAF\EAFStatusCenter.h>
#include <EAF/EAFGraphManager.h>
#include <IFace\Selection.h>
#include <IFace\AnalysisResults.h>
#include <IFace\Bridge.h>
#include <IFace\Intervals.h>
#include "Scripting.h"
#include <EAF\EAFApp.h>
#include <EAF\EAFUtilities.h>
#include <psgLib\psgLib.h>


#include "PyEditorDocTemplate.h"
#include "PyEditorDoc.h"
#include "PyEditorFrame.h"
#include "PyEditorView.h"


#include "Bindings.h"

#include "ExceptionHandlers.h"

// include files for the "export" functions
#include "PyProjectTypes.h"
#include "PyPGSuperTypes.h"
#include "PyViewTypes.h"
#include "PyGraphTypes.h"
#include "PyBridgeTypes.h"
#include "PyPointOfInterestTypes.h"
#include "PyAnalysis.h"

#include <EAF/ComponentModule.h>
WBFL::EAF::ComponentModule _Module;
EAF_BEGIN_OBJECT_MAP(ObjectMap)
EAF_OBJECT_ENTRY(CLSID_PGSuperScriptingAgent, CPGSuperScriptingAgent)
EAF_END_OBJECT_MAP()

CPyPGSuper& GetApp() 
{ 
   AFX_MANAGE_STATE(AfxGetStaticModuleState());
   CExtensionApp* pApp = (CExtensionApp*)AfxGetApp();
   return pApp->m_pyPGSuper;  
}

// Library entries of the projects that are opened from now on. Returns the choice from before.
LibraryConflictChoice SetLibraryConflicts(LibraryConflictChoice choice)
{
   return psglibSetLibraryConflictChoice(EAFGetApp()->GetNotificationService(), choice);
}

// The bridgelink module is built into this DLL. Scripts use it with "import bridgelink".
// Python naming conventions: classes are CapWords, functions, methods and properties
// are snake_case, enumeration members and constants are UPPER_CASE.
PYBIND11_EMBEDDED_MODULE(bridgelink, m)
{
   m.doc() = "Scripting interface to PGSuper and PGSplice";

   register_exception_translators();

   m.def("get_pgsuper", &GetApp, py::return_value_policy::reference, "Returns the PGSuper object for the open project");

   py::native_enum<LibraryConflictChoice>(m, "LibraryConflicts", "enum.Enum",
      "What to do with a library entry of a project that has the name of an entry in the master library, and other values.")
      .value("ASK", LibraryConflictChoice::Ask, "Ask the user")
      .value("KEEP_PROJECT", LibraryConflictChoice::KeepProject, "The project keeps its entry under a new name, so its results don't change")
      .value("USE_MASTER", LibraryConflictChoice::UseMaster, "The project uses the entry of the master library, so its results can change")
      .finalize();
   m.def("set_library_conflicts", &SetLibraryConflicts, py::arg("choice"),
      "Makes the choice for the projects that are opened from now on. Returns the choice from before, so a script can put it back.");

   // enums first, so the classes that use them get proper signatures
   export_pgsuper_types(m);
   export_project_types(m);
   export_view_types(m);
   export_graph_types(m);
   export_bridge_types(m);
   export_point_of_interest_types(m);
   export_analysis_types(m); // after export_graph_types, which registers ResultsType

   // Point2d, Direction, SectionValue and other WBFL types are registered by WBFL's own Python bindings (pyWBFL's
   // wbfl package), so import them. Without the package, bridgelink still works, but calls that return
   // WBFL types fail.
   try
   {
      py::module_::import("wbfl.system");
      py::module_::import("wbfl.geometry");
      py::module_::import("wbfl.cogo");
   }
   catch (py::error_already_set& e)
   {
      if (!e.matches(PyExc_ImportError)) throw;
      py::module_::import("warnings").attr("warn")(
         "The wbfl package (pyWBFL) wasn't found, so results that are WBFL types (Point2d, Direction, SectionValue) aren't available: " + std::string(e.what()));
   }
}

// Scripts use WBFL's own Python bindings, the wbfl package from pyWBFL (wbfl.units, wbfl.geometry,
// wbfl.cogo...), for WBFL types. In a development setup the package is pyWBFL's build output,
// %ARPDIR%\pyWBFL\build\x64\<configuration>; pyWBFL must be built against the same WBFL as BridgeLink.
// It is appended to sys.path, so a wbfl package found through PYTHONPATH or installed with BridgeLink
// comes first. (Where BridgeLink installs the package is still to be decided.)
static void AddPyWBFLDevelopmentBuildToPath()
{
#if defined _DEBUG
   const char* configuration = "Debug";
#else
   const char* configuration = "Release";
#endif

   try
   {
      auto os = py::module_::import("os");
      auto arpdir = os.attr("environ").attr("get")("ARPDIR");
      if (arpdir.is_none()) return;

      auto path = os.attr("path");
      auto build = path.attr("join")(arpdir, "pyWBFL", "build", "x64", configuration);
      if (path.attr("isdir")(path.attr("join")(build, "wbfl")).cast<bool>())
      {
         py::module_::import("sys").attr("path").attr("append")(build);
      }
   }
   catch (py::error_already_set& e)
   {
      e.discard_as_unraisable("adding the pyWBFL build folder to sys.path");
   }
}

BEGIN_MESSAGE_MAP(CExtensionApp, CWinApp)
END_MESSAGE_MAP()

CExtensionApp theApp;

BOOL CExtensionApp::InitInstance()
{
   _Module.Init(ObjectMap);

   SetRegistryKey(_T("Washington State Department of Transportation"));
   ReadSettings();

   if (m_pDocManager == nullptr)
   {
      m_pDocManager = new CDocManager();
   }
   CPyEditorDocTemplate* pDocTemplate = new CPyEditorDocTemplate(IDR_PYEDITOR, RUNTIME_CLASS(CPyEditorDoc), RUNTIME_CLASS(CPyEditorFrame), RUNTIME_CLASS(CPyEditorView));
   m_pDocManager->AddDocTemplate(pDocTemplate);


   //Load the scintilla dll
   //m_hSciDLL = LoadLibraryFromApplicationDirectory(_T("SciLexer.dll"));
   //if (m_hSciDLL == nullptr)
   //{
   //   //AfxMessageBox(_T("Scintilla DLL is not installed, Please download the SciTE editor and copy the SciLexer.dll into this application's directory"));
   //   //return FALSE;
   //}

   //HINSTANCE hDLL = LoadLibraryFromApplicationDirectory(_T("PyDebugPP.dll"));

   // PYBIND11_EMBEDDED_MODULE has already registered the bridgelink module. This thread
   // (the UI thread) holds the GIL from here on.
   py::initialize_interpreter();
   CPythonOutput::Instance().Install(); // Python output goes to the Python Console view
   AddPyWBFLDevelopmentBuildToPath();

   return CWinApp::InitInstance();
}

int CExtensionApp::ExitInstance()
{
   WriteSettings();

   CPythonOutput::Instance().Uninstall();
   py::finalize_interpreter();

   if (m_pDocManager)
   {
      delete m_pDocManager;
      m_pDocManager = nullptr;
   }
   
   _Module.Term();

   return CWinApp::ExitInstance();
}

HMODULE CExtensionApp::LoadLibraryFromApplicationDirectory(LPCTSTR lpFileName)
{
   //Get the Application diretory
   TCHAR szFullPath[_MAX_PATH];
   szFullPath[0] = _T('\0');
   if (GetModuleFileName(nullptr, szFullPath, _countof(szFullPath)) == 0)
      return nullptr;

   //Form the new path
   TCHAR szDrive[_MAX_DRIVE];
   szDrive[0] = _T('\0');
   TCHAR szDir[_MAX_DIR];
   szDir[0] = _T('\0');
   _tsplitpath_s(szFullPath, szDrive, sizeof(szDrive) / sizeof(TCHAR), szDir, sizeof(szDir) / sizeof(TCHAR), nullptr, 0, nullptr, 0);
   TCHAR szFname[_MAX_FNAME];
   szFname[0] = _T('\0');
   TCHAR szExt[_MAX_EXT];
   szExt[0] = _T('\0');
   _tsplitpath_s(lpFileName, nullptr, 0, nullptr, 0, szFname, sizeof(szFname) / sizeof(TCHAR), szExt, sizeof(szExt) / sizeof(TCHAR));
   _tmakepath_s(szFullPath, sizeof(szFullPath) / sizeof(TCHAR), szDrive, szDir, szFname, szExt);

   //Delegate to LoadLibrary    
   return LoadLibrary(szFullPath);
}

const CString& CExtensionApp::GetScriptPath() const
{
   return m_ScriptPath;
}

void CExtensionApp::ReadSettings()
{
   AFX_MANAGE_STATE(AfxGetStaticModuleState());

   LPWSTR path;
   HRESULT hr = ::SHGetKnownFolderPath(FOLDERID_RoamingAppData, KF_FLAG_DEFAULT, NULL, &path);
   ATLASSERT(SUCCEEDED(hr));

   CString strDefaultPath;
   strDefaultPath.Format(_T("%s\\PGSuper\\Scripts"), path);
   m_ScriptPath = GetProfileString(_T("Options"), _T("ScriptPath"), strDefaultPath);

   // Make sure the macro folder exists, so the Macro Manager can create macros in it
   ::SHCreateDirectoryEx(nullptr, m_ScriptPath, nullptr);
}

void CExtensionApp::WriteSettings()
{
   AFX_MANAGE_STATE(AfxGetStaticModuleState());
   WriteProfileString(_T("Options"), _T("ScriptPath"), m_ScriptPath);
}