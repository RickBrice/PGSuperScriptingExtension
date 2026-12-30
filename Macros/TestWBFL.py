# Checks that WBFL's own Python bindings (the wbfl package from pyWBFL) work inside BridgeLink.
# Build pyWBFL (same configuration as BridgeLink) first; the extension finds its build folder through ARPDIR.
# The results are printed to the Python Console.
import sys

import wbfl
from wbfl import cogo, geometry, units
from wbfl.system import WBFLError

print("wbfl package:", wbfl.__file__)
print("Python", sys.version.split()[0])

# units: 100 ft in meters
print("100 ft =", units.convert(100, units.Measure.FEET, units.Measure.METER), "m")

# geometry and cogo: a straight alignment northeast from the origin
alignment = cogo.Alignment()
alignment.add_element(cogo.PathSegment(0, 0, 100, 100))
alignment.reference_station = cogo.Station(1000)
point = alignment.locate_point(cogo.Station(1050), offset=5)
station, offset = alignment.station_and_offset(point)
print("point at station 10+50, 5 m right:", point)
print("back to station and offset:", units.StationFormat.SI.as_string(station.value), round(offset, 6))
print("bearing:", alignment.bearing(cogo.Station(1050)))

# WBFL errors arrive as wbfl.system.WBFLError
try:
    cogo.Model().measure_distance(1, 2)  # no such points
except WBFLError as e:
    print("WBFLError raised as expected:", e.reason)

print("wbfl works inside BridgeLink")
