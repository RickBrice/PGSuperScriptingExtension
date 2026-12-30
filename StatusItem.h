#pragma once

#include <AgentTools.h>
#include <EAF\StatusEntry.h>
#include <memory>
#include <string>

namespace Scripting
{
   /// An item of the Status Center:
   ///
   ///    for item in pgsuper.Status:
   ///       print(item.Severity, item.Message, [r["ID"] for r in item.Resolutions])
   ///
   /// The item is a copy from when Status was read. Resolve and Remove raise a RuntimeError if it is gone by then.
   class StatusItem
   {
   public:
      static boost::python::list GetItems(const std::weak_ptr<WBFL::EAF::Broker>& pBroker);

      std::string GetSeverity() const; ///< "Error", "Warning" or "Info"
      std::string GetRule() const;     ///< Doesn't change when the message does, so a script compares this
      std::string GetMessage() const;
      boost::python::dict GetLocation() const; ///< "Part" and the IDs, or empty
      boost::python::list GetResolutions() const;
      bool CanRemove() const;

      /// Applies a resolution. The values are a dict: a number, or one of the choices
      void Resolve(const std::string& resolutionID, const boost::python::dict& values) const;
      void Remove() const;

   private:
      std::weak_ptr<WBFL::EAF::Broker> m_pBroker;
      StatusItemIDType m_ID = INVALID_ID;
      WBFL::EAF::StatusEntry m_Entry;
   };
}
