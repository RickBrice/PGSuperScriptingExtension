#include "stdafx.h"
#include "PyEdit.h"
#include <IFace\Tools.h>
#include <IFace\Project.h>

void CPyEdit::Enter()
{
   auto pBroker = Lock(m_pBroker);
   if (m_pEdit)
   {
      throw std::runtime_error("This edit is open already");
   }

   GET_IFACE2(pBroker, IProjectEdit, pProjectEdit);
   m_pEdit.reset(new WBFL::EAF::EditScope(pProjectEdit->Edit(m_Name))); // EditScope can't be moved, so make_unique can't be used
}

bool CPyEdit::Exit(const py::object& type, const py::object&, const py::object&)
{
   auto pEdit = std::move(m_pEdit); // the edit is over when this function returns, whatever happens
   if (pEdit && type.is_none())
   {
      pEdit->Commit(); // throws if the bridge can't be built with the changes. They are put back then
   }
   return false; // Python goes on with the exception
}
