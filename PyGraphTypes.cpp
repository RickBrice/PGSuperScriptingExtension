#include "stdafx.h"
#include "PyGraphTypes.h"

#include <Graphs\StabilityGraphViewController.h>
#include <Graphs\EffectivePrestressGraphViewController.h>
#include <Graphs\ConcretePropertiesGraphViewController.h>
#include <Graphs\DeflectionHistoryGraphViewController.h>
#include <Graphs\StressHistoryGraphViewController.h>
#include <Graphs\AnalysisResultsGraphViewController.h>

#include "PyStabilityGraphViewController.h"
#include "PyEffectivePrestressGraphViewController.h"
#include "PyConcretePropertiesGraphViewController.h"
#include "PyDeflectionHistoryGraphViewController.h"
#include "PyStressHistoryGraphViewController.h"
#include "PyAnalysisResultsGraphViewController.h"
#include "PySegmentAnalysisResultsGraphViewController.h"
#include "PyGirderPropertiesGraphViewController.h"

// Graph controllers are returned by ViewManager.create_graph_view_by_name(). It returns
// the most-derived controller type, so scripts don't need to convert the result.

namespace
{
   // AnalysisResultsGraph and SegmentAnalysisResultsGraph share most of their interface
   template <class T>
   void def_analysis_results_members(py::class_<T, CPyViewControllerBase>& c)
   {
      c.def_property("graph_mode", &T::GetGraphMode, &T::SetGraphMode)
         .def_property("results_type", &T::GetResultsType, &T::SetResultsType)
         .def_property_readonly("action_types", &T::GetActionTypes)
         .def("get_action_name", &T::GetActionName, py::arg("action"))
         .def_property("action_type", &T::GetActionType, &T::SetActionType)
         .def_property("analysis_type", &T::GetAnalysisType, &T::SetAnalysisType)
         .def_property_readonly("graph_type_count", &T::GetGraphTypeCount)
         .def("get_graph_type", &T::GetGraphType, py::arg("index"))
         .def("select_graph_type_by_index", &T::SelectGraphTypeByIndex, py::arg("index"))
         .def("select_graph_type_by_name", &T::SelectGraphTypeByName, py::arg("name"))
         .def_property_readonly("graph_count", &T::GetGraphCount)
         .def_property_readonly("selected_graph_count", &T::GetSelectedGraphCount)
         .def_property_readonly("selected_graphs", &T::GetSelectedGraphs)
         .def("get_graph_name", &T::GetGraphName, py::arg("index"))
         .def("select_graph_by_index", &T::SelectGraphByIndex, py::arg("index"))
         .def("select_graph_by_name", &T::SelectGraphByName, py::arg("name"))
         .def("select_graphs_by_index", &T::SelectGraphsByIndex, py::arg("indices"))
         .def("select_graphs_by_name", &T::SelectGraphsByName, py::arg("names"))
         .def("select_stress_location", &T::SelectStressLocation, py::arg("location"), py::arg("select"))
         .def("is_stress_location_selected", &T::IsStressLocationSelected, py::arg("location"))
         .def_property("show_grid", &T::GetShowGrid, &T::SetShowGrid)
         .def_property("show_girder", &T::GetShowGirder, &T::SetShowGirder)
         ;
   }
}

