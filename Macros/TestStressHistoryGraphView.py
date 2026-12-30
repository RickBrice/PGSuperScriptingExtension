###################################
# This script creates all graph combinations for the stress history graph
###################################

import bridgelink

pgsuper = bridgelink.get_pgsuper()

stress_history_graph = pgsuper.views.create_graph_view_by_name("Stress History")
xaxis_types = [bridgelink.StressHistoryXAxis.TIME_LINEAR,bridgelink.StressHistoryXAxis.TIME_LOG,bridgelink.StressHistoryXAxis.INTERVAL]

stress_history_graph.show_grid = False

nSpans = pgsuper.bridge.span_count;
for span in range(0,nSpans):
   nGirders = pgsuper.bridge.get_girder_count_by_span(span)
   for girder in range(0,nGirders):
      spanKey = bridgelink.SpanKey(span,girder)
      points_of_interest = pgsuper.points_of_interest.get_span_points_of_interest(spanKey)
      for poi in points_of_interest:
         stress_history_graph.select_location(poi)
         for xaxis in xaxis_types:
           stress_history_graph.x_axis = xaxis
           stress_history_graph.select_stress_location(bridgelink.StressLocation.TOP_DECK,True)
           stress_history_graph.select_stress_location(bridgelink.StressLocation.BOTTOM_DECK,True)
           stress_history_graph.select_stress_location(bridgelink.StressLocation.TOP_GIRDER,True)
           stress_history_graph.select_stress_location(bridgelink.StressLocation.BOTTOM_GIRDER,True)
           stress_history_graph.select_stress_location(bridgelink.StressLocation.TOP_DECK,False)
           stress_history_graph.select_stress_location(bridgelink.StressLocation.BOTTOM_DECK,False)
           stress_history_graph.select_stress_location(bridgelink.StressLocation.TOP_GIRDER,False)
           stress_history_graph.select_stress_location(bridgelink.StressLocation.BOTTOM_GIRDER,False)

stress_history_graph.show_grid = True
