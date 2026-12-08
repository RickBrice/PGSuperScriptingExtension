#pragma once
#include <AgentTools.h>

#include <IFace\Project.h>

class CPyProjectProperties
{
public:
   void Init(std::weak_ptr<WBFL::EAF::Broker> pBroker);
   void Reset();

   std::_tstring GetBridgeName() const;
   void SetBridgeName(const std::_tstring& strName);

   std::_tstring GetBridgeID() const;
   void SetBridgeID(const std::_tstring& strID);

   std::_tstring GetJobNumber() const;
   void SetJobNumber(const std::_tstring& strJobNumber);

   std::_tstring GetEngineer() const;
   void SetEngineer(const std::_tstring& strEngineer);

   std::_tstring GetCompany() const;
   void SetCompany(const std::_tstring& strCompany);

   std::_tstring GetComments() const;
   void SetComments(const std::_tstring& strComments);

private:
   std::weak_ptr<IProjectProperties> m_pProjectProperties;
}; 
