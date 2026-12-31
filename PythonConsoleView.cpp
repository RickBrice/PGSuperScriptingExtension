#include "stdafx.h"
#include "PythonConsoleView.h"
#include "PythonOutput.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

namespace
{
   constexpr UINT IDC_CONSOLE_OUTPUT = 100;
   constexpr UINT IDC_CONSOLE_PROMPT = 101;
   constexpr UINT IDC_CONSOLE_INPUT = 102;

   const TCHAR* CommandPrompt = _T(">>>");
   const TCHAR* ContinuePrompt = _T("...");
}

IMPLEMENT_DYNCREATE(CPythonConsoleView, CView)

BEGIN_MESSAGE_MAP(CPythonConsoleView, CView)
   ON_WM_CREATE()
   ON_WM_DESTROY()
   ON_WM_SIZE()
   ON_WM_SETFOCUS()
   // BridgeLink's accelerators turn Ctrl+X, Ctrl+C and Ctrl+V into these commands, so the edit controls never get the keys.
   // Undo isn't here: it is for the project, also while the console is active.
   ON_COMMAND(ID_EDIT_CUT, &CPythonConsoleView::OnEditCut)
   ON_COMMAND(ID_EDIT_COPY, &CPythonConsoleView::OnEditCopy)
   ON_COMMAND(ID_EDIT_PASTE, &CPythonConsoleView::OnEditPaste)
   ON_MESSAGE(WM_PYTHON_OUTPUT, &CPythonConsoleView::OnPythonOutput)
END_MESSAGE_MAP()

void CPythonConsoleView::OnDraw(CDC* /*pDC*/)
{
   // the child controls draw everything
}

int CPythonConsoleView::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
   if (CView::OnCreate(lpCreateStruct) == -1)
   {
      return -1;
   }

   m_Font.CreatePointFont(100, _T("Consolas"));

   CRect rect(0, 0, 0, 0);
   if (!m_Output.Create(WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_HSCROLL | ES_MULTILINE | ES_READONLY | ES_AUTOVSCROLL | ES_AUTOHSCROLL, rect, this, IDC_CONSOLE_OUTPUT) ||
       !m_Prompt.Create(CommandPrompt, WS_CHILD | WS_VISIBLE | SS_CENTERIMAGE, rect, this, IDC_CONSOLE_PROMPT) ||
       !m_Input.Create(WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL, rect, this, IDC_CONSOLE_INPUT))
   {
      return -1;
   }

   m_Output.ModifyStyleEx(0, WS_EX_CLIENTEDGE);
   m_Output.SetFont(&m_Font);
   m_Prompt.SetFont(&m_Font);
   m_Input.SetFont(&m_Font);
   m_Output.SetLimitText(0); // as much text as the control allows

   return 0;
}

void CPythonConsoleView::OnInitialUpdate()
{
   CView::OnInitialUpdate();

   GetParentFrame()->SetWindowText(_T("Python Console"));

   try
   {
      py::gil_scoped_acquire gil;
      auto code = py::module_::import("code");
      py::dict locals;
      locals["__name__"] = "__console__";
      locals["bridgelink"] = py::module_::import("bridgelink");
      m_Console = code.attr("InteractiveConsole")(locals);

      auto sys = py::module_::import("sys");
      std::wstring banner = L"Python " + sys.attr("version").cast<std::wstring>() + L"\n" +
         L"The bridgelink module is imported. Use pgsuper = bridgelink.get_pgsuper() to get started.\n";
      CPythonOutput::Instance().Write(banner);
   }
   catch (py::error_already_set& e)
   {
      CPythonOutput::Instance().Write(L"The Python console could not start: " + py::str(e.value()).cast<std::wstring>() + L"\n");
   }

   // show what was printed before the view opened, then follow new output
   ShowNewOutput();
   CPythonOutput::Instance().SetListener(GetSafeHwnd());

   m_Input.SetFocus();
}

void CPythonConsoleView::OnDestroy()
{
   CPythonOutput::Instance().SetListener(nullptr);

   if (m_Console)
   {
      py::gil_scoped_acquire gil;
      m_Console = py::object();
   }

   CView::OnDestroy();
}

void CPythonConsoleView::OnSize(UINT nType, int cx, int cy)
{
   CView::OnSize(nType, cx, cy);

   if (m_Input.GetSafeHwnd() == nullptr)
   {
      return;
   }

   CClientDC dc(this);
   CFont* pOldFont = dc.SelectObject(&m_Font);
   CSize text = dc.GetTextExtent(_T(">>> "));
   dc.SelectObject(pOldFont);

   const int gap = 4;
   int inputHeight = text.cy + 2 * gap;
   int outputHeight = (std::max)(0, cy - inputHeight - gap);

   m_Output.MoveWindow(0, 0, cx, outputHeight);
   m_Prompt.MoveWindow(gap, outputHeight + gap, static_cast<int>(text.cx), inputHeight);
   m_Input.MoveWindow(gap + static_cast<int>(text.cx), outputHeight + gap, (std::max)(0, cx - static_cast<int>(text.cx) - 2 * gap), inputHeight);
}

