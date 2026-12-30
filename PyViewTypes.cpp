#include "stdafx.h"
#include "PyViewTypes.h"

#include "Bindings.h"

void export_view_types(py::module_& m)
{
   // view creation methods
   py::class_<CPyViews>(m, "ViewManager", "Creates views")
      .def("create_bridge_model_view", &CPyViews::CreateBridgeModelView)
      .def("create_girder_view", &CPyViews::CreateGirderView)
      .def("create_loads_view", &CPyViews::CreateLoadsView)
      .def("create_library_editor_view", &CPyViews::CreateLibraryEditorView)
      .def("create_graph_view", &CPyViews::CreateGraphView, py::arg("index"))
      .def("create_graph_view_by_name", &CPyViews::CreateGraphViewByName, py::arg("name"),
         "Creates a graph view and returns its controller (for example, a StabilityGraph)")
      .def("create_report", &CPyViews::CreateReport, py::arg("index"), py::arg("prompt"))
      ;

   // base class controller for all views
   py::class_<CPyViewControllerBase>(m, "ViewController")
      .def("close", &CPyViewControllerBase::Close)
      .def_property_readonly("is_open", &CPyViewControllerBase::IsOpen)
      .def("minimize", &CPyViewControllerBase::Minimize)
      .def("maximize", &CPyViewControllerBase::Maximize)
      .def("restore", &CPyViewControllerBase::Restore)
      ;

   // bridge model view
   py::native_enum<IBridgeModelViewController::ViewMode>(m, "BridgeModelViewMode", "enum.Enum")
      .value("BRIDGE", IBridgeModelViewController::Bridge)
      .value("ALIGNMENT", IBridgeModelViewController::Alignment)
      .finalize();

   py::class_<CPyBridgeModelView, CPyViewControllerBase>(m, "BridgeModelView")
      .def_property("group_range",
         [](const CPyBridgeModelView& self)
         {
            GroupIndexType startGroupIdx, endGroupIdx;
            self.GetGroupRange(&startGroupIdx, &endGroupIdx);
            return py::make_tuple(startGroupIdx, endGroupIdx);
         },
         [](CPyBridgeModelView& self, std::pair<GroupIndexType, GroupIndexType> range) { self.SetGroupRange(range.first, range.second); },
         "(start_group_index, end_group_index)")
      .def_property("cut_station", &CPyBridgeModelView::GetCutStation, &CPyBridgeModelView::SetCutStation)
      .def_property("view_mode", &CPyBridgeModelView::GetViewMode, &CPyBridgeModelView::SetViewMode)
      .def_property("north_up", &CPyBridgeModelView::GetNorthUp, &CPyBridgeModelView::SetNorthUp)
      .def_property("show_labels", &CPyBridgeModelView::GetShowLabels, &CPyBridgeModelView::SetShowLabels)
      .def_property("show_dimensions", &CPyBridgeModelView::GetShowDimensions, &CPyBridgeModelView::SetShowDimensions)
      .def_property("show_bridge", &CPyBridgeModelView::GetShowBridge, &CPyBridgeModelView::SetShowBridge)
      .def_property("schematic", &CPyBridgeModelView::GetSchematic, &CPyBridgeModelView::SetSchematic)

      .def("clear_selection", &CPyBridgeModelView::ClearSelection)

      .def_property_readonly("selected_pier", &CPyBridgeModelView::GetSelectedPier)
      .def("select_pier", &CPyBridgeModelView::SelectPier, py::arg("pier_index"))

      .def_property_readonly("selected_span", &CPyBridgeModelView::GetSelectedSpan)
      .def("select_span", &CPyBridgeModelView::SelectSpan, py::arg("span_index"))

      .def_property_readonly("selected_girder", &CPyBridgeModelView::GetSelectedGirder)
      .def("select_girder", &CPyBridgeModelView::SelectGirder, py::arg("girder_key"))

      .def_property_readonly("selected_segment", &CPyBridgeModelView::GetSelectedSegment)
      .def("select_segment", &CPyBridgeModelView::SelectSegment, py::arg("segment_key"))

      .def_property_readonly("selected_closure_joint", &CPyBridgeModelView::GetSelectedClosureJoint)
      .def("select_closure_joint", &CPyBridgeModelView::SelectClosureJoint, py::arg("closure_key"))

      .def_property_readonly("selected_temporary_support", &CPyBridgeModelView::GetSelectedTemporarySupport)
      .def("select_temporary_support", &CPyBridgeModelView::SelectTemporarySupport, py::arg("temporary_support_id"))

      .def_property_readonly("is_deck_selected", &CPyBridgeModelView::IsDeckSelected)
      .def("select_deck", &CPyBridgeModelView::SelectDeck)

      .def_property_readonly("is_alignment_selected", &CPyBridgeModelView::IsAlignmentSelected)
      .def("select_alignment", &CPyBridgeModelView::SelectAlignment)

      .def("is_railing_system_selected", &CPyBridgeModelView::IsRailingSystemSelected, py::arg("orientation"))
      .def("select_railing_system", &CPyBridgeModelView::SelectRailingSystem, py::arg("orientation"))
      ;

   // girder model view
   py::class_<CPyGirderModelView, CPyViewControllerBase>(m, "GirderModelView")
      .def_property("sync_with_bridge_model_view", &CPyGirderModelView::GetSyncWithBridgeModelView, &CPyGirderModelView::SetSyncWithBridgeModelView)
      .def_property_readonly("girder", [](const CPyGirderModelView& self) { return self.GetGirder(); })
      .def("select_girder", &CPyGirderModelView::SelectGirder, py::arg("girder_key"))
      .def_property("event", &CPyGirderModelView::GetEvent, &CPyGirderModelView::SetEvent)
      .def_property_readonly("cut_location", &CPyGirderModelView::GetCutLocation)
      .def("cut_at", &CPyGirderModelView::CutAt, py::arg("x"))
      .def("cut_at_next", &CPyGirderModelView::CutAtNext)
      .def("cut_at_prev", &CPyGirderModelView::CutAtPrev)
      .def_property_readonly("min_cut_location", &CPyGirderModelView::GetMinCutLocation)
      .def_property_readonly("max_cut_location", &CPyGirderModelView::GetMaxCutLocation)
      .def_property("show_strands", &CPyGirderModelView::GetShowStrands, &CPyGirderModelView::SetShowStrands)
      .def_property("show_strand_cg", &CPyGirderModelView::GetShowStrandCG, &CPyGirderModelView::SetShowStrandCG)
      .def_property("show_cg", &CPyGirderModelView::GetShowCG, &CPyGirderModelView::SetShowCG)
      .def_property("show_section_properties", &CPyGirderModelView::GetShowSectionProperties, &CPyGirderModelView::SetShowSectionProperties)
      .def_property("show_dimensions", &CPyGirderModelView::GetShowDimensions, &CPyGirderModelView::SetShowDimensions)
      .def_property("show_longitudinal_reinforcement", &CPyGirderModelView::GetShowLongitudinalReinforcement, &CPyGirderModelView::SetShowLongitudinalReinforcement)
      .def_property("show_transverse_reinforcement", &CPyGirderModelView::GetShowTransverseReinforcement, &CPyGirderModelView::SetShowTransverseReinforcement)
      .def_property("show_loads", &CPyGirderModelView::GetShowLoads, &CPyGirderModelView::SetShowLoads)
      .def_property("schematic", &CPyGirderModelView::GetSchematic, &CPyGirderModelView::SetSchematic)
      ;

   // loads view
   py::native_enum<ILoadsViewController::Field>(m, "LoadsViewField", "enum.Enum")
      .value("TYPE", ILoadsViewController::Type)
      .value("EVENT", ILoadsViewController::Event)
      .value("LOAD_CASE", ILoadsViewController::LoadCase)
      .value("LOCATION", ILoadsViewController::Location)
      .value("MAGNITUDE", ILoadsViewController::Magnitude)
      .value("DESCRIPTION", ILoadsViewController::Description)
      .finalize();

   py::native_enum<ILoadsViewController::Direction>(m, "LoadsViewSortDirection", "enum.Enum")
      .value("ASCENDING", ILoadsViewController::Ascending)
      .value("DESCENDING", ILoadsViewController::Descending)
      .finalize();

   py::class_<CPyLoadsView, CPyViewControllerBase>(m, "LoadsView")
      .def("sort_by", &CPyLoadsView::SortBy, py::arg("field"), py::arg("direction"))
      .def_property_readonly("load_count", &CPyLoadsView::GetLoadCount)
      .def("get_field_value", &CPyLoadsView::GetFieldValue, py::arg("index"), py::arg("field"))
      .def("delete_load", &CPyLoadsView::DeleteLoad, py::arg("index"))
      ;
}
