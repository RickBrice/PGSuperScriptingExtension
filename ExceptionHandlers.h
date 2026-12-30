#pragma once
#include <MFCTools\Exceptions.h>
#include <EAF\EAFExceptions.h>

// Translates C++ exceptions thrown by PGSuper into Python exceptions. Call it while the bridgelink module is initialized.
//
// - A request that the program refused (XUnwind, and CXUnwind until nothing throws it any more) becomes a RuntimeError with the
//   message for the user. The text of std::exception is for the log.
// - XShutDown means the program can't go on (a wrong result is worse than a closed program). The program's window tells the user,
//   offers to save, and closes, as after the same error without a script. Python gets a RuntimeError, so the script stops too.
void register_exception_translators();
