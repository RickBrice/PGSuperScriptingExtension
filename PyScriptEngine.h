#pragma once

// Runs Python macro files. Everything they print goes to the Python Console view (see CPythonOutput).
class CPyScriptEngine
{
public:
   CPyScriptEngine() = default;
   ~CPyScriptEngine() = default;

   // Call when the document closes: clears macro globals and the console output
   void Reset();

   void Run(LPCTSTR lpszScriptFile);
   void Edit(LPCTSTR lpszScriptFile);
   void Debug(LPCTSTR lpszScriptFile);
};
