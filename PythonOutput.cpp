#include "stdafx.h"
#include "PythonOutput.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

namespace
{
   constexpr size_t MaxKept = 2'000'000; // characters of output kept for the console view

   // The edit control in the console view needs \r\n line ends
   std::wstring ToEditLineEnds(const std::wstring& text)
   {
      std::wstring result;
      result.reserve(text.size() + text.size() / 16);
      for (size_t i = 0; i < text.size(); i++)
      {
         wchar_t c = text[i];
         if (c == L'\n' && (i == 0 || text[i - 1] != L'\r'))
         {
            result += L'\r';
         }
         result += c;
      }
      return result;
   }
}

CPythonOutput& CPythonOutput::Instance()
{
   static CPythonOutput output;
   return output;
}

void CPythonOutput::Install()
{
   m_UIThreadID = ::GetCurrentThreadId();

   auto sys = py::module_::import("sys");
   m_OldStdOut = sys.attr("stdout");
   m_OldStdErr = sys.attr("stderr");

   // A minimal text stream: print(), tracebacks and code.InteractiveConsole only need write and flush
   auto types = py::module_::import("types");
   py::object writer = types.attr("SimpleNamespace")(
      py::arg("write") = py::cpp_function([](const std::wstring& text) { CPythonOutput::Instance().Write(text); return text.size(); }),
      py::arg("flush") = py::cpp_function([]() {}),
      py::arg("isatty") = py::cpp_function([]() { return false; }),
      py::arg("encoding") = "utf-8",
      py::arg("errors") = "strict"
   );

   sys.attr("stdout") = writer;
   sys.attr("stderr") = writer;
}

void CPythonOutput::Uninstall()
{
   if (m_OldStdOut || m_OldStdErr)
   {
      auto sys = py::module_::import("sys");
      sys.attr("stdout") = m_OldStdOut ? m_OldStdOut : py::none();
      sys.attr("stderr") = m_OldStdErr ? m_OldStdErr : py::none();
   }
   m_OldStdOut = py::object();
   m_OldStdErr = py::object();
}

void CPythonOutput::Write(const std::wstring& text)
{
   if (text.empty())
   {
      return;
   }

   HWND hListener;
   {
      std::lock_guard<std::mutex> lock(m_Mutex);
      m_Text += ToEditLineEnds(text);
      if (MaxKept < m_Text.size())
      {
         size_t nDrop = m_Text.size() - MaxKept / 2;
         m_Text.erase(0, nDrop);
         m_nDiscarded += nDrop;
      }
      hListener = m_hListener;
   }

   if (hListener)
   {
      // On the UI thread, update the view now so output shows while a long script runs.
      // From other threads, post so this never waits on the UI thread.
      if (::GetCurrentThreadId() == m_UIThreadID)
      {
         ::SendMessage(hListener, WM_PYTHON_OUTPUT, 0, 0);
      }
      else
      {
         ::PostMessage(hListener, WM_PYTHON_OUTPUT, 0, 0);
      }
   }
}

void CPythonOutput::Clear()
{
   HWND hListener;
   {
      std::lock_guard<std::mutex> lock(m_Mutex);
      // Positions only need to increase. Moving past the old end, by one more than the text dropped, puts
      // every reader (even one fully up to date) before m_nDiscarded, so it reloads, to nothing.
      m_nDiscarded += m_Text.size() + 1;
      m_Text.clear();
      hListener = m_hListener;
   }

   if (hListener)
   {
      ::PostMessage(hListener, WM_PYTHON_OUTPUT, 0, 0);
   }
}

std::wstring CPythonOutput::GetText(size_t nFrom, size_t& nNext, bool& bReload) const
{
   std::lock_guard<std::mutex> lock(m_Mutex);
   nNext = m_nDiscarded + m_Text.size();
   if (nFrom < m_nDiscarded)
   {
      bReload = true;
      return m_Text;
   }

   bReload = false;
   return m_Text.substr(nFrom - m_nDiscarded);
}

void CPythonOutput::SetListener(HWND hWnd)
{
   std::lock_guard<std::mutex> lock(m_Mutex);
   m_hListener = hWnd;
}
