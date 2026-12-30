#include "stdafx.h"
#include "PyAnalysis.h"

// Intervals, strand and tendon geometry, stress points, and analysis results.
//
// Interval indices are plain integers; pgsuper.intervals finds the ones you need. Intervals that don't
// occur in the project (no deck, for example) are None.
//
// Points are wbfl.geometry.Point2d and shears are wbfl.system.SectionValue (the shear just left and just
// right of the point of interest). Values are in PGSuper's internal (SI) units.

namespace
{
   py::object interval_or_none(IntervalIndexType interval)
   {
      return interval == INVALID_INDEX ? py::object(py::none()) : py::object(py::int_(interval));
   }

}

void export_analysis_types(py::module_& m)
{
   //
   // Enums
   //
   py::native_enum<pgsTypes::IntervalTimeType>(m, "IntervalTime", "enum.Enum", "A time within an interval.")
      .value("START", pgsTypes::Start)
      .value("MIDDLE", pgsTypes::Middle)
      .value("END", pgsTypes::End)
      .finalize();

   py::native_enum<pgsTypes::StrandType>(m, "StrandType", "enum.Enum")
      .value("STRAIGHT", pgsTypes::Straight)
      .value("HARPED", pgsTypes::Harped)
      .value("TEMPORARY", pgsTypes::Temporary)
      .value("PERMANENT", pgsTypes::Permanent, "Straight and harped strands together")
      .finalize();

   py::native_enum<pgsTypes::ProductForceType>(m, "ProductForceType", "enum.Enum", "A load case: a load whose effects are analyzed by itself.")
      .value("GIRDER", pgsTypes::pftGirder)
      .value("CONSTRUCTION", pgsTypes::pftConstruction)
      .value("SLAB", pgsTypes::pftSlab)
      .value("SLAB_PAD", pgsTypes::pftSlabPad)
      .value("SLAB_PANEL", pgsTypes::pftSlabPanel)
      .value("DIAPHRAGM", pgsTypes::pftDiaphragm)
      .value("OVERLAY", pgsTypes::pftOverlay)
      .value("SIDEWALK", pgsTypes::pftSidewalk)
      .value("TRAFFIC_BARRIER", pgsTypes::pftTrafficBarrier)
      .value("USER_DC", pgsTypes::pftUserDC)
      .value("USER_DW", pgsTypes::pftUserDW)
      .value("USER_LLIM", pgsTypes::pftUserLLIM)
      .value("SHEAR_KEY", pgsTypes::pftShearKey)
      .value("LONGITUDINAL_JOINT", pgsTypes::pftLongitudinalJoint)
      .value("PRETENSION", pgsTypes::pftPretension)
      .value("POST_TENSIONING", pgsTypes::pftPostTensioning)
      .value("SECONDARY_EFFECTS", pgsTypes::pftSecondaryEffects)
      .value("CREEP", pgsTypes::pftCreep)
      .value("SHRINKAGE", pgsTypes::pftShrinkage)
      .value("RELAXATION", pgsTypes::pftRelaxation)
      .value("OVERLAY_RATING", pgsTypes::pftOverlayRating)
      .finalize();

   py::native_enum<LoadingCombinationType>(m, "LoadCombination", "enum.Enum", "A combination of load cases, such as all DC loads.")
      .value("DC", lcDC)
      .value("DW", lcDW, "All DW")
      .value("DW_RATING", lcDWRating, "DW for load rating")
      .value("DW_PERMANENT", lcDWp, "DW from permanent loads only")
      .value("DW_FUTURE", lcDWf, "DW from future loads only")
      .value("CR", lcCR, "Creep")
      .value("SH", lcSH, "Shrinkage")
      .value("RE", lcRE, "Relaxation")
      .value("PS", lcPS, "Secondary effects of post-tensioning")
      .finalize();

   py::native_enum<pgsTypes::BridgeAnalysisType>(m, "BridgeAnalysisType", "enum.Enum")
      .value("SIMPLE_SPAN", pgsTypes::SimpleSpan)
      .value("CONTINUOUS_SPAN", pgsTypes::ContinuousSpan)
      .value("MIN_SIMPLE_CONTINUOUS_ENVELOPE", pgsTypes::MinSimpleContinuousEnvelope)
      .value("MAX_SIMPLE_CONTINUOUS_ENVELOPE", pgsTypes::MaxSimpleContinuousEnvelope)
      .finalize();

   py::native_enum<pgsTypes::OptimizationType>(m, "Optimization", "enum.Enum")
      .value("MINIMIZE", pgsTypes::Minimize)
      .value("MAXIMIZE", pgsTypes::Maximize)
      .finalize();

   py::native_enum<pgsTypes::LiveLoadType>(m, "LiveLoadType", "enum.Enum")
      .value("DESIGN", pgsTypes::lltDesign)
      .value("PERMIT", pgsTypes::lltPermit, "Permit live load for design (Strength II)")
      .value("FATIGUE", pgsTypes::lltFatigue)
      .value("PEDESTRIAN", pgsTypes::lltPedestrian)
      .value("LEGAL_RATING_ROUTINE", pgsTypes::lltLegalRating_Routine)
      .value("LEGAL_RATING_SPECIAL", pgsTypes::lltLegalRating_Special)
      .value("LEGAL_RATING_EMERGENCY", pgsTypes::lltLegalRating_Emergency)
      .value("PERMIT_RATING_ROUTINE", pgsTypes::lltPermitRating_Routine)
      .value("PERMIT_RATING_SPECIAL", pgsTypes::lltPermitRating_Special)
      .finalize();

   py::native_enum<pgsTypes::LimitState>(m, "LimitState", "enum.Enum")
      .value("SERVICE_I", pgsTypes::ServiceI)
      .value("SERVICE_IA", pgsTypes::ServiceIA)
      .value("SERVICE_III", pgsTypes::ServiceIII)
      .value("STRENGTH_I", pgsTypes::StrengthI)
      .value("STRENGTH_II", pgsTypes::StrengthII)
      .value("FATIGUE_I", pgsTypes::FatigueI)
      .value("STRENGTH_I_INVENTORY", pgsTypes::StrengthI_Inventory)
      .value("STRENGTH_I_OPERATING", pgsTypes::StrengthI_Operating)
      .value("SERVICE_III_INVENTORY", pgsTypes::ServiceIII_Inventory)
      .value("SERVICE_III_OPERATING", pgsTypes::ServiceIII_Operating)
      .value("STRENGTH_I_LEGAL_ROUTINE", pgsTypes::StrengthI_LegalRoutine)
      .value("STRENGTH_I_LEGAL_SPECIAL", pgsTypes::StrengthI_LegalSpecial)
      .value("SERVICE_III_LEGAL_ROUTINE", pgsTypes::ServiceIII_LegalRoutine)
      .value("SERVICE_III_LEGAL_SPECIAL", pgsTypes::ServiceIII_LegalSpecial)
      .value("STRENGTH_II_PERMIT_ROUTINE", pgsTypes::StrengthII_PermitRoutine)
      .value("SERVICE_I_PERMIT_ROUTINE", pgsTypes::ServiceI_PermitRoutine)
      .value("SERVICE_III_PERMIT_ROUTINE", pgsTypes::ServiceIII_PermitRoutine)
      .value("STRENGTH_II_PERMIT_SPECIAL", pgsTypes::StrengthII_PermitSpecial)
      .value("SERVICE_I_PERMIT_SPECIAL", pgsTypes::ServiceI_PermitSpecial)
      .value("SERVICE_III_PERMIT_SPECIAL", pgsTypes::ServiceIII_PermitSpecial)
      .value("STRENGTH_I_LEGAL_EMERGENCY", pgsTypes::StrengthI_LegalEmergency)
      .value("SERVICE_III_LEGAL_EMERGENCY", pgsTypes::ServiceIII_LegalEmergency)
      .finalize();

   //
   // Intervals
   //
   py::class_<CPyIntervals>(m, "Intervals",
      "The project's analysis intervals. Methods return interval indices, or None if the interval doesn't occur.")
      .def_property_readonly("count", [](const CPyIntervals& s) { return s.Get()->GetIntervalCount(); })
      .def("description", [](const CPyIntervals& s, IntervalIndexType interval) { return s.Get()->GetDescription(interval); }, py::arg("interval"))
      .def("duration", [](const CPyIntervals& s, IntervalIndexType interval) { return s.Get()->GetDuration(interval); }, py::arg("interval"), "In days.")
      .def("time", [](const CPyIntervals& s, IntervalIndexType interval, pgsTypes::IntervalTimeType time) { return s.Get()->GetTime(interval, time); },
         py::arg("interval"), py::arg("time") = pgsTypes::Middle, "Time from the start of the project, in days.")

      // segment events
      .def("stress_strand_interval", [](const CPyIntervals& s, const CSegmentKey& k) { return interval_or_none(s.Get()->GetStressStrandInterval(k)); }, py::arg("segment_key"))
      .def("prestress_release_interval", [](const CPyIntervals& s, const CSegmentKey& k) { return interval_or_none(s.Get()->GetPrestressReleaseInterval(k)); }, py::arg("segment_key"))
      .def("lift_segment_interval", [](const CPyIntervals& s, const CSegmentKey& k) { return interval_or_none(s.Get()->GetLiftSegmentInterval(k)); }, py::arg("segment_key"))
      .def("storage_interval", [](const CPyIntervals& s, const CSegmentKey& k) { return interval_or_none(s.Get()->GetStorageInterval(k)); }, py::arg("segment_key"))
      .def("haul_segment_interval", [](const CPyIntervals& s, const CSegmentKey& k) { return interval_or_none(s.Get()->GetHaulSegmentInterval(k)); }, py::arg("segment_key"))
      .def("erect_segment_interval", [](const CPyIntervals& s, const CSegmentKey& k) { return interval_or_none(s.Get()->GetErectSegmentInterval(k)); }, py::arg("segment_key"))
      .def("stress_segment_tendon_interval", [](const CPyIntervals& s, const CSegmentKey& k) { return interval_or_none(s.Get()->GetStressSegmentTendonInterval(k)); }, py::arg("segment_key"))
      .def("stress_girder_tendon_interval", [](const CPyIntervals& s, const CGirderKey& k, DuctIndexType duct) { return interval_or_none(s.Get()->GetStressGirderTendonInterval(k, duct)); },
         py::arg("girder_key"), py::arg("duct"))

      // bridge events
      .def_property_readonly("cast_intermediate_diaphragms_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetCastIntermediateDiaphragmsInterval()); })
      .def_property_readonly("first_cast_deck_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetFirstCastDeckInterval()); })
      .def_property_readonly("last_cast_deck_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetLastCastDeckInterval()); })
      .def_property_readonly("first_composite_deck_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetFirstCompositeDeckInterval()); })
      .def_property_readonly("last_composite_deck_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetLastCompositeDeckInterval()); })
      .def_property_readonly("construction_load_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetConstructionLoadInterval()); })
      .def_property_readonly("install_railing_system_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetInstallRailingSystemInterval()); })
      .def_property_readonly("overlay_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetOverlayInterval()); })
      .def_property_readonly("noncomposite_user_load_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetNoncompositeUserLoadInterval()); })
      .def_property_readonly("composite_user_load_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetCompositeUserLoadInterval()); })
      .def_property_readonly("last_noncomposite_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetLastNoncompositeInterval()); })
      .def_property_readonly("last_composite_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetLastCompositeInterval()); })
      .def_property_readonly("live_load_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetLiveLoadInterval()); })
      .def_property_readonly("load_rating_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetLoadRatingInterval()); })
      .def_property_readonly("geometry_control_interval", [](const CPyIntervals& s) { return interval_or_none(s.Get()->GetGeometryControlInterval()); })
      ;

   //
   // Strand geometry, stress points and tendons: wbfl.geometry.Point2d
   //
   py::class_<CPyStrandGeometry>(m, "StrandGeometry",
      "Prestressing strands. Eccentricities are positive below the centroid of the section; strand CGs are in girder\n"
      "section coordinates (origin at the top center of the girder).")
      .def("strand_count", [](const CPyStrandGeometry& s, const CSegmentKey& k, pgsTypes::StrandType strand_type) { return s.Get()->GetStrandCount(k, strand_type); },
         py::arg("segment_key"), py::arg("strand_type"))
      .def("strand_cg", [](const CPyStrandGeometry& s, IntervalIndexType interval, const pgsPointOfInterest& poi, std::optional<pgsTypes::StrandType> strand_type, bool include_temporary)
         {
            return strand_type ? s.Get()->GetStrandCG(interval, poi, *strand_type) : s.Get()->GetStrandCG(interval, poi, include_temporary);
         }, py::arg("interval"), py::arg("poi"), py::arg("strand_type") = py::none(), py::arg("include_temporary") = true,
         "The centroid of the strands of strand_type, or of all strands (with or without temporary strands).")
      .def("eccentricity", [](const CPyStrandGeometry& s, IntervalIndexType interval, const pgsPointOfInterest& poi, std::optional<pgsTypes::StrandType> strand_type,
                              bool include_temporary, std::optional<pgsTypes::SectionPropertyType> section)
         {
            auto strands = s.Get();
            if (section)
               return strand_type ? strands->GetEccentricity(*section, interval, poi, *strand_type) : strands->GetEccentricity(*section, interval, poi, include_temporary);
            else
               return strand_type ? strands->GetEccentricity(interval, poi, *strand_type) : strands->GetEccentricity(interval, poi, include_temporary);
         }, py::arg("interval"), py::arg("poi"), py::arg("strand_type") = py::none(), py::arg("include_temporary") = true, py::arg("section") = py::none(),
         "Eccentricity (x, y) of the strands of strand_type, or of all strands, from the centroid of the section in interval.\n"
         "section is the section property type to measure from (default: the project's section property mode).")
      ;

   py::class_<CPySectionProperties>(m, "SectionProperties", "Section properties.")
      .def("stress_points", [](const CPySectionProperties& s, IntervalIndexType interval, const pgsPointOfInterest& poi, pgsTypes::StressLocation location)
         {
            return s.Get()->GetStressPoints(interval, poi, location);
         }, py::arg("interval"), py::arg("poi"), py::arg("location"), "The points where stresses at location are computed, as a list of Point2d.")
      ;

   py::class_<CPyTendonGeometry>(m, "TendonGeometry",
      "Post-tensioning tendons: girder tendons (PGSplice) and segment tendons. Eccentricities are positive below the centroid of the section.")
      .def("girder_duct_count", [](const CPyTendonGeometry& s, const CGirderKey& k) { return s.GirderTendons()->GetDuctCount(k); }, py::arg("girder_key"))
      .def("girder_tendon_eccentricity", [](const CPyTendonGeometry& s, IntervalIndexType interval, const pgsPointOfInterest& poi, DuctIndexType duct,
                                            std::optional<pgsTypes::SectionPropertyType> section)
         {
            return section ? s.GirderTendons()->GetGirderTendonEccentricity(*section, interval, poi, duct) : s.GirderTendons()->GetGirderTendonEccentricity(interval, poi, duct);
         }, py::arg("interval"), py::arg("poi"), py::arg("duct"), py::arg("section") = py::none())
      .def("segment_duct_count", [](const CPyTendonGeometry& s, const CSegmentKey& k) { return s.SegmentTendons()->GetDuctCount(k); }, py::arg("segment_key"))
      .def("segment_tendon_eccentricity", [](const CPyTendonGeometry& s, IntervalIndexType interval, const pgsPointOfInterest& poi, DuctIndexType duct,
                                             std::optional<pgsTypes::SectionPropertyType> section)
         {
            return section ? s.SegmentTendons()->GetSegmentTendonEccentricity(*section, interval, poi, duct) : s.SegmentTendons()->GetSegmentTendonEccentricity(interval, poi, duct);
         }, py::arg("interval"), py::arg("poi"), py::arg("duct"), py::arg("section") = py::none())
      ;

   //
   // Analysis results: shears are wbfl.system.SectionValue
   //
   py::class_<CPyProductForces>(m, "ProductForces", "Results for individual load cases (ProductForceType) and live loads.")
      .def("bridge_analysis_type", [](const CPyProductForces& s, pgsTypes::OptimizationType optimization, std::optional<pgsTypes::AnalysisType> analysis_type)
         {
            return analysis_type ? s.Get()->GetBridgeAnalysisType(*analysis_type, optimization) : s.Get()->GetBridgeAnalysisType(optimization);
         }, py::arg("optimization"), py::arg("analysis_type") = py::none(),
         "The BridgeAnalysisType that gives the minimum or maximum results for analysis_type (default: the project's analysis type).")
      .def("axial", [](const CPyProductForces& s, IntervalIndexType interval, pgsTypes::ProductForceType load, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat, ResultsType results)
         {
            return s.Get()->GetAxial(interval, load, poi, bat, results);
         }, py::arg("interval"), py::arg("load"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("results_type") = rtCumulative)
      .def("shear", [](const CPyProductForces& s, IntervalIndexType interval, pgsTypes::ProductForceType load, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat, ResultsType results)
         {
            return s.Get()->GetShear(interval, load, poi, bat, results);
         }, py::arg("interval"), py::arg("load"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("results_type") = rtCumulative,
         "A SectionValue: the shear just left and just right of poi.")
      .def("moment", [](const CPyProductForces& s, IntervalIndexType interval, pgsTypes::ProductForceType load, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat, ResultsType results)
         {
            return s.Get()->GetMoment(interval, load, poi, bat, results);
         }, py::arg("interval"), py::arg("load"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("results_type") = rtCumulative)
      .def("deflection", [](const CPyProductForces& s, IntervalIndexType interval, pgsTypes::ProductForceType load, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat, ResultsType results,
                            bool include_elevation_adjustment, bool include_precamber, bool include_pre_erection_unrecoverable)
         {
            return s.Get()->GetDeflection(interval, load, poi, bat, results, include_elevation_adjustment, include_precamber, include_pre_erection_unrecoverable);
         }, py::arg("interval"), py::arg("load"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("results_type") = rtCumulative,
         py::arg("include_elevation_adjustment") = false, py::arg("include_precamber") = false, py::arg("include_pre_erection_unrecoverable") = true)
      .def("rotation", [](const CPyProductForces& s, IntervalIndexType interval, pgsTypes::ProductForceType load, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat, ResultsType results,
                          bool include_slope_adjustment, bool include_precamber, bool include_pre_erection_unrecoverable)
         {
            return s.Get()->GetRotation(interval, load, poi, bat, results, include_slope_adjustment, include_precamber, include_pre_erection_unrecoverable);
         }, py::arg("interval"), py::arg("load"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("results_type") = rtCumulative,
         py::arg("include_slope_adjustment") = false, py::arg("include_precamber") = false, py::arg("include_pre_erection_unrecoverable") = true)
      .def("stress", [](const CPyProductForces& s, IntervalIndexType interval, pgsTypes::ProductForceType load, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat, ResultsType results,
                        pgsTypes::StressLocation top, pgsTypes::StressLocation bottom)
         {
            Float64 fTop, fBot;
            s.Get()->GetStress(interval, load, poi, bat, results, top, bottom, &fTop, &fBot);
            return std::make_pair(fTop, fBot);
         }, py::arg("interval"), py::arg("load"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("results_type") = rtCumulative,
         py::arg("top") = pgsTypes::TopGirder, py::arg("bottom") = pgsTypes::BottomGirder, "Returns (stress at top, stress at bottom).")
      .def("live_load_shear", [](const CPyProductForces& s, IntervalIndexType interval, pgsTypes::LiveLoadType live_load, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat,
                                 bool include_impact, bool include_lldf)
         {
            WBFL::System::SectionValue vMin, vMax;
            s.Get()->GetLiveLoadShear(interval, live_load, poi, bat, include_impact, include_lldf, &vMin, &vMax);
            return std::make_pair(vMin, vMax);
         }, py::arg("interval"), py::arg("live_load"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("include_impact") = true, py::arg("include_lldf") = true,
         "Returns the live load shear envelope (min, max), each a SectionValue.")
      .def("live_load_moment", [](const CPyProductForces& s, IntervalIndexType interval, pgsTypes::LiveLoadType live_load, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat,
                                  bool include_impact, bool include_lldf)
         {
            Float64 mMin, mMax;
            s.Get()->GetLiveLoadMoment(interval, live_load, poi, bat, include_impact, include_lldf, &mMin, &mMax);
            return std::make_pair(mMin, mMax);
         }, py::arg("interval"), py::arg("live_load"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("include_impact") = true, py::arg("include_lldf") = true,
         "Returns the live load moment envelope (min, max).")
      ;

   py::class_<CPyCombinedForces>(m, "CombinedForces", "Results for combinations of load cases (LoadCombination), such as all DC loads.")
      .def("axial", [](const CPyCombinedForces& s, IntervalIndexType interval, LoadingCombinationType combination, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat, ResultsType results)
         {
            return s.Get()->GetAxial(interval, combination, poi, bat, results);
         }, py::arg("interval"), py::arg("combination"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("results_type") = rtCumulative)
      .def("shear", [](const CPyCombinedForces& s, IntervalIndexType interval, LoadingCombinationType combination, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat, ResultsType results)
         {
            return s.Get()->GetShear(interval, combination, poi, bat, results);
         }, py::arg("interval"), py::arg("combination"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("results_type") = rtCumulative, "A SectionValue.")
      .def("moment", [](const CPyCombinedForces& s, IntervalIndexType interval, LoadingCombinationType combination, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat, ResultsType results)
         {
            return s.Get()->GetMoment(interval, combination, poi, bat, results);
         }, py::arg("interval"), py::arg("combination"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("results_type") = rtCumulative)
      .def("deflection", [](const CPyCombinedForces& s, IntervalIndexType interval, LoadingCombinationType combination, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat, ResultsType results,
                            bool include_elevation_adjustment, bool include_precamber, bool include_pre_erection_unrecoverable)
         {
            return s.Get()->GetDeflection(interval, combination, poi, bat, results, include_elevation_adjustment, include_precamber, include_pre_erection_unrecoverable);
         }, py::arg("interval"), py::arg("combination"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("results_type") = rtCumulative,
         py::arg("include_elevation_adjustment") = false, py::arg("include_precamber") = false, py::arg("include_pre_erection_unrecoverable") = true)
      .def("stress", [](const CPyCombinedForces& s, IntervalIndexType interval, LoadingCombinationType combination, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat, ResultsType results,
                        pgsTypes::StressLocation top, pgsTypes::StressLocation bottom)
         {
            Float64 fTop, fBot;
            s.Get()->GetStress(interval, combination, poi, bat, results, top, bottom, &fTop, &fBot);
            return std::make_pair(fTop, fBot);
         }, py::arg("interval"), py::arg("combination"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("results_type") = rtCumulative,
         py::arg("top") = pgsTypes::TopGirder, py::arg("bottom") = pgsTypes::BottomGirder, "Returns (stress at top, stress at bottom).")
      .def("live_load_moment", [](const CPyCombinedForces& s, IntervalIndexType interval, pgsTypes::LiveLoadType live_load, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat)
         {
            Float64 mMin, mMax;
            s.Get()->GetCombinedLiveLoadMoment(interval, live_load, poi, bat, &mMin, &mMax);
            return std::make_pair(mMin, mMax);
         }, py::arg("interval"), py::arg("live_load"), py::arg("poi"), py::arg("bridge_analysis_type"), "Returns (min, max).")
      ;

   py::class_<CPyLimitStateForces>(m, "LimitStateForces", "Factored results for a limit state. Each method returns (min, max).")
      .def("axial", [](const CPyLimitStateForces& s, IntervalIndexType interval, pgsTypes::LimitState limit_state, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat)
         {
            Float64 min, max;
            s.Get()->GetAxial(interval, limit_state, poi, bat, &min, &max);
            return std::make_pair(min, max);
         }, py::arg("interval"), py::arg("limit_state"), py::arg("poi"), py::arg("bridge_analysis_type"))
      .def("shear", [](const CPyLimitStateForces& s, IntervalIndexType interval, pgsTypes::LimitState limit_state, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat)
         {
            WBFL::System::SectionValue min, max;
            s.Get()->GetShear(interval, limit_state, poi, bat, &min, &max);
            return std::make_pair(min, max);
         }, py::arg("interval"), py::arg("limit_state"), py::arg("poi"), py::arg("bridge_analysis_type"), "Returns (min, max), each a SectionValue.")
      .def("moment", [](const CPyLimitStateForces& s, IntervalIndexType interval, pgsTypes::LimitState limit_state, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat)
         {
            Float64 min, max;
            s.Get()->GetMoment(interval, limit_state, poi, bat, &min, &max);
            return std::make_pair(min, max);
         }, py::arg("interval"), py::arg("limit_state"), py::arg("poi"), py::arg("bridge_analysis_type"))
      .def("stress", [](const CPyLimitStateForces& s, IntervalIndexType interval, pgsTypes::LimitState limit_state, const pgsPointOfInterest& poi, pgsTypes::BridgeAnalysisType bat,
                        bool include_prestress, pgsTypes::StressLocation location)
         {
            Float64 min, max;
            s.Get()->GetStress(interval, limit_state, poi, bat, include_prestress, location, &min, &max);
            return std::make_pair(min, max);
         }, py::arg("interval"), py::arg("limit_state"), py::arg("poi"), py::arg("bridge_analysis_type"), py::arg("include_prestress"), py::arg("location"))
      .def("is_strength_ii_applicable", [](const CPyLimitStateForces& s, const CGirderKey& k) { return s.Get()->IsStrengthIIApplicable(k); }, py::arg("girder_key"))
      ;
}
