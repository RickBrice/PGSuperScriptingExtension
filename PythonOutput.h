#pragma once

#include <mutex>
#include <string>

// Message sent to the console view when new Python output is available. The view reads it with
// CPythonOutput::GetText.
#define WM_PYTHON_OUTPUT (WM_APP + 0x0100)

// Collects everything Python writes to sys.stdout and sys.stderr, and tells the Python console view
// when there is something new to show. Output written while the view is closed is kept, so opening
// the view shows what scripts printed earlier.
class CPythonOutput
{
public:
   static CPythonOutput& Instance();

   // Points sys.stdout and sys.stderr at this object. Call with the GIL held, after the interpreter starts.
   void Install();

   // Restores the sys.stdout and sys.stderr that Install replaced. Call with the GIL held.
   void Uninstall();

   void Write(const std::wstring& text);

   // Forgets all output, e.g. when the document closes. Tells the listener, if any, to clear its view.
   void Clear();

   // Returns the text written since position nFrom, and the position to read from next time. If the
   // older text was discarded to limit memory use, bReload is set and the returned text is everything
   // still kept; the caller should replace what it shows rather than append.
   std::wstring GetText(size_t nFrom, size_t& nNext, bool& bReload) const;

   // The window that gets WM_PYTHON_OUTPUT, or nullptr. One console view at a time.
   void SetListener(HWND hWnd);

private:
   CPythonOutput() = default;

   mutable std::mutex m_Mutex;
   std::wstring m_Text;    // the text kept (the newest output)
   size_t m_nDiscarded = 0; // characters dropped from the front of m_Text
   HWND m_hListener = nullptr;
   DWORD m_UIThreadID = 0;

   py::object m_OldStdOut;
   py::object m_OldStdErr;
};
