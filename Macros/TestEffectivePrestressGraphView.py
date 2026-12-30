###################################
# This script creates all graph combinations for the effective prestress graph
###################################

import bridgelink

pgsuper = bridgelink.get_pgsuper()

effective_prestress_graph = pgsuper.views.create_graph_view_by_name("Effective Prestress")

graph_modes = [bridgelink.EffectivePrestressGraphMode.FORCE,bridgelink.EffectivePrestressGraphMode.STRESS]
strand_types = [bridgelink.EffectivePrestressStrandType.PERMANENT,bridgelink.EffectivePrestressStrandType.TEMPORARY]

minInterval = effective_prestress_graph.minimum_interval
maxInterval = effective_prestress_graph.maximum_interval
intervals = list(range(minInterval,maxInterval+1))

effective_prestress_graph.selected_intervals = intervals

effective_prestress_graph.show_grid = False
effective_prestress_graph.show_girder = False

nGroups = pgsuper.bridge.girder_group_count;
for group in range(0,nGroups):
   nGirders = pgsuper.bridge.get_girder_count(group)
   for girder in range(0,nGirders):
         girderKey = bridgelink.GirderKey(group,girder)
         effective_prestress_graph.select_girder(girderKey)
         for strand in strand_types:
            effective_prestress_graph.strand_type = strand
            for mode in graph_modes:
               effective_prestress_graph.mode = mode

effective_prestress_graph.show_grid = True
effective_prestress_graph.show_girder = True
