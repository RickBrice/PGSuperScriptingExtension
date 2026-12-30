#include "stdafx.h"
#include "PyProjectTypes.h"

#include "Bindings.h"

#include <pybind11/stl_bind.h>

// These vectors are exposed by reference (not copied to a Python list), so that
// in-place changes such as alignment.horz_curves.append(curve) change the C++ data
PYBIND11_MAKE_OPAQUE(std::vector<CompoundCurveData>);
PYBIND11_MAKE_OPAQUE(std::vector<VertCurveData>);
PYBIND11_MAKE_OPAQUE(std::vector<RoadwaySectionTemplate>);
PYBIND11_MAKE_OPAQUE(std::vector<RoadwaySegmentData>);

void export_project_types(py::module_& m)
{
   // constants
   m.attr("ALL_GROUPS") = ALL_GROUPS;
   m.attr("ALL_GIRDERS") = ALL_GIRDERS;
   m.attr("ALL_SEGMENTS") = ALL_SEGMENTS;
   m.attr("ALL_SPANS") = ALL_SPANS;
   m.attr("ALL_PIERS") = ALL_PIERS;
   m.attr("ALL_STAGES") = ALL_STAGES;
   m.attr("ALL_DUCTS") = ALL_DUCTS;
   m.attr("INVALID_INDEX") = INVALID_INDEX;

   /////////////////////////////////////////////////////
   // keys
   /////////////////////////////////////////////////////
   py::class_<CGirderKey>(m, "GirderKey")
      .def(py::init<GroupIndexType, GirderIndexType>(), py::arg("group_index"), py::arg("girder_index"))
      .def(py::init<const CGirderKey&>())
      .def_readwrite("group_index", &CGirderKey::groupIndex)
      .def_readwrite("girder_index", &CGirderKey::girderIndex)
      .def(py::self == py::self)
      .def(py::self != py::self)
      .def(py::self < py::self)
      .def("__hash__", [](const CGirderKey& k) { return py::hash(py::make_tuple(k.groupIndex, k.girderIndex)); })
      .def("__repr__", [](const CGirderKey& k) { return py::str("GirderKey({}, {})").format(k.groupIndex, k.girderIndex); })
      ;

   py::class_<CSegmentKey, CGirderKey>(m, "SegmentKey")
      .def(py::init<GroupIndexType, GirderIndexType, SegmentIndexType>(), py::arg("group_index"), py::arg("girder_index"), py::arg("segment_index"))
      .def(py::init<const CSegmentKey&>())
      .def_readwrite("segment_index", &CSegmentKey::segmentIndex)
      .def(py::self == py::self)
      .def(py::self != py::self)
      .def(py::self < py::self)
      .def("__hash__", [](const CSegmentKey& k) { return py::hash(py::make_tuple(k.groupIndex, k.girderIndex, k.segmentIndex)); })
      .def("__repr__", [](const CSegmentKey& k) { return py::str("SegmentKey({}, {}, {})").format(k.groupIndex, k.girderIndex, k.segmentIndex); })
      ;

   py::class_<CSpanKey>(m, "SpanKey")
      .def(py::init<SpanIndexType, GirderIndexType>(), py::arg("span_index"), py::arg("girder_index"))
      .def(py::init<const CSpanKey&>())
      .def_readwrite("span_index", &CSpanKey::spanIndex)
      .def_readwrite("girder_index", &CSpanKey::girderIndex)
      .def(py::self == py::self)
      .def(py::self != py::self)
      .def(py::self < py::self)
      .def("__hash__", [](const CSpanKey& k) { return py::hash(py::make_tuple(k.spanIndex, k.girderIndex)); })
      .def("__repr__", [](const CSpanKey& k) { return py::str("SpanKey({}, {})").format(k.spanIndex, k.girderIndex); })
      ;

#pragma Reminder("WORKING HERE - need to flesh out pgsPointOfInterest")
   py::class_<pgsPointOfInterest>(m, "PointOfInterest")
      .def(py::init<const pgsPointOfInterest&>())
      .def(py::init<const CSegmentKey&, Float64, PoiAttributeType>(), py::arg("segment_key"), py::arg("distance_from_start"), py::arg("attributes") = 0)
      .def_property_readonly("segment_key", [](const pgsPointOfInterest& poi) { return poi.GetSegmentKey(); })
      .def_property_readonly("distance_from_start", &pgsPointOfInterest::GetDistFromStart)
      ;

   py::class_<MINMOMENTCAPDETAILS>(m, "MinimumMomentCapacityDetails")
      .def_readonly("mcr", &MINMOMENTCAPDETAILS::Mcr)
      .def_readonly("mu", &MINMOMENTCAPDETAILS::Mu)
      ;

   /////////////////////////////////////////////////////
   // project properties and environment
   /////////////////////////////////////////////////////
   py::class_<CPyProjectProperties>(m, "ProjectProperties")
      .def_property("bridge_name", &CPyProjectProperties::GetBridgeName, &CPyProjectProperties::SetBridgeName)
      .def_property("bridge_id", &CPyProjectProperties::GetBridgeID, &CPyProjectProperties::SetBridgeID)
      .def_property("job_number", &CPyProjectProperties::GetJobNumber, &CPyProjectProperties::SetJobNumber)
      .def_property("engineer", &CPyProjectProperties::GetEngineer, &CPyProjectProperties::SetEngineer)
      .def_property("company", &CPyProjectProperties::GetCompany, &CPyProjectProperties::SetCompany)
      .def_property("comments", &CPyProjectProperties::GetComments, &CPyProjectProperties::SetComments)
      ;

   py::native_enum<pgsTypes::ExposureCondition>(m, "ExposureCondition", "enum.Enum")
      .value("NORMAL", pgsTypes::ExposureCondition::Normal)
      .value("SEVERE", pgsTypes::ExposureCondition::Severe)
      .finalize();

   py::class_<CPyEnvironment>(m, "Environment")
      .def_property("exposure_condition", &CPyEnvironment::GetExposureCondition, &CPyEnvironment::SetExposureCondition)
      .def_property("relative_humidity", &CPyEnvironment::GetRelHumidity, &CPyEnvironment::SetRelHumidity)
      ;

   py::class_<CPyGraphManager>(m, "GraphManager")
      .def_property_readonly("count", &CPyGraphManager::GetGraphBuilderCount)
      .def_property_readonly("names", &CPyGraphManager::GetGraphNames)
      ;

   py::class_<CPyReportManager>(m, "ReportManager")
      .def_property_readonly("count", &CPyReportManager::GetReportBuilderCount)
      .def_property_readonly("names", &CPyReportManager::GetReportNames)
      ;

   /////////////////////////////////////////////////////
   // roadway
   /////////////////////////////////////////////////////
   py::class_<CompoundCurveData>(m, "HorzCurve")
      .def(py::init<>())
      .def_readwrite("pi_station", &CompoundCurveData::PIStation)
      .def_readwrite("radius", &CompoundCurveData::Radius)
      .def_readwrite("fwd_tangent", &CompoundCurveData::FwdTangent)
      .def_readwrite("is_fwd_tangent", &CompoundCurveData::bFwdTangent, "If True, fwd_tangent is the bearing of the forward tangent, otherwise it is a delta angle")
      .def_readwrite("entry_spiral", &CompoundCurveData::EntrySpiral)
      .def_readwrite("exit_spiral", &CompoundCurveData::ExitSpiral)
      ;
   py::bind_vector<std::vector<CompoundCurveData>>(m, "HorzCurveList");

   py::class_<AlignmentData2>(m, "Alignment")
      .def(py::init<>())
      .def_readwrite("name", &AlignmentData2::Name)
      .def_readwrite("direction", &AlignmentData2::Direction)
      .def_readwrite("ref_station", &AlignmentData2::RefStation)
      .def_readwrite("ref_point_x", &AlignmentData2::xRefPoint)
      .def_readwrite("ref_point_y", &AlignmentData2::yRefPoint)
      .def_readwrite("horz_curves", &AlignmentData2::CompoundCurves)
      ;

   py::class_<VertCurveData>(m, "VertCurve")
      .def(py::init<>())
      .def_readwrite("pvi_station", &VertCurveData::PVIStation)
      .def_readwrite("exit_grade", &VertCurveData::ExitGrade)
      .def_readwrite("l1", &VertCurveData::L1)
      .def_readwrite("l2", &VertCurveData::L2)
      ;
   py::bind_vector<std::vector<VertCurveData>>(m, "VertCurveList");

   py::class_<ProfileData2>(m, "Profile")
      .def(py::init<>())
      .def_readwrite("station", &ProfileData2::Station)
      .def_readwrite("elevation", &ProfileData2::Elevation)
      .def_readwrite("grade", &ProfileData2::Grade)
      .def_readwrite("vert_curves", &ProfileData2::VertCurves)
      ;

   py::class_<RoadwaySegmentData>(m, "TemplateSegment")
      .def(py::init<>())
      .def_readwrite("length", &RoadwaySegmentData::Length)
      .def_readwrite("slope", &RoadwaySegmentData::Slope)
      ;
   py::bind_vector<std::vector<RoadwaySegmentData>>(m, "TemplateSegmentList");

   py::class_<RoadwaySectionTemplate>(m, "SectionTemplate")
      .def(py::init<>())
      .def_readwrite("station", &RoadwaySectionTemplate::Station)
      .def_readwrite("left_slope", &RoadwaySectionTemplate::LeftSlope)
      .def_readwrite("right_slope", &RoadwaySectionTemplate::RightSlope)
      .def_readwrite("segments", &RoadwaySectionTemplate::SegmentDataVec, "Interior slope segments; only used when there are more than 2 segments per section")
      ;
   py::bind_vector<std::vector<RoadwaySectionTemplate>>(m, "SectionTemplateList");

   py::class_<RoadwaySectionData>(m, "RoadwaySections")
      .def(py::init<>())
      .def_readwrite("segments_per_section", &RoadwaySectionData::NumberOfSegmentsPerSection)
      .def_readwrite("alignment_point_index", &RoadwaySectionData::AlignmentPointIdx)
      .def_readwrite("profile_grade_point_index", &RoadwaySectionData::ProfileGradePointIdx)
      .def_readwrite("templates", &RoadwaySectionData::RoadwaySectionTemplates)
      ;

   py::class_<CPyRoadway>(m, "Roadway")
      .def_property("alignment", &CPyRoadway::GetAlignmentData, &CPyRoadway::SetAlignmentData)
      .def_property("profile", &CPyRoadway::GetProfileData, &CPyRoadway::SetProfileData)
      .def_property("roadway_sections", &CPyRoadway::GetRoadwaySectionData, &CPyRoadway::SetRoadwaySectionData)
      ;

   /////////////////////////////////////////////////////
   // project criteria and settings
   /////////////////////////////////////////////////////
   py::native_enum<ILoadModifiers::Level>(m, "LoadModifierLevel", "enum.Enum")
      .value("LOW", ILoadModifiers::Level::Low)
      .value("NORMAL", ILoadModifiers::Level::Normal)
      .value("HIGH", ILoadModifiers::Level::High)
      .finalize();

   py::class_<CPyLoadModifiers>(m, "LoadModifiers")
      .def("set_ductility_modifier", &CPyLoadModifiers::SetDuctilityModifier, py::arg("level"), py::arg("factor"))
      .def_property_readonly("ductility_level", &CPyLoadModifiers::GetDuctilityLevel)
      .def_property_readonly("ductility_factor", &CPyLoadModifiers::GetDuctilityFactor)
      .def("set_importance_modifier", &CPyLoadModifiers::SetImportanceModifier, py::arg("level"), py::arg("factor"))
      .def_property_readonly("importance_level", &CPyLoadModifiers::GetImportanceLevel)
      .def_property_readonly("importance_factor", &CPyLoadModifiers::GetImportanceFactor)
      .def("set_redundancy_modifier", &CPyLoadModifiers::SetRedundancyModifier, py::arg("level"), py::arg("factor"))
      .def_property_readonly("redundancy_level", &CPyLoadModifiers::GetRedundancyLevel)
      .def_property_readonly("redundancy_factor", &CPyLoadModifiers::GetRedundancyFactor)
      ;

   py::class_<CPyLimits>(m, "Limits")
      .def("get_max_slab_fc", &CPyLimits::GetMaxSlabFc, py::arg("concrete_type"))
      .def("get_max_segment_fci", &CPyLimits::GetMaxSegmentFci, py::arg("concrete_type"))
      .def("get_max_segment_fc", &CPyLimits::GetMaxSegmentFc, py::arg("concrete_type"))
      .def("get_max_closure_fci", &CPyLimits::GetMaxClosureFci, py::arg("concrete_type"))
      .def("get_max_closure_fc", &CPyLimits::GetMaxClosureFc, py::arg("concrete_type"))
      .def("get_max_concrete_unit_weight", &CPyLimits::GetMaxConcreteUnitWeight, py::arg("concrete_type"))
      .def("get_max_concrete_aggregate_size", &CPyLimits::GetMaxConcreteAggSize, py::arg("concrete_type"))
      ;

   py::class_<CPyEffectiveFlangeWidth>(m, "EffectiveFlangeWidth")
      .def_property("ignore_limits", &CPyEffectiveFlangeWidth::GetIgnoreEffectiveFlangeWidthLimits, &CPyEffectiveFlangeWidth::SetIgnoreEffectiveFlangeWidthLimits)
      ;

   py::class_<CPyLossParameters>(m, "LossParameters")
      .def_property_readonly("loss_method", &CPyLossParameters::GetLossMethod)
      .def_property_readonly("time_dependent_model", &CPyLossParameters::GetTimeDependentModel)
      .def_property("ignore_creep_effects", &CPyLossParameters::GetIgnoreCreepEffects, &CPyLossParameters::SetIgnoreCreepEffects)
      .def_property("ignore_shrinkage_effects", &CPyLossParameters::GetIgnoreShrinkageEffects, &CPyLossParameters::SetIgnoreShrinkageEffects)
      .def_property("ignore_relaxation_effects", &CPyLossParameters::GetIgnoreRelaxationEffects, &CPyLossParameters::SetIgnoreRelaxationEffects)
      .def("set_ignore_time_dependent_effects", &CPyLossParameters::SetIgnoreTimeDependentEffects, py::arg("creep"), py::arg("shrinkage"), py::arg("relaxation"))
      .def_property("tendon_post_tension_parameters",
         [](const CPyLossParameters& self)
         {
            Float64 Dset, wobble, friction;
            self.GetTendonPostTensionParameters(&Dset, &wobble, &friction);
            return py::make_tuple(Dset, wobble, friction);
         },
         [](CPyLossParameters& self, std::tuple<Float64, Float64, Float64> p) { self.SetTendonPostTensionParameters(std::get<0>(p), std::get<1>(p), std::get<2>(p)); },
         "(anchor_set, wobble, friction)")
      .def_property("temporary_strand_post_tension_parameters",
         [](const CPyLossParameters& self)
         {
            Float64 Dset, wobble, friction;
            self.GetTemporaryStrandPostTensionParameters(&Dset, &wobble, &friction);
            return py::make_tuple(Dset, wobble, friction);
         },
         [](CPyLossParameters& self, std::tuple<Float64, Float64, Float64> p) { self.SetTemporaryStrandPostTensionParameters(std::get<0>(p), std::get<1>(p), std::get<2>(p)); },
         "(anchor_set, wobble, friction)")
      .def_property("use_general_lump_sum_losses", &CPyLossParameters::GetUseGeneralLumpSumLosses, &CPyLossParameters::SetUseGeneralLumpSumLosses)
      .def_property("before_transfer_losses", &CPyLossParameters::GetBeforeXferLosses, &CPyLossParameters::SetBeforeXferLosses)
      .def_property("after_transfer_losses", &CPyLossParameters::GetAfterXferLosses, &CPyLossParameters::SetAfterXferLosses)
      .def_property("lifting_losses", &CPyLossParameters::GetLiftingLosses, &CPyLossParameters::SetLiftingLosses)
      .def_property("shipping_losses", &CPyLossParameters::GetShippingLosses, &CPyLossParameters::SetShippingLosses)
      .def_property("before_temp_strand_removal_losses", &CPyLossParameters::GetBeforeTempStrandRemovalLosses, &CPyLossParameters::SetBeforeTempStrandRemovalLosses)
      .def_property("after_temp_strand_removal_losses", &CPyLossParameters::GetAfterTempStrandRemovalLosses, &CPyLossParameters::SetAfterTempStrandRemovalLosses)
      .def_property("after_deck_placement_losses", &CPyLossParameters::GetAfterDeckPlacementLosses, &CPyLossParameters::SetAfterDeckPlacementLosses)
      .def_property("after_sidl_losses", &CPyLossParameters::GetAfterSIDLLosses, &CPyLossParameters::SetAfterSIDLLosses)
      .def_property("final_losses", &CPyLossParameters::GetFinalLosses, &CPyLossParameters::SetFinalLosses)
      ;

   py::class_<CPyMomentCapacity>(m, "MomentCapacity")
      .def("get_min_moment_capacity_details",
         [](CPyMomentCapacity& self, IntervalIndexType intervalIdx, const pgsPointOfInterest& poi, bool bPositiveMoment)
         {
            return self.GetMinMomentCapacityDetails(intervalIdx, poi, bPositiveMoment); // returned by copy
         },
         py::arg("interval_index"), py::arg("poi"), py::arg("positive_moment"))
      ;

   /////////////////////////////////////////////////////
   // the application object
   /////////////////////////////////////////////////////
   py::class_<CPyEdit, std::shared_ptr<CPyEdit>>(m, "Edit", "Several changes as one step in the Undo list. See PGSuper.edit.")
      .def("__enter__", &CPyEdit::Enter)
      .def("__exit__", &CPyEdit::Exit)
      ;

   py::class_<Scripting::StatusItem>(m, "StatusItem", "An item of the Status Center, as it was when PGSuper.status was read.")
      .def_property_readonly("severity", &Scripting::StatusItem::GetSeverity, "\"Error\", \"Warning\" or \"Info\"")
      .def_property_readonly("rule", &Scripting::StatusItem::GetRule, "Doesn't change when the message does, so compare this")
      .def_property_readonly("message", &Scripting::StatusItem::GetMessage)
      .def_property_readonly("location", &Scripting::StatusItem::GetLocation, "A dict with \"part\" and the IDs of the input, or empty")
      .def_property_readonly("resolutions", &Scripting::StatusItem::GetResolutions, "A list of dicts with \"id\", \"title\", \"explanation\" and \"inputs\"")
      .def_property_readonly("can_remove", &Scripting::StatusItem::CanRemove)
      .def("resolve", &Scripting::StatusItem::Resolve, py::arg("resolution_id"), py::arg("values") = py::dict(),
         "Applies a resolution as one step in the Undo list. values has the inputs of the resolution by name.")
      .def("remove", &Scripting::StatusItem::Remove, "Removes information or a warning. An error stays until its cause is corrected.")
      ;

   py::class_<CPyPGSuper>(m, "PGSuper")
      .def("edit", &CPyPGSuper::Edit, py::arg("name"), "For a with statement: makes the changes in the block one step in the Undo list.")
      .def_property_readonly("status", &CPyPGSuper::Status, "The items of the Status Center, as a new list of StatusItem")

      .def_property_readonly("version_string", &CPyPGSuper::GetVersionString)
      .def_property_readonly("version_string_with_build_number", &CPyPGSuper::GetVersionStringWithBuildNumber)
      .def_property_readonly("version", &CPyPGSuper::GetVersion)
      .def_property_readonly("version_with_build_number", &CPyPGSuper::GetVersionWithBuildNumber)

      .def_property_readonly("properties", &CPyPGSuper::Properties)
      .def_property_readonly("environment", &CPyPGSuper::Environment)
      .def_property_readonly("roadway", &CPyPGSuper::Roadway)
      .def_property_readonly("views", &CPyPGSuper::Views)
      .def_property_readonly("graphs", &CPyPGSuper::Graphs)
      .def_property_readonly("reports", &CPyPGSuper::Reports)
      .def_property_readonly("load_modifiers", &CPyPGSuper::LoadModifiers)
      .def_property_readonly("limits", &CPyPGSuper::Limits)
      .def_property_readonly("effective_flange_width", &CPyPGSuper::EffectiveFlangeWidth)
      .def_property_readonly("loss_parameters", &CPyPGSuper::LossParameters)

      .def_property_readonly("bridge", &CPyPGSuper::Bridge)
      .def_property_readonly("points_of_interest", &CPyPGSuper::PointOfInterest)

      .def_property_readonly("moment_capacity", &CPyPGSuper::MomentCapacity)

      .def_property_readonly("intervals", &CPyPGSuper::Intervals)
      .def_property_readonly("strand_geometry", &CPyPGSuper::StrandGeometry)
      .def_property_readonly("section_properties", &CPyPGSuper::SectionProperties)
      .def_property_readonly("tendon_geometry", &CPyPGSuper::TendonGeometry)
      .def_property_readonly("product_forces", &CPyPGSuper::ProductForces)
      .def_property_readonly("combined_forces", &CPyPGSuper::CombinedForces)
      .def_property_readonly("limit_state_forces", &CPyPGSuper::LimitStateForces)
      ;
}
