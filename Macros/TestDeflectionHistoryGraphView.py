###################################
# This script creates all graph combinations for the deflection history graph
###################################

import bridgelink

pgsuper = bridgelink.get_pgsuper()

deflection_history_graph = pgsuper.views.create_graph_view_by_name("Deflection History")
xaxis_types = [bridgelink.DeflectionHistoryXAxis.TIME_LINEAR,bridgelink.DeflectionHistoryXAxis.TIME_LOG,bridgelink.DeflectionHistoryXAxis.INTERVAL]

deflection_history_graph.show_grid = False

nSpans = pgsuper.bridge.span_count;
for span in range(0,nSpans):
   nGirders = pgsuper.bridge.get_girder_count_by_span(span)
   for girder in range(0,nGirders):
      spanKey = bridgelink.SpanKey(span,girder)
      points_of_interest = pgsuper.points_of_interest.get_span_points_of_interest(spanKey)
      for poi in points_of_interest:
         deflection_history_graph.select_location(poi)
         for xaxis in xaxis_types:
           deflection_history_graph.x_axis = xaxis

deflection_history_graph.show_grid = True