void export_graph_types(py::module_& m)
{
   /////////////////////////////////////////////////////
   // concrete properties graph
   /////////////////////////////////////////////////////
   py::native_enum<IConcretePropertiesGraphViewController::GraphType>(m, "ConcreteProperty", "enum.Enum")
      .value("FC", IConcretePropertiesGraphViewController::Fc)
      .value("EC", IConcretePropertiesGraphViewController::Ec)
      .value("SHRINKAGE", IConcretePropertiesGraphViewController::Shrinkage)
      .value("CREEP", IConcretePropertiesGraphViewController::Creep)
      .finalize();

   py::native_enum<IConcretePropertiesGraphViewController::ElementType>(m, "ConcretePropertiesElement", "enum.Enum")
      .value("SEGMENT", IConcretePropertiesGraphViewController::Segment)
      //.value("CLOSURE", IConcretePropertiesGraphViewController::Closure) // PGSplice
      .value("DECK", IConcretePropertiesGraphViewController::Deck)
      .finalize();

#pragma Reminder("WORKING HERE - need to consolodate axis type so we don't have a different enum for each graph type")
   py::native_enum<IConcretePropertiesGraphViewController::XAxisType>(m, "ConcretePropertiesXAxis", "enum.Enum")
      .value("TIME_LINEAR", IConcretePropertiesGraphViewController::TimeLinear)
      .value("TIME_LOG", IConcretePropertiesGraphViewController::TimeLog)
      .value("AGE_LINEAR", IConcretePropertiesGraphViewController::AgeLinear)
      .value("AGE_LOG", IConcretePropertiesGraphViewController::AgeLog)
      .value("INTERVAL", IConcretePropertiesGraphViewController::Interval)
      .finalize();

   py::class_<CPyConcretePropertiesGraphViewController, CPyViewControllerBase>(m, "ConcretePropertiesGraph")
      .def_property("property", &CPyConcretePropertiesGraphViewController::GetGraphType, &CPyConcretePropertiesGraphViewController::SetGraphType)
      .def_property("element", &CPyConcretePropertiesGraphViewController::GetElementType, &CPyConcretePropertiesGraphViewController::SetElementType)
      .def_property("x_axis", &CPyConcretePropertiesGraphViewController::GetXAxisType, &CPyConcretePropertiesGraphViewController::SetXAxisType)
      .def_property_readonly("segment", [](const CPyConcretePropertiesGraphViewController& self) { return self.GetSegment(); })
      .def("select_segment", &CPyConcretePropertiesGraphViewController::SetSegment, py::arg("segment_key"))
      .def_property_readonly("closure_joint", [](const CPyConcretePropertiesGraphViewController& self) { return self.GetClosureJoint(); })
      .def("select_closure_joint", &CPyConcretePropertiesGraphViewController::SetClosureJoint, py::arg("closure_key"))
      .def_property("show_grid", &CPyConcretePropertiesGraphViewController::GetShowGrid, &CPyConcretePropertiesGraphViewController::SetShowGrid)
      ;

   /////////////////////////////////////////////////////
   // effective prestress graph
   /////////////////////////////////////////////////////
   py::native_enum<IEffectivePrestressGraphViewController::ViewMode>(m, "EffectivePrestressGraphMode", "enum.Enum")
      .value("STRESS", IEffectivePrestressGraphViewController::Stress)
      .value("FORCE", IEffectivePrestressGraphViewController::Force)
      .finalize();

   py::native_enum<IEffectivePrestressGraphViewController::StrandType>(m, "EffectivePrestressStrandType", "enum.Enum")
      .value("PERMANENT", IEffectivePrestressGraphViewController::Permanent)
      .value("TEMPORARY", IEffectivePrestressGraphViewController::Temporary)
      .finalize();

   py::native_enum<IEffectivePrestressGraphViewController::DuctType>(m, "EffectivePrestressDuctType", "enum.Enum")
      .value("SEGMENT", IEffectivePrestressGraphViewController::Segment)
      .value("GIRDER", IEffectivePrestressGraphViewController::Girder)
      .finalize();

   py::class_<CPyEffectivePrestressGraphViewController, CPyViewControllerBase>(m, "EffectivePrestressGraph")
      .def_property_readonly("girder", [](const CPyEffectivePrestressGraphViewController& self) { return self.GetGirder(); })
      .def("select_girder", &CPyEffectivePrestressGraphViewController::SelectGirder, py::arg("girder_key"))
      .def_property_readonly("minimum_interval", &CPyEffectivePrestressGraphViewController::GetMinimumInterval)
      .def_property_readonly("maximum_interval", &CPyEffectivePrestressGraphViewController::GetMaximumInterval)
      .def("select_interval", &CPyEffectivePrestressGraphViewController::SelectInterval, py::arg("interval_index"))
      .def_property("selected_intervals", &CPyEffectivePrestressGraphViewController::GetSelectedIntervals, &CPyEffectivePrestressGraphViewController::SelectIntervals)
      .def_property("mode", &CPyEffectivePrestressGraphViewController::GetViewMode, &CPyEffectivePrestressGraphViewController::SetViewMode)
      .def_property("strand_type", &CPyEffectivePrestressGraphViewController::GetStrandType, &CPyEffectivePrestressGraphViewController::SetStrandType)
      .def_property_readonly("duct_type", &CPyEffectivePrestressGraphViewController::GetDuctType)
      .def_property_readonly("duct", &CPyEffectivePrestressGraphViewController::GetDuct)
      .def("set_duct", &CPyEffectivePrestressGraphViewController::SetDuct, py::arg("duct_type"), py::arg("duct_index"),
         "Set duct_index to INVALID_INDEX to show the effective prestress of pretensioned strands")
      .def_property("show_grid", &CPyEffectivePrestressGraphViewController::GetShowGrid, &CPyEffectivePrestressGraphViewController::SetShowGrid)
      .def_property("show_girder", &CPyEffectivePrestressGraphViewController::GetShowGirder, &CPyEffectivePrestressGraphViewController::SetShowGirder)
      ;

   /////////////////////////////////////////////////////
   // stability graph
   /////////////////////////////////////////////////////
   py::native_enum<IStabilityGraphViewController::ViewMode>(m, "StabilityGraphMode", "enum.Enum")
      .value("LIFTING", IStabilityGraphViewController::Lifting)
      .value("HAULING", IStabilityGraphViewController::Hauling)
      .finalize();

   py::class_<CPyStabilityGraphViewController, CPyViewControllerBase>(m, "StabilityGraph")
      .def_property_readonly("segment", [](const CPyStabilityGraphViewController& self) { return self.GetSegment(); })
      .def("select_segment", &CPyStabilityGraphViewController::SelectSegment, py::arg("segment_key"))
      .def_property("mode", &CPyStabilityGraphViewController::GetViewMode, &CPyStabilityGraphViewController::SetViewMode)
      .def_property("show_grid", &CPyStabilityGraphViewController::GetShowGrid, &CPyStabilityGraphViewController::SetShowGrid)
      ;

   /////////////////////////////////////////////////////
   // deflection history graph
   /////////////////////////////////////////////////////
#pragma Reminder("WORKING HERE - need to consolodate axis type so we don't have a different enum for each graph type")
   py::native_enum<IDeflectionHistoryGraphViewController::XAxisType>(m, "DeflectionHistoryXAxis", "enum.Enum")
      .value("TIME_LINEAR", IDeflectionHistoryGraphViewController::TimeLinear)
      .value("TIME_LOG", IDeflectionHistoryGraphViewController::TimeLog)
      .value("INTERVAL", IDeflectionHistoryGraphViewController::Interval)
      .finalize();

   py::class_<CPyDeflectionHistoryGraphViewController, CPyViewControllerBase>(m, "DeflectionHistoryGraph")
      .def_property_readonly("location", [](const CPyDeflectionHistoryGraphViewController& self) { return self.GetLocation(); })
      .def("select_location", &CPyDeflectionHistoryGraphViewController::SelectLocation, py::arg("poi"))
      .def_property("x_axis", &CPyDeflectionHistoryGraphViewController::GetXAxisType, &CPyDeflectionHistoryGraphViewController::SetXAxisType)
      .def_property("include_elevation_adjustment", &CPyDeflectionHistoryGraphViewController::GetIncludeElevationAdjustment, &CPyDeflectionHistoryGraphViewController::SetIncludeElevationAdjustment)
      .def_property("include_unrecoverable_deflection", &CPyDeflectionHistoryGraphViewController::GetIncludeUnrecoverableDefl, &CPyDeflectionHistoryGraphViewController::SetIncludeUnrecoverableDefl)
      .def_property("show_grid", &CPyDeflectionHistoryGraphViewController::GetShowGrid, &CPyDeflectionHistoryGraphViewController::SetShowGrid)
      ;

   /////////////////////////////////////////////////////
   // stress history graph
   /////////////////////////////////////////////////////
#pragma Reminder("WORKING HERE - need to consolodate axis type so we don't have a different enum for each graph type")
   py::native_enum<IStressHistoryGraphViewController::XAxisType>(m, "StressHistoryXAxis", "enum.Enum")
      .value("TIME_LINEAR", IStressHistoryGraphViewController::TimeLinear)
      .value("TIME_LOG", IStressHistoryGraphViewController::TimeLog)
      .value("INTERVAL", IStressHistoryGraphViewController::Interval)
      .finalize();

   py::class_<CPyStressHistoryGraphViewController, CPyViewControllerBase>(m, "StressHistoryGraph")
      .def_property_readonly("location", [](const CPyStressHistoryGraphViewController& self) { return self.GetLocation(); })
      .def("select_location", &CPyStressHistoryGraphViewController::SelectLocation, py::arg("poi"))
      .def_property("x_axis", &CPyStressHistoryGraphViewController::GetXAxisType, &CPyStressHistoryGraphViewController::SetXAxisType)
      .def("select_stress_location", &CPyStressHistoryGraphViewController::SelectStressLocation, py::arg("location"), py::arg("select"))
      .def("is_stress_location_selected", &CPyStressHistoryGraphViewController::IsStressLocationSelected, py::arg("location"))
      .def_property("show_grid", &CPyStressHistoryGraphViewController::GetShowGrid, &CPyStressHistoryGraphViewController::SetShowGrid)
      ;

   /////////////////////////////////////////////////////
   // analysis results graphs
   /////////////////////////////////////////////////////
   py::native_enum<IAnalysisResultsGraphViewController::GraphMode>(m, "AnalysisResultsGraphMode", "enum.Enum")
      .value("INTERVAL", IAnalysisResultsGraphViewController::Interval)
      .value("LOADING", IAnalysisResultsGraphViewController::Loading)
      .finalize();

   py::native_enum<ActionType>(m, "ActionType", "enum.Enum")
      .value("AXIAL", actionAxial)
      .value("SHEAR", actionShear)
      .value("MOMENT", actionMoment)
      .value("REACTION", actionReaction)
      .value("DEFLECTION", actionDeflection)
      .value("X_DEFLECTION", actionXDeflection)
      .value("ROTATION", actionRotation)
      .value("STRESS", actionStress)
      .finalize();

   py::native_enum<ResultsType>(m, "AnalysisResultsType", "enum.Enum")
      .value("CUMULATIVE", rtCumulative)
      .value("INCREMENTAL", rtIncremental)
      .finalize();

   py::class_<CPyAnalysisResultsGraphViewController, CPyViewControllerBase> analysisResults(m, "AnalysisResultsGraph");
   def_analysis_results_members(analysisResults);
   analysisResults
      .def_property_readonly("girder", [](const CPyAnalysisResultsGraphViewController& self) { return self.GetGirder(); })
      .def("select_girder", &CPyAnalysisResultsGraphViewController::SelectGirder, py::arg("girder_key"))
      .def_property("include_elevation_adjustment", &CPyAnalysisResultsGraphViewController::GetIncludeElevationAdjustment, &CPyAnalysisResultsGraphViewController::SetIncludeElevationAdjustment)
      .def_property("include_unrecoverable_deflection", &CPyAnalysisResultsGraphViewController::GetIncludeUnrecoverableDefl, &CPyAnalysisResultsGraphViewController::SetIncludeUnrecoverableDefl)
      ;

   py::class_<CPySegmentAnalysisResultsGraphViewController, CPyViewControllerBase> segmentAnalysisResults(m, "SegmentAnalysisResultsGraph");
   def_analysis_results_members(segmentAnalysisResults);
   segmentAnalysisResults
      .def_property_readonly("segment", &CPySegmentAnalysisResultsGraphViewController::GetSegment)
      .def("select_segment", &CPySegmentAnalysisResultsGraphViewController::SelectSegment, py::arg("segment_key"))
      ;

   /////////////////////////////////////////////////////
   // girder properties graph
   /////////////////////////////////////////////////////
   py::native_enum<CGirderPropertiesGraphBuilder::PropertyType>(m, "GirderPropertyType", "enum.Enum")
      .value("HEIGHT", CGirderPropertiesGraphBuilder::Height)
      .value("AREA", CGirderPropertiesGraphBuilder::Area)
      .value("MOMENT_OF_INERTIA", CGirderPropertiesGraphBuilder::MomentOfInertia)
      .value("CENTROID", CGirderPropertiesGraphBuilder::Centroid)
      .value("SECTION_MODULUS", CGirderPropertiesGraphBuilder::SectionModulus)
      .value("KERN_POINT", CGirderPropertiesGraphBuilder::KernPoint)
      .value("STRAND_ECCENTRICITY", CGirderPropertiesGraphBuilder::StrandEccentricity)
      .value("TENDON_ECCENTRICITY", CGirderPropertiesGraphBuilder::TendonEccentricity) // for PGSplice
      .value("TENDON_PROFILE", CGirderPropertiesGraphBuilder::TendonProfile) // for PGSplice
      .value("EFFECTIVE_FLANGE_WIDTH", CGirderPropertiesGraphBuilder::EffectiveFlangeWidth)
      .value("FC", CGirderPropertiesGraphBuilder::Fc)
      .value("EC", CGirderPropertiesGraphBuilder::Ec)
      .finalize();

   py::class_<CPyGirderPropertiesGraphViewController, CPyViewControllerBase>(m, "GirderPropertiesGraph")
      .def_property("girder_property", &CPyGirderPropertiesGraphViewController::GetPropertyType, &CPyGirderPropertiesGraphViewController::SetPropertyType)
      .def("is_invariant_property", &CPyGirderPropertiesGraphViewController::IsInvariantProperty, py::arg("property"))
      .def_property("section_property", &CPyGirderPropertiesGraphViewController::GetSectionPropertyType, &CPyGirderPropertiesGraphViewController::SetSectionPropertyType)
      .def_property_readonly("girder", [](const CPyGirderPropertiesGraphViewController& self) { return self.GetGirder(); })
      .def("select_girder", &CPyGirderPropertiesGraphViewController::SelectGirder, py::arg("girder_key"))
      .def_property("interval", &CPyGirderPropertiesGraphViewController::GetInterval, &CPyGirderPropertiesGraphViewController::SetInterval)
      .def_property_readonly("first_interval", &CPyGirderPropertiesGraphViewController::GetFirstInterval)
      .def_property_readonly("last_interval", &CPyGirderPropertiesGraphViewController::GetLastInterval)
      .def_property("show_grid", &CPyGirderPropertiesGraphViewController::GetShowGrid, &CPyGirderPropertiesGraphViewController::SetShowGrid)
      .def_property("show_girder", &CPyGirderPropertiesGraphViewController::GetShowGirder, &CPyGirderPropertiesGraphViewController::SetShowGirder)
      ;
}
