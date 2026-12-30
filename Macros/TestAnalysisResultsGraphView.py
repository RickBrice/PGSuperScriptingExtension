###################################
# This script creates all graph combinations for the analysis results view
###################################


import bridgelink

##################################################################
def CreateGraphs(girderKey):
   actionTypes = analysis_results_graph.action_types
   analysis_types = [bridgelink.AnalysisType.SIMPLE, bridgelink.AnalysisType.CONTINUOUS, bridgelink.AnalysisType.ENVELOPE]
   result_types = [bridgelink.AnalysisResultsType.CUMULATIVE, bridgelink.AnalysisResultsType.INCREMENTAL]
   graphModes = [bridgelink.AnalysisResultsGraphMode.LOADING,bridgelink.AnalysisResultsGraphMode.INTERVAL]
   analysis_results_graph.select_girder(girderKey)
   for mode in graphModes: # iterate over each graph mode
      analysis_results_graph.graph_mode = mode
      for actionType in actionTypes: # iterate over each action type
         analysis_results_graph.action_type = actionType
         graph_type_count = analysis_results_graph.graph_type_count
         for graphType in range(0,graph_type_count): # iterate over each graph type for the current action type
            analysis_results_graph.select_graph_type_by_index(graphType)
            graph_count = analysis_results_graph.graph_count # get the number of graphs for the current graph type
            graphs_to_select = list(range(0,graph_count)) # create a list of graphs to select (select all)
            analysis_results_graph.select_graphs_by_index(graphs_to_select) # select the graphs
            for analysis_type in analysis_types:
               analysis_results_graph.analysis_type = analysis_type 
               for results_type in result_types:
                  analysis_results_graph.results_type = results_type
                  if actionType == bridgelink.ActionType.STRESS:
                     analysis_results_graph.select_stress_location(bridgelink.StressLocation.TOP_GIRDER,False)
                     analysis_results_graph.select_stress_location(bridgelink.StressLocation.BOTTOM_GIRDER,False)
                     analysis_results_graph.select_stress_location(bridgelink.StressLocation.TOP_GIRDER,True)
                     analysis_results_graph.select_stress_location(bridgelink.StressLocation.BOTTOM_GIRDER,True)
##################################################################

pgsuper = bridgelink.get_pgsuper()

analysis_results_graph = pgsuper.views.create_graph_view_by_name("Analysis Results - After Erection")

## plot a specific graph
#girderKey = bridgelink.GirderKey(bridgelink.ALL_GROUPS,0)
#analysis_results_graph.select_girder(girderKey)
#analysis_results_graph.graph_mode = bridgelink.AnalysisResultsGraphMode.INTERVAL
#analysis_results_graph.action_type = bridgelink.ActionType.MOMENT
#analysis_results_graph.select_graph_type_by_name("Min Moment Capacity")
#graph_count = analysis_results_graph.graph_count # get the number of graphs for the current graph type
#graphs_to_select = list(range(0,graph_count)) # create a list of graphs to select (select all)
#analysis_results_graph.select_graphs_by_index(graphs_to_select) # select the graphs

# create all graphs for each girder line
nGirderLines = pgsuper.bridge.girderline_count
g = list()
g.append(0)
g.append(nGirderLines)
#for girder_line in range(0,nGirderLines):
for girder_line in g: # actually just doing first and last girder lines
   girderKey = bridgelink.GirderKey(bridgelink.ALL_GROUPS,girder_line)
   CreateGraphs(girderKey)

# create all graphs for each individual girder
nGroups = pgsuper.bridge.girder_group_count;
if 1 < nGroups: # if there is only one group, then no need to do this since it is exactly the same as above
    for group in range(0,nGroups):
       nGirders = pgsuper.bridge.get_girder_count(group)
       girders = list()
       girders.append(0)
       girders.append(nGirders-1)
       #for girder in range(0,nGirders):
       for girder in girders: # actually doing only first and last girder
             girderKey = bridgelink.GirderKey(group,girder)
             CreateGraphs(girderKey)
