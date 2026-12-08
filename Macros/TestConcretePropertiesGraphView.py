###################################
# This script creates all graph combinations for the concrete properties graph
###################################

import bridgelink

pgsuper = bridgelink.get_pgsuper()

concrete_properties_graph = pgsuper.views.create_graph_view_by_name("Concrete Properties")

property_types = [bridgelink.ConcreteProperty.FC, bridgelink.ConcreteProperty.EC] #, bridgelink.ConcreteProperty.SHRINKAGE, bridgelink.ConcreteProperty.CREEP (for time step analysis only)
element_types = [bridgelink.ConcretePropertiesElement.DECK, bridgelink.ConcretePropertiesElement.SEGMENT] #, bridgelink.ConcretePropertiesElement.CLOSURE (for PGSplice only)
xaxis_types = [bridgelink.ConcretePropertiesXAxis.TIME_LINEAR,bridgelink.ConcretePropertiesXAxis.TIME_LOG,bridgelink.ConcretePropertiesXAxis.AGE_LINEAR,bridgelink.ConcretePropertiesXAxis.AGE_LOG,bridgelink.ConcretePropertiesXAxis.INTERVAL]

concrete_properties_graph.show_grid = False

nGroups = pgsuper.bridge.girder_group_count;
for group in range(0,nGroups):
   nGirders = pgsuper.bridge.get_girder_count(group)
   for girder in range(0,nGirders):
      girderKey = bridgelink.GirderKey(group,girder)
      nSegments = pgsuper.bridge.get_segment_count(girderKey)
      for segment in range(0,nSegments):
         segmentKey = bridgelink.SegmentKey(group,girder,segment)
         concrete_properties_graph.select_segment(segmentKey)
         for element in element_types:
            concrete_properties_graph.element = element
            for property in property_types:
               concrete_properties_graph.property = property
               for xaxis in xaxis_types:
                  concrete_properties_graph.x_axis = xaxis

concrete_properties_graph.show_grid = True
