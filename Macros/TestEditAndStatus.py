# Several changes as one Undo step, the Status Center, and bridge geometry, for the open project.
# The project is as before when the macro ends, but the edit is in the Undo list twice (the change, and the change back).
import bridgelink as bl
from wbfl.cogo import Direction
from wbfl.geometry import Point2d

pgsuper = bl.get_pgsuper()
losses = pgsuper.loss_parameters
before = (losses.ignore_creep_effects, losses.ignore_shrinkage_effects)

# both changes are one step in the Undo list
with pgsuper.edit("Test: other creep and shrinkage settings"):
    losses.ignore_creep_effects = not before[0]
    losses.ignore_shrinkage_effects = not before[1]
assert (losses.ignore_creep_effects, losses.ignore_shrinkage_effects) == (not before[0], not before[1])

with pgsuper.edit("Test: creep and shrinkage settings as before"):
    losses.ignore_creep_effects, losses.ignore_shrinkage_effects = before
assert (losses.ignore_creep_effects, losses.ignore_shrinkage_effects) == before

# an exception in the block puts everything back
try:
    with pgsuper.edit("Test: never in the Undo list"):
        losses.ignore_creep_effects = not before[0]
        raise ValueError("stop")
except ValueError:
    pass
assert losses.ignore_creep_effects == before[0]
print("edits work")

# the Status Center. Nothing is resolved or removed here
for item in pgsuper.status:
    print(f"{item.severity}: {item.rule}: {item.message}")
    print("   location:", item.location, " can be removed:", item.can_remove)
    for resolution in item.resolutions:
        print("   resolution:", resolution["id"], "-", resolution["title"], [i["name"] for i in resolution["inputs"]])

# library conflicts: change the choice and put it back
previous = bl.set_library_conflicts(bl.LibraryConflicts.KEEP_PROJECT)
assert bl.set_library_conflicts(previous) == bl.LibraryConflicts.KEEP_PROJECT

# geometry in plan: wbfl.cogo and wbfl.geometry types
bridge = pgsuper.bridge
segment = bl.SegmentKey(0, 0, 0)
bearing = bridge.get_segment_bearing(segment)
assert isinstance(bearing, Direction)
point = bridge.get_point(segment, 0.0, bl.PlanCoordinateType.GLOBAL)
assert isinstance(point, Point2d)
print("first segment: bearing", bearing, " start", point, " station and offset", bridge.get_station_and_offset(segment, 0.0))
print("skew angle at the start:", bridge.get_segment_skew_angle(segment, bl.MemberEndType.START))
print("girder spacing at pier 0:", bridge.get_girder_spacing_at_pier(0, bl.PierFace.AHEAD, bl.MeasurementLocation.AT_PIER_LINE, bl.MeasurementType.NORMAL_TO_ITEM))

print("edit, status and geometry work")
