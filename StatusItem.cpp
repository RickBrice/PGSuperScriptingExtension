#include "stdafx.h"
#include "StatusItem.h"
#include <EAF\EAFStatusCenter.h>
#include <IFace\Tools.h>

namespace py = boost::python;

namespace
{
   std::string ToUtf8(const std::_tstring& text) { return std::string(CT2A(text.c_str(), CP_UTF8)); }
   std::_tstring FromPython(const py::object& value) { return std::_tstring(CA2T(py::extract<std::string>(py::str(value))().c_str(), CP_UTF8)); }

   [[noreturn]] void Raise(const char* message)
   {
      PyErr_SetString(PyExc_RuntimeError, message);
      py::throw_error_already_set();
      throw; // never gets here
   }

   std::shared_ptr<IEAFStatusCenter> GetStatusCenter(const std::weak_ptr<WBFL::EAF::Broker>& pWeakBroker)
   {
      auto pBroker = pWeakBroker.lock();
      if (!pBroker) Raise("The project is closed");
      GET_IFACE2(pBroker, IEAFStatusCenter, pStatusCenter);
      return pStatusCenter;
   }
}

namespace Scripting
{
   py::list StatusItem::GetItems(const std::weak_ptr<WBFL::EAF::Broker>& pBroker)
   {
      py::list items;
      auto pStatusCenter = GetStatusCenter(pBroker);
      for (auto id : pStatusCenter->GetItems())
      {
         StatusItem item;
         item.m_pBroker = pBroker;
         item.m_ID = id;
         item.m_Entry = pStatusCenter->GetEntry(id);
         items.append(item);
      }
      return items;
   }

   std::string StatusItem::GetSeverity() const
   {
      using enum WBFL::System::ValidationSeverity;
      return m_Entry.Finding.Severity == Error ? "Error" : m_Entry.Finding.Severity == Warning ? "Warning" : "Info";
   }

   std::string StatusItem::GetRule() const { return ToUtf8(m_Entry.Finding.Rule); }
   std::string StatusItem::GetMessage() const { return ToUtf8(m_Entry.Finding.Message); }

   py::dict StatusItem::GetLocation() const
   {
      py::dict location;
      if (m_Entry.Location)
      {
         location["Part"] = ToUtf8(m_Entry.Location->Part);
         for (const auto& id : m_Entry.Location->IDs) location[ToUtf8(id.Name)] = ToUtf8(id.Value);
      }
      return location;
   }

   py::list StatusItem::GetResolutions() const
   {
      py::list resolutions;
      for (const auto& resolution : m_Entry.Resolutions)
      {
         py::list inputs;
         for (const auto& input : resolution.Inputs)
         {
            py::list choices;
            for (const auto& choice : input.Choices) choices.append(ToUtf8(choice));
            py::dict in;
            in["Name"] = ToUtf8(input.Name);
            in["Description"] = ToUtf8(input.Description);
            in["Choices"] = choices;
            in["Default"] = input.Default ? py::object(ToUtf8(*input.Default)) : py::object();
            in["IsRequired"] = input.IsRequired && !input.Default;
            inputs.append(in);
         }
         py::dict r;
         r["ID"] = ToUtf8(resolution.ID);
         r["Title"] = ToUtf8(resolution.Title);
         r["Explanation"] = ToUtf8(resolution.Explanation);
         r["Inputs"] = inputs;
         resolutions.append(r);
      }
      return resolutions;
   }

   bool StatusItem::CanRemove() const
   {
      return GetStatusCenter(m_pBroker)->CanRemove(m_ID);
   }

   void StatusItem::Resolve(const std::string& resolutionID, const py::dict& values) const
   {
      WBFL::EAF::ResolutionValues checked;
      const py::list names = values.keys();
      for (py::ssize_t i = 0; i < py::len(names); i++) checked.emplace(FromPython(names[i]), FromPython(values[names[i]]));
      GetStatusCenter(m_pBroker)->Resolve(m_ID, std::_tstring(CA2T(resolutionID.c_str(), CP_UTF8)), checked);
   }

   void StatusItem::Remove() const
   {
      auto pStatusCenter = GetStatusCenter(m_pBroker);
      if (!pStatusCenter->CanRemove(m_ID)) Raise("This item can't be removed. It is gone already, or it is an error, which stays until its cause is corrected.");
      pStatusCenter->Remove(m_ID);
   }
}
