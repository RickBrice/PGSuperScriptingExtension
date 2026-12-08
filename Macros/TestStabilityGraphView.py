###################################
# This script creates all graph combinations for the concrete properties graph
###################################

import bridgelink

pgsuper = bridgelink.get_pgsuper()

stability_graph = pgsuper.views.create_graph_view_by_name("Girder Stability")

graph_modes = [bridgelink.StabilityGraphMode.LIFTING, bridgelink.StabilityGraphMode.HAULING]

stability_graph.show_grid = False

nGroups = pgsuper.bridge.girder_group_count;
for group in range(0,nGroups):
   nGirders = pgsuper.bridge.get_girder_count(group)
   for girder in range(0,nGirders):
      girderKey = bridgelink.GirderKey(group,girder)
      nSegments = pgsuper.bridge.get_segment_count(girderKey)
      for segment in range(0,nSegments):
         segmentKey = bridgelink.SegmentKey(group,girder,segment)
         stability_graph.select_segment(segmentKey)
         for mode in graph_modes:
            stability_graph.mode = mode

stability_graph.show_grid = True
