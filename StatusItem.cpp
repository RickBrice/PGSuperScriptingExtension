#include "stdafx.h"
#include "StatusItem.h"
#include <EAF\EAFStatusCenter.h>
#include <IFace\Tools.h>

namespace
{
   // a number, or one of the choices, as the text that the Status Center takes
   std::_tstring ToText(py::handle value) { return py::str(value).cast<std::_tstring>(); }

   std::shared_ptr<IEAFStatusCenter> GetStatusCenter(const std::weak_ptr<WBFL::EAF::Broker>& pWeakBroker)
   {
      auto pBroker = Lock(pWeakBroker);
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

   std::_tstring StatusItem::GetRule() const { return m_Entry.Finding.Rule; }
   std::_tstring StatusItem::GetMessage() const { return m_Entry.Finding.Message; }

   py::dict StatusItem::GetLocation() const
   {
      py::dict location;
      if (m_Entry.Location)
      {
         location["part"] = m_Entry.Location->Part;
         for (const auto& id : m_Entry.Location->IDs) location[py::cast(id.Name)] = id.Value;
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
            for (const auto& choice : input.Choices) choices.append(choice);
            py::dict in;
            in["name"] = input.Name;
            in["description"] = input.Description;
            in["choices"] = choices;
            in["default"] = input.Default ? py::cast(*input.Default) : py::object(py::none());
            in["is_required"] = input.IsRequired && !input.Default;
            inputs.append(in);
         }
         py::dict r;
         r["id"] = resolution.ID;
         r["title"] = resolution.Title;
         r["explanation"] = resolution.Explanation;
         r["inputs"] = inputs;
         resolutions.append(r);
      }
      return resolutions;
   }

   bool StatusItem::CanRemove() const
   {
      return GetStatusCenter(m_pBroker)->CanRemove(m_ID);
   }

   void StatusItem::Resolve(const std::_tstring& resolutionID, const py::dict& values) const
   {
      WBFL::EAF::ResolutionValues checked;
      for (const auto& [name, value] : values) checked.emplace(ToText(name), ToText(value));
      GetStatusCenter(m_pBroker)->Resolve(m_ID, resolutionID, checked);
   }

   void StatusItem::Remove() const
   {
      auto pStatusCenter = GetStatusCenter(m_pBroker);
      if (!pStatusCenter->CanRemove(m_ID))
      {
         throw std::runtime_error("This item can't be removed. It is gone already, or it is an error, which stays until its cause is corrected.");
      }
      pStatusCenter->Remove(m_ID);
   }
}
