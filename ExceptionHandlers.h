#pragma once

#include <MFCTools\Exceptions.h>
#include <EAF\EAFExceptions.h>

// Requests that the program refused become a RuntimeError in Python. Two kinds, until all of PGSuper throws the second one.
void handle_unwind_exception(CXUnwind* pException);
void handle_unwind_exception(const WBFL::EAF::XUnwind& e);
