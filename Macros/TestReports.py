import bridgelink
pgsuper = bridgelink.get_pgsuper()

nReports = pgsuper.reports.count

for i in range(0,nReports):
   pgsuper.views.create_report(i,False)



