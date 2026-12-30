#pragma once

#include <memory>
#include <stdexcept>

// Gets the object behind a wrapper's weak_ptr for a call from Python. If it's gone (the project was
// closed, for example), this throws, and pybind11 turns that into a Python RuntimeError, instead of the
// call crashing BridgeLink by dereferencing a null pointer.
template <class T>
std::shared_ptr<T> Lock(const std::weak_ptr<T>& p)
{
   auto sp = p.lock();
   if (!sp)
   {
      throw std::runtime_error("The PGSuper project this object belongs to is no longer open");
   }
   return sp;
}

template <class T>
std::shared_ptr<T> Lock(std::shared_ptr<T> p)
{
   if (!p)
   {
      throw std::runtime_error("The PGSuper project this object belongs to is no longer open");
   }
   return p;
}
