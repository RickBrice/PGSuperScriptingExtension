# Intervals, strand geometry, stress points and analysis results for the first girder at midspan, from the
# open project. Points come back as wbfl.geometry.Point2d and shears as wbfl.system.SectionValue
# (WBFL's own Python bindings, pyWBFL). Values are in SI units (m, N, Pa).
import bridgelink as bl
from wbfl.geometry import Point2d
from wbfl.system import SectionValue

pgsuper = bl.get_pgsuper()
intervals = pgsuper.intervals

print("Intervals:")
for i in range(intervals.count):
    print(f"  {i}: {intervals.description(i)}")

segment = bl.SegmentKey(0, 0, 0)
release = intervals.prestress_release_interval(segment)
live_load = intervals.live_load_interval
print("release interval:", release, " live load interval:", live_load, " overlay interval:", intervals.overlay_interval)

pois = pgsuper.points_of_interest.get_points_of_interest(segment)
poi = pois[len(pois) // 2]
print(f"POI {poi.distance_from_start:.3f} m from the start of {poi.segment_key}")

# strand geometry: Point2d
strands = pgsuper.strand_geometry
e = strands.eccentricity(release, poi)
assert isinstance(e, Point2d)
print("strand eccentricity at release:", e)
print("strand CG:", strands.strand_cg(release, poi))
print("straight strands:", strands.strand_count(segment, bl.StrandType.STRAIGHT), " harped:", strands.strand_count(segment, bl.StrandType.HARPED))
print("girder bottom stress points:", pgsuper.section_properties.stress_points(release, poi, bl.StressLocation.BOTTOM_GIRDER))
print("segment ducts:", pgsuper.tendon_geometry.segment_duct_count(segment))

# analysis results
forces = pgsuper.product_forces
bat = forces.bridge_analysis_type(bl.Optimization.MAXIMIZE)
v = forces.shear(live_load, bl.ProductForceType.GIRDER, poi, bat)
assert isinstance(v, SectionValue)
print("girder self-weight shear:", v, " left/right:", v.left, v.right)
print("girder self-weight moment:", forces.moment(live_load, bl.ProductForceType.GIRDER, poi, bat))
print("girder self-weight stress (top, bottom):", forces.stress(live_load, bl.ProductForceType.GIRDER, poi, bat))
print("design live load moment (min, max):", forces.live_load_moment(live_load, bl.LiveLoadType.DESIGN, poi, bat))
print("design live load shear (min, max):", forces.live_load_shear(live_load, bl.LiveLoadType.DESIGN, poi, bat))

print("DC moment:", pgsuper.combined_forces.moment(live_load, bl.LoadCombination.DC, poi, bat))
v_min, v_max = pgsuper.limit_state_forces.shear(live_load, bl.LimitState.STRENGTH_I, poi, bat)
print("Strength I shear (min, max):", v_min, v_max, " max |V|:", max(abs(v_max.left), abs(v_max.right)))
print("Strength I moment (min, max):", pgsuper.limit_state_forces.moment(live_load, bl.LimitState.STRENGTH_I, poi, bat))

print("analysis results work")
