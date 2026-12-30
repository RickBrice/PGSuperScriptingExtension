#include "stdafx.h"
#include "PyLossParameters.h"

void CPyLossParameters::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   auto broker = pBroker.lock();
   m_pLossParameters = broker->FindInterface<ILossParameters>(IID_ILossParameters);
}

void CPyLossParameters::Reset()
{
   m_pLossParameters.reset();
}

PrestressLossCriteria::LossMethodType CPyLossParameters::GetLossMethod() const
{
   return Lock(m_pLossParameters)->GetLossMethod();
}

PrestressLossCriteria::TimeDependentConcreteModelType CPyLossParameters::GetTimeDependentModel() const
{
   return Lock(m_pLossParameters)->GetTimeDependentModel();
}

void CPyLossParameters::SetIgnoreCreepEffects(bool bIgnore)
{
   Lock(m_pLossParameters)->IgnoreCreepEffects(bIgnore);
}

bool CPyLossParameters::GetIgnoreCreepEffects() const
{
   return Lock(m_pLossParameters)->IgnoreCreepEffects();
}

void CPyLossParameters::SetIgnoreShrinkageEffects(bool bIgnore)
{
   Lock(m_pLossParameters)->IgnoreShrinkageEffects(bIgnore);
}

bool CPyLossParameters::GetIgnoreShrinkageEffects() const
{
   return Lock(m_pLossParameters)->IgnoreShrinkageEffects();
}

void CPyLossParameters::SetIgnoreRelaxationEffects(bool bIgnore)
{
   Lock(m_pLossParameters)->IgnoreRelaxationEffects(bIgnore);
}

bool CPyLossParameters::GetIgnoreRelaxationEffects() const
{
   return Lock(m_pLossParameters)->IgnoreRelaxationEffects();
}

void CPyLossParameters::SetIgnoreTimeDependentEffects(bool bIgnoreCreep, bool bIgnoreShrinkage, bool bIgnoreRelaxation)
{
   Lock(m_pLossParameters)->IgnoreTimeDependentEffects(bIgnoreCreep, bIgnoreShrinkage, bIgnoreRelaxation);
}

void CPyLossParameters::SetTendonPostTensionParameters(Float64 Dset, Float64 wobble, Float64 friction)
{
   Lock(m_pLossParameters)->SetTendonPostTensionParameters(Dset, wobble, friction);
}

void CPyLossParameters::GetTendonPostTensionParameters(Float64* Dset, Float64* wobble, Float64* friction) const
{
   Lock(m_pLossParameters)->GetTendonPostTensionParameters(Dset, wobble, friction);
}

void CPyLossParameters::SetTemporaryStrandPostTensionParameters(Float64 Dset, Float64 wobble, Float64 friction)
{
   Lock(m_pLossParameters)->SetTemporaryStrandPostTensionParameters(Dset, wobble, friction);
}

void CPyLossParameters::GetTemporaryStrandPostTensionParameters(Float64* Dset, Float64* wobble, Float64* friction) const
{
   Lock(m_pLossParameters)->GetTemporaryStrandPostTensionParameters(Dset, wobble, friction);
}

void CPyLossParameters::SetUseGeneralLumpSumLosses(bool bLumpSum)
{
   Lock(m_pLossParameters)->UseGeneralLumpSumLosses(bLumpSum);
}

bool CPyLossParameters::GetUseGeneralLumpSumLosses() const
{
   return Lock(m_pLossParameters)->UseGeneralLumpSumLosses();
}

Float64 CPyLossParameters::GetBeforeXferLosses() const
{
   return Lock(m_pLossParameters)->GetBeforeXferLosses();
}

void CPyLossParameters::SetBeforeXferLosses(Float64 loss)
{
   Lock(m_pLossParameters)->SetBeforeXferLosses(loss);
}

Float64 CPyLossParameters::GetAfterXferLosses() const
{
   return Lock(m_pLossParameters)->GetAfterXferLosses();
}

void CPyLossParameters::SetAfterXferLosses(Float64 loss)
{
   Lock(m_pLossParameters)->SetAfterXferLosses(loss);
}

Float64 CPyLossParameters::GetLiftingLosses() const
{
   return Lock(m_pLossParameters)->GetLiftingLosses();
}

void CPyLossParameters::SetLiftingLosses(Float64 loss)
{
   Lock(m_pLossParameters)->SetLiftingLosses(loss);
}

Float64 CPyLossParameters::GetShippingLosses() const
{
   return Lock(m_pLossParameters)->GetShippingLosses();
}

void CPyLossParameters::SetShippingLosses(Float64 loss)
{
   Lock(m_pLossParameters)->SetShippingLosses(loss);
}

Float64 CPyLossParameters::GetBeforeTempStrandRemovalLosses() const
{
   return Lock(m_pLossParameters)->GetBeforeTempStrandRemovalLosses();
}

void CPyLossParameters::SetBeforeTempStrandRemovalLosses(Float64 loss)
{
   Lock(m_pLossParameters)->SetBeforeTempStrandRemovalLosses(loss);
}

Float64 CPyLossParameters::GetAfterTempStrandRemovalLosses() const
{
   return Lock(m_pLossParameters)->GetAfterTempStrandRemovalLosses();
}

void CPyLossParameters::SetAfterTempStrandRemovalLosses(Float64 loss)
{
   Lock(m_pLossParameters)->SetAfterTempStrandRemovalLosses(loss);
}

Float64 CPyLossParameters::GetAfterDeckPlacementLosses() const
{
   return Lock(m_pLossParameters)->GetAfterDeckPlacementLosses();
}

void CPyLossParameters::SetAfterDeckPlacementLosses(Float64 loss)
{
   Lock(m_pLossParameters)->SetAfterDeckPlacementLosses(loss);
}

Float64 CPyLossParameters::GetAfterSIDLLosses() const
{
   return Lock(m_pLossParameters)->GetAfterSIDLLosses();
}

void CPyLossParameters::SetAfterSIDLLosses(Float64 loss)
{
   Lock(m_pLossParameters)->SetAfterSIDLLosses(loss);
}

Float64 CPyLossParameters::GetFinalLosses() const
{
   return Lock(m_pLossParameters)->GetFinalLosses();
}

void CPyLossParameters::SetFinalLosses(Float64 loss)
{
   Lock(m_pLossParameters)->SetFinalLosses(loss);
}
