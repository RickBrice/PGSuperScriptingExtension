#pragma once

#include <AgentTools.h>
#include <EAF\StatusEntry.h>
#include <memory>
#include <string>

namespace Scripting
{
   /// An item of the Status Center:
   ///
   ///    for item in pgsuper.status:
   ///       print(item.severity, item.message, [r["id"] for r in item.resolutions])
   ///
   /// The item is a copy from when status was read. resolve and remove raise a RuntimeError if it is gone by then.
   class StatusItem
   {
   public:
      static py::list GetItems(const std::weak_ptr<WBFL::EAF::Broker>& pBroker);

      std::string GetSeverity() const;          ///< "Error", "Warning" or "Info"
      std::_tstring GetRule() const;            ///< Doesn't change when the message does, so a script compares this
      std::_tstring GetMessage() const;
      py::dict GetLocation() const;             ///< "part" and the IDs, or empty
      py::list GetResolutions() const;          ///< Dicts with "id", "title", "explanation" and "inputs"
      bool CanRemove() const;

      /// Applies a resolution. The values are a dict: a number, or one of the choices
      void Resolve(const std::_tstring& resolutionID, const py::dict& values) const;
      void Remove() const;

   private:
      std::weak_ptr<WBFL::EAF::Broker> m_pBroker;
      StatusItemIDType m_ID = INVALID_ID;
      WBFL::EAF::StatusEntry m_Entry;
   };
}
