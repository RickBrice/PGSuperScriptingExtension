#pragma once

#include <MFCTools\Exceptions.h>
#include <EAF\EAFExceptions.h>

// Requests that the program refused become a RuntimeError in Python. Two kinds, until all of PGSuper throws the second one.
void handle_unwind_exception(CXUnwind* pException);
void handle_unwind_exception(const WBFL::EAF::XUnwind& e);

// The program can't go on (a wrong result is worse than a closed program). The program's window tells the user, offers to save, and closes,
// as after the same error without a script. Python gets a RuntimeError, so the script stops too.
void handle_shutdown_exception(const WBFL::EAF::XShutDown& e);
