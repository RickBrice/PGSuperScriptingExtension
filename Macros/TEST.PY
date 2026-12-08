# MoveBridgeModelSectionCut
# This method moves the bridge model view section cut through a series
# of locations, starting at start, ending at end, and moving inc each time.
# This method was developed to show an example of using user defined Python methods
# in a macro
def MoveBridgeModelSectionCut(bridge_model_view,start,end,inc) :
   for i in range(start,end,inc) :
      bridge_model_view.cut_station = i


# This is where the macro starts running
if __name__ == "__main__" :
   import bridgelink # import the bridgelink module

   # get the pgsuper object
   pgsuper = bridgelink.get_pgsuper()

   print(pgsuper.version_string)
   print(pgsuper.version_string_with_build_number)
   print(pgsuper.version)
   print(pgsuper.version_with_build_number)

   # get the bridge model view and move the section cut by
   # calling a user defined Python method
   bridge_model_view = pgsuper.views.create_bridge_model_view()
   MoveBridgeModelSectionCut(bridge_model_view,100,200,10)

   bridge_model_view.select_deck()

   # Edit the project properties
   pgsuper.properties.bridge_name = "MyBridge"

   # Edit the environment settings
   pgsuper.environment.exposure_condition = bridgelink.ExposureCondition.SEVERE
   pgsuper.environment.relative_humidity = 85

   # set load modifiers
   pgsuper.load_modifiers.set_ductility_modifier(bridgelink.LoadModifierLevel.LOW,0.95)
   pgsuper.load_modifiers.set_importance_modifier(bridgelink.LoadModifierLevel.NORMAL,0.99)
   pgsuper.load_modifiers.set_redundancy_modifier(bridgelink.LoadModifierLevel.HIGH,1.05)

   print("Ductity load modifiers")
   print(pgsuper.load_modifiers.ductility_level)
   print(pgsuper.load_modifiers.ductility_factor)

   # define the alignment
   alignment = bridgelink.Alignment() # create a new alignment object
   alignment.ref_station = 500 # set the reference station

   # create an define a horizontal curve
   hc = bridgelink.HorzCurve()
   hc.pi_station = 100
   hc.radius = 500
   hc.fwd_tangent = 0.3253

   # add the horizontal curve to the alignment
   alignment.horz_curves.append(hc)

   # define the profile
   profile = bridgelink.Profile()
   profile.station = 100
   profile.elevation = 40
   profile.grade = 2.345/100.
   vc = bridgelink.VertCurve()
   vc.pvi_station = 100
   vc.exit_grade = -3.453/100.
   vc.l1 = 400
   profile.vert_curves.append(vc)

   # define superelevations
   roadwaySections = bridgelink.RoadwaySections()
   roadwaySections.segments_per_section = 2
   roadwaySections.alignment_point_index = 1
   roadwaySections.profile_grade_point_index = 1
   section = bridgelink.SectionTemplate()
   section.station = 100
   section.left_slope = -0.02
   section.right_slope = -0.02
   roadwaySections.templates.append(section)
   
   section.station = 200
   section.left_slope = -0.02
   section.right_slope = 0.02
   roadwaySections.templates.append(section)

   section.station = 300
   section.left_slope = -0.06
   section.right_slope = 0.06
   roadwaySections.templates.append(section)

   # assign the roadway elements to the project
   pgsuper.roadway.alignment = alignment
   pgsuper.roadway.profile = profile
   pgsuper.roadway.roadway_sections = roadwaySections

   # change the view mode of the bridge model view
   bridge_model_view.view_mode = bridgelink.BridgeModelViewMode.ALIGNMENT

   # change the bridge model view settings
   bridge_model_view.show_bridge = True
   bridge_model_view.schematic = False

   girder_model_view = pgsuper.views.create_girder_view()
   girder_model_view.event = 3
   girder_model_view.schematic = True
   girder_model_view.show_cg = False
   girder_model_view.cut_at_next()
   girder_model_view.cut_at_next()
   girder_model_view.cut_at_next()

   loads_view = pgsuper.views.create_loads_view()

   stability_graph = pgsuper.views.create_graph_view_by_name("Girder Stability")
   stability_graph.mode = bridgelink.StabilityGraphMode.HAULING
   stability_graph.show_grid = False
   
   stability_graph.minimize()
   stability_graph.maximize()

   # effective prestress graph
   effective_prestress_graph = pgsuper.views.create_graph_view_by_name("Effective Prestress")
   effective_prestress_graph.mode = bridgelink.EffectivePrestressGraphMode.FORCE

   minInterval = effective_prestress_graph.minimum_interval
   maxInterval = effective_prestress_graph.maximum_interval
   intervals = list(range(minInterval,maxInterval+1))

   effective_prestress_graph.selected_intervals = intervals

   concrete_properties_graph = pgsuper.views.create_graph_view_by_name("Concrete Properties")
   concrete_properties_graph.x_axis = bridgelink.ConcretePropertiesXAxis.TIME_LINEAR
   
   segmentKey = bridgelink.SegmentKey(0,1,0)
   concrete_properties_graph.select_segment(segmentKey)
   concrete_properties_graph.property = bridgelink.ConcreteProperty.EC
   concrete_properties_graph.show_grid = False

   # write test code for deflection and stress history after we get the poi thing worked out
   # stress_history_graph = pgsuper.views.create_graph_view_by_name("Stress History")
   # stress_history_graph.select_stress_location(bridgelink.StressLocation.TOP_GIRDER,True)
   # stress_history_graph.select_stress_location(bridgelink.StressLocation.BOTTOM_GIRDER,True)

   analysis_results_graph = pgsuper.views.create_graph_view_by_name("Analysis Results - Before Erection")
   analysis_results_graph.show_grid = False
   analysis_results_graph.show_girder = False
   analysis_results_graph.results_type = bridgelink.AnalysisResultsType.INCREMENTAL
   analysis_results_graph.analysis_type = bridgelink.AnalysisType.SIMPLE
   analysis_results_graph.select_stress_location(bridgelink.StressLocation.TOP_GIRDER,True)
   analysis_results_graph.select_stress_location(bridgelink.StressLocation.BOTTOM_GIRDER,False)
   analysis_results_graph.action_type = bridgelink.ActionType.STRESS
   
   analysis_results_graph.graph_mode = bridgelink.AnalysisResultsGraphMode.INTERVAL # plot by interval
   graph_count = analysis_results_graph.graph_count # get the number of graphs
   graphs_to_select = list(range(0,graph_count)) # create a list of graphs to select
   analysis_results_graph.select_graphs_by_index(graphs_to_select) # select the graphs

   graph_names = list()
   selected_graphs = analysis_results_graph.selected_graphs
   for i in selected_graphs:
      graph_names.append(analysis_results_graph.get_graph_name(i))
      msg = "Graph " + str(i) + " " + graph_names[i]
      print(msg)

   print(graph_names)

   analysis_results_graph.select_graph_by_index(0) # this doesn't seem to work

   # select every other graph by name
   graph_names = list()
   for i in range(0,graph_count,2):
      graph_names.append(analysis_results_graph.get_graph_name(i))

   analysis_results_graph.select_graphs_by_name(graph_names)
