#include "stdafx.h"
#include "PyPGSuperTypes.h"

#include <psgLib/PrestressLossCriteria.h>

// Python naming: enumeration members are UPPER_CASE (PEP 8 constants)

void export_pgsuper_types(py::module_& m)
{
   py::native_enum<pgsTypes::AnalysisType>(m, "AnalysisType", "enum.Enum")
      .value("SIMPLE", pgsTypes::Simple)
      .value("CONTINUOUS", pgsTypes::Continuous)
      .value("ENVELOPE", pgsTypes::Envelope)
      .finalize();

   py::native_enum<pgsTypes::StressLocation>(m, "StressLocation", "enum.Enum")
      .value("TOP_GIRDER", pgsTypes::TopGirder)
      .value("BOTTOM_GIRDER", pgsTypes::BottomGirder)
      .value("TOP_DECK", pgsTypes::TopDeck)
      .value("BOTTOM_DECK", pgsTypes::BottomDeck)
      .finalize();

   py::native_enum<pgsTypes::TrafficBarrierOrientation>(m, "TrafficBarrierOrientation", "enum.Enum")
      .value("LEFT", pgsTypes::tboLeft)
      .value("RIGHT", pgsTypes::tboRight)
      .finalize();

   py::native_enum<pgsTypes::SectionPropertyType>(m, "SectionPropertyType", "enum.Enum")
      .value("GROSS_NONCOMPOSITE", pgsTypes::sptGrossNoncomposite)
      .value("GROSS", pgsTypes::sptGross)
      .value("TRANSFORMED_NONCOMPOSITE", pgsTypes::sptTransformedNoncomposite)
      .value("TRANSFORMED", pgsTypes::sptTransformed)
      .value("NET_GIRDER", pgsTypes::sptNetGirder)
      .value("NET_DECK", pgsTypes::sptNetDeck)
      .finalize();

   py::native_enum<pgsTypes::MemberEndType>(m, "MemberEndType", "enum.Enum")
      .value("START", pgsTypes::metStart)
      .value("END", pgsTypes::metEnd)
      .finalize();

   py::native_enum<pgsTypes::MeasurementType>(m, "MeasurementType", "enum.Enum")
      .value("NORMAL_TO_ITEM", pgsTypes::NormalToItem)
      .value("ALONG_ITEM", pgsTypes::AlongItem)
      .finalize();

   py::native_enum<pgsTypes::MeasurementLocation>(m, "MeasurementLocation", "enum.Enum")
      .value("AT_PIER_LINE", pgsTypes::AtPierLine)
      .value("AT_CENTERLINE_BEARING", pgsTypes::AtCenterlineBearing)
      .finalize();

   py::native_enum<pgsTypes::OffsetMeasurementType>(m, "OffsetMeasurementType", "enum.Enum")
      .value("ALIGNMENT", pgsTypes::omtAlignment, "Offset from the alignment")
      .value("BRIDGE", pgsTypes::omtBridge, "Offset from the bridge line")
      .finalize();

   py::native_enum<pgsTypes::PierFaceType>(m, "PierFace", "enum.Enum")
      .value("BACK", pgsTypes::Back, "The side of the pier at the end of a span")
      .value("AHEAD", pgsTypes::Ahead, "The side of the pier at the start of a span")
      .finalize();

   py::native_enum<pgsTypes::PlanCoordinateType>(m, "PlanCoordinateType", "enum.Enum")
      .value("LOCAL", pgsTypes::pcLocal)
      .value("GLOBAL", pgsTypes::pcGlobal)
      .finalize();

   py::native_enum<pgsTypes::ConcreteType>(m, "ConcreteType", "enum.Enum")
      .value("NORMAL", pgsTypes::Normal)
      .value("ALL_LIGHTWEIGHT", pgsTypes::AllLightweight)
      .value("SAND_LIGHTWEIGHT", pgsTypes::SandLightweight)
      .finalize();

   py::native_enum<PrestressLossCriteria::LossMethodType>(m, "LossMethod", "enum.Enum")
      .value("AASHTO_REFINED", PrestressLossCriteria::LossMethodType::AASHTO_REFINED)
      .value("AASHTO_LUMPSUM", PrestressLossCriteria::LossMethodType::AASHTO_LUMPSUM)
      .value("GENERAL_LUMPSUM", PrestressLossCriteria::LossMethodType::GENERAL_LUMPSUM)
      .value("WSDOT_LUMPSUM", PrestressLossCriteria::LossMethodType::WSDOT_LUMPSUM)
      .value("AASHTO_LUMPSUM_2005", PrestressLossCriteria::LossMethodType::AASHTO_LUMPSUM_2005)
      .value("AASHTO_REFINED_2005", PrestressLossCriteria::LossMethodType::AASHTO_REFINED_2005)
      .value("WSDOT_LUMPSUM_2005", PrestressLossCriteria::LossMethodType::WSDOT_LUMPSUM_2005)
      .value("WSDOT_REFINED_2005", PrestressLossCriteria::LossMethodType::WSDOT_REFINED_2005)
      .value("WSDOT_REFINED", PrestressLossCriteria::LossMethodType::WSDOT_REFINED)
      .value("TXDOT_REFINED_2004", PrestressLossCriteria::LossMethodType::TXDOT_REFINED_2004)
      .value("TXDOT_REFINED_2013", PrestressLossCriteria::LossMethodType::TXDOT_REFINED_2013)
      .value("TIME_STEP", PrestressLossCriteria::LossMethodType::TIME_STEP)
      .finalize();

   py::native_enum<PrestressLossCriteria::TimeDependentConcreteModelType>(m, "TimeDependentModel", "enum.Enum")
      .value("AASHTO", PrestressLossCriteria::TimeDependentConcreteModelType::AASHTO)
      .value("ACI209", PrestressLossCriteria::TimeDependentConcreteModelType::ACI209)
      .value("CEBFIP", PrestressLossCriteria::TimeDependentConcreteModelType::CEBFIP)
      .finalize();
}