void CPythonConsoleView::OnSetFocus(CWnd* pOldWnd)
{
   CView::OnSetFocus(pOldWnd);
   if (m_Input.GetSafeHwnd())
   {
      m_Input.SetFocus();
   }
}

CEdit* CPythonConsoleView::GetFocusedEdit()
{
   const HWND hFocus = ::GetFocus();
   if (hFocus == nullptr) return nullptr;
   if (hFocus == m_Output.GetSafeHwnd()) return &m_Output;
   if (hFocus == m_Input.GetSafeHwnd()) return &m_Input;
   return nullptr;
}

void CPythonConsoleView::OnEditCut()
{
   if (auto* pEdit = GetFocusedEdit()) pEdit->Cut();
}

void CPythonConsoleView::OnEditCopy()
{
   if (auto* pEdit = GetFocusedEdit()) pEdit->Copy();
}

void CPythonConsoleView::OnEditPaste()
{
   if (auto* pEdit = GetFocusedEdit()) pEdit->Paste();
}

BOOL CPythonConsoleView::PreTranslateMessage(MSG* pMsg)
{
   if (pMsg->message == WM_KEYDOWN && pMsg->wParam == 'A' && ::GetKeyState(VK_CONTROL) < 0 && ::GetKeyState(VK_MENU) >= 0)
   {
      if (auto* pEdit = GetFocusedEdit())
      {
         pEdit->SetSel(0, -1);
         return TRUE;
      }
   }

   if (pMsg->message == WM_KEYDOWN && pMsg->hwnd == m_Input.GetSafeHwnd())
   {
      switch (pMsg->wParam)
      {
      case VK_RETURN: RunInput();       return TRUE;
      case VK_UP:     ShowHistory(-1);  return TRUE;
      case VK_DOWN:   ShowHistory(+1);  return TRUE;
      case VK_ESCAPE: m_Input.SetWindowText(_T("")); return TRUE;
      default: break;
      }
   }

   return CView::PreTranslateMessage(pMsg);
}

void CPythonConsoleView::RunInput()
{
   CString strLine;
   m_Input.GetWindowText(strLine);
   m_Input.SetWindowText(_T(""));

   if (!strLine.IsEmpty() && (m_History.empty() || m_History.back() != strLine))
   {
      m_History.push_back(strLine);
   }
   m_HistoryPos = m_History.size();

   // echo the command the way python.exe shows it
   CPythonOutput::Instance().Write(std::wstring(m_bMore ? ContinuePrompt : CommandPrompt) + L" " + std::wstring(strLine) + L"\n");

   if (!m_Console)
   {
      return;
   }

   CWaitCursor wait;
   try
   {
      py::gil_scoped_acquire gil;
      m_bMore = m_Console.attr("push")(std::wstring(strLine)).cast<bool>();
   }
   catch (py::error_already_set& e)
   {
      // InteractiveConsole reports ordinary errors itself; it only lets things like SystemExit through
      if (e.matches(PyExc_SystemExit))
      {
         CPythonOutput::Instance().Write(L"exit() and quit() don't close BridgeLink. Close this window instead.\n");
      }
      else
      {
         CPythonOutput::Instance().Write(py::str(e.value()).cast<std::wstring>() + L"\n");
      }
      m_Console.attr("resetbuffer")();
      m_bMore = false;
   }
   catch (std::exception& e)
   {
      CPythonOutput::Instance().Write(std::wstring(CA2W(e.what())) + L"\n");
      m_bMore = false;
   }

   UpdatePrompt();
}

void CPythonConsoleView::ShowHistory(int step)
{
   if (m_History.empty())
   {
      return;
   }

   if (step < 0 && 0 < m_HistoryPos)
   {
      m_HistoryPos--;
   }
   else if (0 < step && m_HistoryPos < m_History.size())
   {
      m_HistoryPos++;
   }

   CString strText = m_HistoryPos < m_History.size() ? m_History[m_HistoryPos] : CString();
   m_Input.SetWindowText(strText);
   m_Input.SetSel(strText.GetLength(), strText.GetLength());
}

void CPythonConsoleView::UpdatePrompt()
{
   m_Prompt.SetWindowText(m_bMore ? ContinuePrompt : CommandPrompt);
}

LRESULT CPythonConsoleView::OnPythonOutput(WPARAM /*wParam*/, LPARAM /*lParam*/)
{
   ShowNewOutput();
   return 0;
}

void CPythonConsoleView::ShowNewOutput()
{
   if (m_Output.GetSafeHwnd() == nullptr)
   {
      return;
   }

   bool bReload;
   std::wstring text = CPythonOutput::Instance().GetText(m_nShown, m_nShown, bReload);
   if (bReload)
   {
      m_Output.SetWindowText(text.c_str());
   }
   else if (!text.empty())
   {
      int length = m_Output.GetWindowTextLength();
      m_Output.SetSel(length, length);
      m_Output.ReplaceSel(text.c_str());
   }
   else
   {
      return;
   }

   int length = m_Output.GetWindowTextLength();
   m_Output.SetSel(length, length);
   m_Output.LineScroll(m_Output.GetLineCount());
   m_Output.UpdateWindow(); // show output while a long script is still running
}
