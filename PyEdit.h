#pragma once
#include <AgentTools.h>

#include <EAF\EditScope.h>
#include <memory>
#include <string>

/// Several changes as one edit, for a "with" statement in Python:
///
///    with pgsuper.edit("Losses for lifting"):
///       pgsuper.loss_parameters.ignore_creep_effects = True
///       pgsuper.load_modifiers.set_ductility_modifier(...)
///
/// The changes are one step in the Undo list. If the script raises an exception inside the block, or the project refuses the result,
/// all of them are put back. Without it, every change is an edit of its own.
class CPyEdit
{
public:
   CPyEdit(std::weak_ptr<WBFL::EAF::Broker> pBroker, const std::_tstring& name) : m_pBroker(pBroker), m_Name(name) {}

   /// __enter__: the edit begins
   void Enter();

   /// __exit__: keeps the changes, or puts them back if there is an exception. Never hides the exception.
   bool Exit(const py::object& type, const py::object& value, const py::object& traceback);

private:
   std::weak_ptr<WBFL::EAF::Broker> m_pBroker;
   std::_tstring m_Name;
   std::unique_ptr<WBFL::EAF::EditScope> m_pEdit;
};
