#include "stdafx.h"
#include "PyBridgeTypes.h"

#include "PyBridge.h"

void export_bridge_types(py::module_& m)
{
   py::class_<CPyBridge>(m, "Bridge")
      .def_property_readonly("has_asymmetric_girders", &CPyBridge::HasAsymmetricGirders)
      .def_property_readonly("has_tilted_girders", &CPyBridge::HasTiltedGirders)
      .def_property_readonly("length", &CPyBridge::GetLength)
      .def_property_readonly("alignment_offset", &CPyBridge::GetAlignmentOffset)
      .def_property_readonly("span_count", &CPyBridge::GetSpanCount)
      .def_property_readonly("pier_count", &CPyBridge::GetPierCount)
      .def_property_readonly("temporary_support_count", &CPyBridge::GetTemporarySupportCount)
      .def_property_readonly("girder_group_count", &CPyBridge::GetGirderGroupCount)
      .def_property_readonly("girderline_count", &CPyBridge::GetGirderlineCount)
      .def("get_nominal_span_length", &CPyBridge::GetNominalSpanLength, py::arg("span_index"))
      .def("get_girder_count", &CPyBridge::GetGirderCount, py::arg("group_index"))
      .def("get_girder_count_by_span", &CPyBridge::GetGirderCountBySpan, py::arg("span_index"))
      .def("get_girder_group_start_pier", &CPyBridge::GetGirderGroupStartPier, py::arg("group_index"))
      .def("get_girder_group_end_pier", &CPyBridge::GetGirderGroupEndPier, py::arg("group_index"))
      .def("get_girder_group_start_span", &CPyBridge::GetGirderGroupStartSpan, py::arg("group_index"))
      .def("get_girder_group_end_span", &CPyBridge::GetGirderGroupEndSpan, py::arg("group_index"))
      .def("get_girder_group_index", &CPyBridge::GetGirderGroupIndex, py::arg("span_index"))
      .def("get_span_length", &CPyBridge::GetSpanLength, py::arg("span_key"))
      .def("get_full_span_length", &CPyBridge::GetFullSpanLength, py::arg("span_key"))
      .def("get_girderline_length", &CPyBridge::GetGirderlineLength, py::arg("girderline_index"))
      .def("get_girder_layout_length", &CPyBridge::GetGirderLayoutLength, py::arg("girder_key"))
      .def("get_girder_span_length", &CPyBridge::GetGirderSpanLength, py::arg("girder_key"))
      .def("get_girder_length", &CPyBridge::GetGirderLength, py::arg("girder_key"))
      .def("get_cantilever_length", &CPyBridge::GetCantileverLength, py::arg("span_key"), py::arg("end"))
      .def("get_segment_count", &CPyBridge::GetSegmentCount, py::arg("girder_key"))
      .def("get_segment_length", &CPyBridge::GetSegmentLength, py::arg("segment_key"))
      .def("get_segment_span_length", &CPyBridge::GetSegmentSpanLength, py::arg("segment_key"))
      .def("get_segment_layout_length", &CPyBridge::GetSegmentLayoutLength, py::arg("segment_key"))
      .def("get_segment_framing_length", &CPyBridge::GetSegmentFramingLength, py::arg("segment_key"))
      .def("get_segment_plan_length", &CPyBridge::GetSegmentPlanLength, py::arg("segment_key"))
      .def("get_segment_start_end_distance", &CPyBridge::GetSegmentStartEndDistance, py::arg("segment_key"))
      .def("get_segment_end_end_distance", &CPyBridge::GetSegmentEndEndDistance, py::arg("segment_key"))
      .def("get_segment_start_bearing_offset", &CPyBridge::GetSegmentStartBearingOffset, py::arg("segment_key"))
      .def("get_segment_end_bearing_offset", &CPyBridge::GetSegmentEndBearingOffset, py::arg("segment_key"))
      .def("get_segment_start_support_length", &CPyBridge::GetSegmentStartSupportWidth, py::arg("segment_key"))
      .def("get_segment_end_support_length", &CPyBridge::GetSegmentEndSupportWidth, py::arg("segment_key"))
      .def("model_cantilever", &CPyBridge::ModelCantilever, py::arg("segment_key"), py::arg("end"))
      .def("get_segment_slope", &CPyBridge::GetSegmentSlope, py::arg("segment_key"))
      .def("get_slab_offset", &CPyBridge::GetSlabOffset, py::arg("segment_key"), py::arg("end"))
      .def("get_elevation_adjustment", &CPyBridge::GetElevationAdjustment, py::arg("interval_index"), py::arg("poi"))
      .def("get_rotation_adjustment", &CPyBridge::GetRotationAdjustment, py::arg("interval_index"), py::arg("poi"))
      .def("get_cl_pier_to_cl_bearing_distance", &CPyBridge::GetCLPierToCLBearingDistance, py::arg("segment_key"), py::arg("end"), py::arg("measure"))
      .def("get_cl_pier_to_segment_end_distance", &CPyBridge::GetCLPierToSegmentEndDistance, py::arg("segment_key"), py::arg("end"), py::arg("measure"))

      // plan geometry: wbfl.cogo.Direction, wbfl.cogo.Angle and wbfl.geometry.Point2d. An intersection or a span that doesn't exist is None
      .def("get_segment_bearing", &CPyBridge::GetSegmentBearing, py::arg("segment_key"))
      .def("get_segment_normal", &CPyBridge::GetSegmentNormal, py::arg("segment_key"))
      .def("get_segment_angle", &CPyBridge::GetSegmentAngle, py::arg("segment_key"), py::arg("end"))
      .def("get_segment_skew_angle", &CPyBridge::GetSegmentSkewAngle, py::arg("segment_key"), py::arg("end"))
      .def("get_segment_at_pier", &CPyBridge::GetSegmentAtPier, py::arg("pier_index"), py::arg("girder_key"))
      .def("get_spans_for_segment", &CPyBridge::GetSpansForSegment, py::arg("segment_key"), "Returns (start_span_index, end_span_index).")
      .def("get_segment_offset", &CPyBridge::GetSegmentOffset, py::arg("segment_key"), py::arg("station"))
      .def("get_point", py::overload_cast<const CSegmentKey&, Float64, pgsTypes::PlanCoordinateType>(&CPyBridge::GetPoint, py::const_),
         py::arg("segment_key"), py::arg("distance_from_start"), py::arg("coordinates"))
      .def("get_point", py::overload_cast<const pgsPointOfInterest&, pgsTypes::PlanCoordinateType>(&CPyBridge::GetPoint, py::const_),
         py::arg("poi"), py::arg("coordinates"))
      .def("get_station_and_offset", py::overload_cast<const CSegmentKey&, Float64>(&CPyBridge::GetStationAndOffset, py::const_),
         py::arg("segment_key"), py::arg("distance_from_start"), "Returns (station, offset).")
      .def("get_station_and_offset", py::overload_cast<const pgsPointOfInterest&>(&CPyBridge::GetStationAndOffset, py::const_),
         py::arg("poi"), "Returns (station, offset).")
      .def("get_segment_pier_intersection", &CPyBridge::GetSegmentPierIntersection, py::arg("segment_key"), py::arg("pier_index"), py::arg("coordinates"))
      .def("get_segment_temporary_support_intersection", &CPyBridge::GetSegmentTempSupportIntersection,
         py::arg("segment_key"), py::arg("temporary_support_index"), py::arg("coordinates"))
      .def("get_span", &CPyBridge::GetSpan, py::arg("station"), "The index of the span at a station, or None before and after the bridge.")

      .def("is_interior_girder", &CPyBridge::IsInteriorGirder, py::arg("girder_key"))
      .def("is_exterior_girder", &CPyBridge::IsExteriorGirder, py::arg("girder_key"))
      .def("is_left_exterior_girder", &CPyBridge::IsLeftExteriorGirder, py::arg("girder_key"))
      .def("is_right_exterior_girder", &CPyBridge::IsRightExteriorGirder, py::arg("girder_key"))
      .def("is_obtuse_corner", &CPyBridge::IsObtuseCorner, py::arg("span_key"), py::arg("end"))
      .def("are_girder_top_flanges_roughened", &CPyBridge::AreGirderTopFlangesRoughened, py::arg("segment_key"))

      // girder spacing. Pairs are (left, right)
      .def("get_distance_between_girders", &CPyBridge::GetDistanceBetweenGirders, py::arg("poi"),
         "Clear distance to the girders at the left and right. 0 on the outside of an exterior girder.")
      .def("get_bottom_flange_clearance", &CPyBridge::GetBottomFlangeClearance, py::arg("poi"),
         "Clear distance between bottom flanges at the left and right. Less than 0 on the outside of an exterior girder.")
      .def("get_girder_spacing_at_station", py::overload_cast<Float64>(&CPyBridge::GetGirderSpacing, py::const_), py::arg("station"),
         "A list of (first_girder_index, last_girder_index, spacing), with equal spaces grouped. Empty if there is no spacing at the station.")
      .def("get_girder_spacing_in_span", py::overload_cast<SpanIndexType, Float64>(&CPyBridge::GetGirderSpacing, py::const_),
         py::arg("span_index"), py::arg("distance_from_start"))
      .def("get_girder_spacing_at_pier",
         py::overload_cast<PierIndexType, pgsTypes::PierFaceType, pgsTypes::MeasurementLocation, pgsTypes::MeasurementType>(&CPyBridge::GetGirderSpacing, py::const_),
         py::arg("pier_index"), py::arg("pier_face"), py::arg("location"), py::arg("measure"))
      .def("get_girder_offset", &CPyBridge::GetGirderOffset, py::arg("girder_index"), py::arg("pier_index"), py::arg("pier_face"), py::arg("measured_from"))
      .def("get_spacing_along_girder", py::overload_cast<const CGirderKey&, Float64>(&CPyBridge::GetSpacingAlongGirder, py::const_),
         py::arg("girder_key"), py::arg("distance_from_start"))
      .def("get_spacing_along_girder", py::overload_cast<const pgsPointOfInterest&>(&CPyBridge::GetSpacingAlongGirder, py::const_), py::arg("poi"))
      ;
}
