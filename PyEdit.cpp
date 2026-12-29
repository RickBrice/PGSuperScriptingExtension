#include "stdafx.h"
#include "PyEdit.h"
#include <IFace\Tools.h>
#include <IFace\Project.h>

void CPyEdit::Enter()
{
   auto pBroker = m_pBroker.lock();
   if (!pBroker || m_pEdit)
   {
      PyErr_SetString(PyExc_RuntimeError, pBroker ? "This edit is open already" : "The project is closed");
      boost::python::throw_error_already_set();
   }

   GET_IFACE2(pBroker, IProjectEdit, pProjectEdit);
   m_pEdit.reset(new WBFL::EAF::EditScope(pProjectEdit->Edit(std::_tstring(CA2T(m_Name.c_str(), CP_UTF8)))));
}

bool CPyEdit::Exit(boost::python::object type, boost::python::object, boost::python::object)
{
   auto pEdit = std::move(m_pEdit); // the edit is over when this function returns, whatever happens
   if (pEdit && type.is_none())
   {
      pEdit->Commit(); // throws if the bridge can't be built with the changes. They are put back then
   }
   return false; // Python goes on with the exception
}
