###################################
# This script creates all graph combinations for the girder properties graph
###################################

import bridgelink

pgsuper = bridgelink.get_pgsuper()

girder_properties_graph = pgsuper.views.create_graph_view_by_name("Girder Properties")

girder_properties_graph.show_grid = False
girder_properties_graph.show_girder = False

firstInterval = girder_properties_graph.first_interval
lastInterval = girder_properties_graph.last_interval
intervals = list(range(firstInterval,lastInterval+1))

property_types = [bridgelink.GirderPropertyType.HEIGHT, \
    bridgelink.GirderPropertyType.AREA,\
    bridgelink.GirderPropertyType.MOMENT_OF_INERTIA,\
    bridgelink.GirderPropertyType.CENTROID,\
    bridgelink.GirderPropertyType.SECTION_MODULUS,\
    bridgelink.GirderPropertyType.KERN_POINT,\
    bridgelink.GirderPropertyType.STRAND_ECCENTRICITY,\
    #bridgelink.GirderPropertyType.TENDON_ECCENTRICITY,\
    #bridgelink.GirderPropertyType.TENDON_PROFILE,\
    bridgelink.GirderPropertyType.EFFECTIVE_FLANGE_WIDTH,\
    bridgelink.GirderPropertyType.FC,\
    bridgelink.GirderPropertyType.EC]

section_property_types = [bridgelink.SectionPropertyType.GROSS, \
    bridgelink.SectionPropertyType.TRANSFORMED, \
    bridgelink.SectionPropertyType.NET_GIRDER, \
    bridgelink.SectionPropertyType.NET_DECK]

nGroups = pgsuper.bridge.girder_group_count;
for group in range(0,nGroups):
   nGirders = pgsuper.bridge.get_girder_count(group)
   for girder in range(0,nGirders):
         girderKey = bridgelink.GirderKey(group,girder)
         girder_properties_graph.select_girder(girderKey)
         for interval in intervals:
            girder_properties_graph.interval = interval
            for property in property_types:
               girder_properties_graph.girder_property = property
               if girder_properties_graph.is_invariant_property(property) != True:
                  for section_property in section_property_types:
                     girder_properties_graph.section_property = section_property


girder_properties_graph.show_grid = True
girder_properties_graph.show_girder = True
