#pragma once

// An interactive Python console, opened from the Macros menu. Shows everything Python prints, including
// output and errors from macros, and runs commands typed at the prompt. Commands run in a
// code.InteractiveConsole, so multi-line blocks, expression echo and tracebacks work as in python.exe.
class CPythonConsoleView : public CView
{
   DECLARE_DYNCREATE(CPythonConsoleView)

protected:
   CPythonConsoleView() = default; // used by dynamic creation
   virtual ~CPythonConsoleView() = default;

public:
   void OnDraw(CDC* pDC) override;
   BOOL PreTranslateMessage(MSG* pMsg) override;
   void OnInitialUpdate() override;

protected:
   DECLARE_MESSAGE_MAP()
   afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
   afx_msg void OnDestroy();
   afx_msg void OnSize(UINT nType, int cx, int cy);
   afx_msg void OnSetFocus(CWnd* pOldWnd);
   afx_msg void OnEditCut();
   afx_msg void OnEditCopy();
   afx_msg void OnEditPaste();
   afx_msg LRESULT OnPythonOutput(WPARAM wParam, LPARAM lParam);

private:
   CFont m_Font;
   CEdit m_Output;
   CStatic m_Prompt;
   CEdit m_Input;

   py::object m_Console; // code.InteractiveConsole
   bool m_bMore = false; // true while a multi-line command is being entered

   std::vector<CString> m_History;
   size_t m_HistoryPos = 0;

   size_t m_nShown = 0; // CPythonOutput position shown so far

   CEdit* GetFocusedEdit(); // the output or the input, or nullptr
   void RunInput();
   void ShowHistory(int step);
   void UpdatePrompt();
   void ShowNewOutput();
};
