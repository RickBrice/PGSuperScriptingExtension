#include "stdafx.h"
#include "PyBridge.h"

void CPyBridge::Init(std::weak_ptr<WBFL::EAF::Broker> pBroker)
{
   auto broker = pBroker.lock();
   m_pBridge = broker->FindInterface<IBridge>(IID_IBridge);
}

void CPyBridge::Reset()
{
   m_pBridge.reset();
}

bool CPyBridge::HasAsymmetricGirders() const
{
   return Lock(m_pBridge)->HasAsymmetricGirders();
}

bool CPyBridge::HasTiltedGirders() const
{
   return Lock(m_pBridge)->HasTiltedGirders();
}

Float64 CPyBridge::GetAlignmentOffset() const
{
   return Lock(m_pBridge)->GetAlignmentOffset();
}

Float64 CPyBridge::GetLength() const
{
   return Lock(m_pBridge)->GetLength();
}

Float64 CPyBridge::GetNominalSpanLength(SpanIndexType spanIdx) const
{
   return Lock(m_pBridge)->GetSpanLength(spanIdx);
}

SpanIndexType CPyBridge::GetSpanCount() const
{
   return Lock(m_pBridge)->GetSpanCount();
}

PierIndexType CPyBridge::GetPierCount() const
{
   return Lock(m_pBridge)->GetPierCount();
}

SupportIndexType CPyBridge::GetTemporarySupportCount() const
{
   return Lock(m_pBridge)->GetTemporarySupportCount();
}

GroupIndexType CPyBridge::GetGirderGroupCount() const
{
   return Lock(m_pBridge)->GetGirderGroupCount();
}

GirderIndexType CPyBridge::GetGirderlineCount() const
{
   return Lock(m_pBridge)->GetGirderlineCount();
}

GirderIndexType CPyBridge::GetGirderCount(GroupIndexType grpIdx) const
{
   return Lock(m_pBridge)->GetGirderCount(grpIdx);
}

GirderIndexType CPyBridge::GetGirderCountBySpan(SpanIndexType spanIdx) const
{
   return Lock(m_pBridge)->GetGirderCountBySpan(spanIdx);
}

PierIndexType CPyBridge::GetGirderGroupStartPier(GroupIndexType grpIdx) const
{
   return Lock(m_pBridge)->GetGirderGroupStartPier(grpIdx);
}

PierIndexType CPyBridge::GetGirderGroupEndPier(GroupIndexType grpIdx) const
{
   return Lock(m_pBridge)->GetGirderGroupEndPier(grpIdx);
}

SpanIndexType CPyBridge::GetGirderGroupStartSpan(GroupIndexType grpIdx) const
{
   return Lock(m_pBridge)->GetGirderGroupStartSpan(grpIdx);
}

SpanIndexType CPyBridge::GetGirderGroupEndSpan(GroupIndexType grpIdx) const
{
   return Lock(m_pBridge)->GetGirderGroupEndSpan(grpIdx);
}

GroupIndexType CPyBridge::GetGirderGroupIndex(SpanIndexType spanIdx) const
{
   return Lock(m_pBridge)->GetGirderGroupIndex(spanIdx);
}

Float64 CPyBridge::GetSpanLength(const CSpanKey& spanKey) const
{
   return Lock(m_pBridge)->GetSpanLength(spanKey);
}

Float64 CPyBridge::GetFullSpanLength(const CSpanKey& spanKey) const
{
   return Lock(m_pBridge)->GetFullSpanLength(spanKey);
}

Float64 CPyBridge::GetGirderlineLength(GirderIndexType gdrLineIdx) const
{
   return Lock(m_pBridge)->GetGirderlineLength(gdrLineIdx);
}

Float64 CPyBridge::GetGirderLayoutLength(const CGirderKey& girderKey) const
{
   return Lock(m_pBridge)->GetGirderLayoutLength(girderKey);
}

Float64 CPyBridge::GetGirderSpanLength(const CGirderKey& girderKey) const
{
   return Lock(m_pBridge)->GetGirderSpanLength(girderKey);
}

Float64 CPyBridge::GetGirderLength(const CGirderKey& girderKey) const
{
   return Lock(m_pBridge)->GetGirderLength(girderKey);
}

Float64 CPyBridge::GetCantileverLength(const CSpanKey& spanKey, pgsTypes::MemberEndType endType) const
{
   return Lock(m_pBridge)->GetCantileverLength(spanKey, endType);
}

SegmentIndexType CPyBridge::GetSegmentCount(const CGirderKey& girderKey) const
{
	return Lock(m_pBridge)->GetSegmentCount(girderKey);
}

Float64 CPyBridge::GetSegmentLength(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentLength(segmentKey);
}

Float64 CPyBridge::GetSegmentSpanLength(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentSpanLength(segmentKey);
}

Float64 CPyBridge::GetSegmentLayoutLength(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentLayoutLength(segmentKey);
}

Float64 CPyBridge::GetSegmentFramingLength(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentFramingLength(segmentKey);
}

Float64 CPyBridge::GetSegmentPlanLength(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentPlanLength(segmentKey);
}

Float64 CPyBridge::GetSegmentStartEndDistance(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentStartEndDistance(segmentKey);
}

Float64 CPyBridge::GetSegmentEndEndDistance(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentEndEndDistance(segmentKey);
}

Float64 CPyBridge::GetSegmentStartBearingOffset(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentStartBearingOffset(segmentKey);
}

Float64 CPyBridge::GetSegmentEndBearingOffset(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentEndBearingOffset(segmentKey);
}

Float64 CPyBridge::GetSegmentStartSupportWidth(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentStartSupportLength(segmentKey);
}

Float64 CPyBridge::GetSegmentEndSupportWidth(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentEndSupportLength(segmentKey);
}

bool CPyBridge::ModelCantilever(const CSegmentKey& segmentKey, pgsTypes::MemberEndType endType) const
{
   bool bLeft, bRight;
   Lock(m_pBridge)->ModelCantilevers(segmentKey, &bLeft, &bRight);
   return (endType == pgsTypes::metStart ? bLeft : bRight);
}

Float64 CPyBridge::GetSegmentSlope(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentSlope(segmentKey);
}

Float64 CPyBridge::GetSlabOffset(const CSegmentKey& segmentKey, pgsTypes::MemberEndType end) const
{
   return Lock(m_pBridge)->GetSlabOffset(segmentKey,end);
}

Float64 CPyBridge::GetElevationAdjustment(IntervalIndexType intervalIdx, const pgsPointOfInterest& poi) const
{
   return Lock(m_pBridge)->GetElevationAdjustment(intervalIdx, poi);
}

Float64 CPyBridge::GetRotationAdjustment(IntervalIndexType intervalIdx, const pgsPointOfInterest& poi) const
{
   return Lock(m_pBridge)->GetRotationAdjustment(intervalIdx, poi);
}

Float64 CPyBridge::GetCLPierToCLBearingDistance(const CSegmentKey& segmentKey, pgsTypes::MemberEndType endType, pgsTypes::MeasurementType measure) const
{
   return Lock(m_pBridge)->GetCLPierToCLBearingDistance(segmentKey, endType, measure);
}

Float64 CPyBridge::GetCLPierToSegmentEndDistance(const CSegmentKey& segmentKey, pgsTypes::MemberEndType endType, pgsTypes::MeasurementType measure) const
{
   return Lock(m_pBridge)->GetCLPierToSegmentEndDistance(segmentKey, endType, measure);
}

WBFL::COGO::Direction CPyBridge::GetSegmentBearing(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentBearing(segmentKey);
}

WBFL::COGO::Direction CPyBridge::GetSegmentNormal(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->GetSegmentNormal(segmentKey);
}

WBFL::COGO::Angle CPyBridge::GetSegmentAngle(const CSegmentKey& segmentKey, pgsTypes::MemberEndType endType) const
{
   return Lock(m_pBridge)->GetSegmentAngle(segmentKey, endType);
}

WBFL::COGO::Angle CPyBridge::GetSegmentSkewAngle(const CSegmentKey& segmentKey, pgsTypes::MemberEndType endType) const
{
   return Lock(m_pBridge)->GetSegmentSkewAngle(segmentKey, endType);
}

CSegmentKey CPyBridge::GetSegmentAtPier(PierIndexType pierIdx, const CGirderKey& girderKey) const
{
   return Lock(m_pBridge)->GetSegmentAtPier(pierIdx, girderKey);
}

std::pair<SpanIndexType, SpanIndexType> CPyBridge::GetSpansForSegment(const CSegmentKey& segmentKey) const
{
   std::pair<SpanIndexType, SpanIndexType> result;
   Lock(m_pBridge)->GetSpansForSegment(segmentKey, &result.first, &result.second);
   return result;
}

Float64 CPyBridge::GetSegmentOffset(const CSegmentKey& segmentKey, Float64 station) const
{
   return Lock(m_pBridge)->GetSegmentOffset(segmentKey, station);
}

WBFL::Geometry::Point2d CPyBridge::GetPoint(const CSegmentKey& segmentKey, Float64 Xpoi, pgsTypes::PlanCoordinateType pcType) const
{
   return Lock(m_pBridge)->GetPoint(segmentKey, Xpoi, pcType);
}

WBFL::Geometry::Point2d CPyBridge::GetPoint(const pgsPointOfInterest& poi, pgsTypes::PlanCoordinateType pcType) const
{
   return Lock(m_pBridge)->GetPoint(poi, pcType);
}

std::pair<Float64, Float64> CPyBridge::GetStationAndOffset(const CSegmentKey& segmentKey, Float64 Xpoi) const
{
   std::pair<Float64, Float64> result;
   Lock(m_pBridge)->GetStationAndOffset(segmentKey, Xpoi, &result.first, &result.second);
   return result;
}

std::pair<Float64, Float64> CPyBridge::GetStationAndOffset(const pgsPointOfInterest& poi) const
{
   std::pair<Float64, Float64> result;
   Lock(m_pBridge)->GetStationAndOffset(poi, &result.first, &result.second);
   return result;
}

std::optional<WBFL::Geometry::Point2d> CPyBridge::GetSegmentPierIntersection(const CSegmentKey& segmentKey, PierIndexType pierIdx, pgsTypes::PlanCoordinateType pcType) const
{
   return Lock(m_pBridge)->GetSegmentPierIntersection(segmentKey, pierIdx, pcType);
}

std::optional<WBFL::Geometry::Point2d> CPyBridge::GetSegmentTempSupportIntersection(const CSegmentKey& segmentKey, SupportIndexType tsIdx, pgsTypes::PlanCoordinateType pcType) const
{
   return Lock(m_pBridge)->GetSegmentTempSupportIntersection(segmentKey, tsIdx, pcType);
}

bool CPyBridge::IsInteriorGirder(const CGirderKey& girderKey) const
{
   return Lock(m_pBridge)->IsInteriorGirder(girderKey);
}

bool CPyBridge::IsExteriorGirder(const CGirderKey& girderKey) const
{
   return Lock(m_pBridge)->IsExteriorGirder(girderKey);
}

bool CPyBridge::IsLeftExteriorGirder(const CGirderKey& girderKey) const
{
   return Lock(m_pBridge)->IsLeftExteriorGirder(girderKey);
}

bool CPyBridge::IsRightExteriorGirder(const CGirderKey& girderKey) const
{
   return Lock(m_pBridge)->IsRightExteriorGirder(girderKey);
}

bool CPyBridge::IsObtuseCorner(const CSpanKey& spanKey, pgsTypes::MemberEndType endType) const
{
   return Lock(m_pBridge)->IsObtuseCorner(spanKey, endType);
}

bool CPyBridge::AreGirderTopFlangesRoughened(const CSegmentKey& segmentKey) const
{
   return Lock(m_pBridge)->AreGirderTopFlangesRoughened(segmentKey);
}

std::optional<SpanIndexType> CPyBridge::GetSpan(Float64 station) const
{
   return Lock(m_pBridge)->GetSpan(station);
}

std::pair<Float64, Float64> CPyBridge::GetDistanceBetweenGirders(const pgsPointOfInterest& poi) const
{
   std::pair<Float64, Float64> result;
   Lock(m_pBridge)->GetDistanceBetweenGirders(poi, &result.first, &result.second);
   return result;
}

std::pair<Float64, Float64> CPyBridge::GetBottomFlangeClearance(const pgsPointOfInterest& poi) const
{
   std::pair<Float64, Float64> result;
   Lock(m_pBridge)->GetBottomFlangeClearance(poi, &result.first, &result.second);
   return result;
}

std::vector<std::tuple<GirderIndexType, GirderIndexType, Float64>> CPyBridge::GetGirderSpacing(Float64 station) const
{
   std::vector<std::tuple<GirderIndexType, GirderIndexType, Float64>> spaces;
   for (const auto& space : Lock(m_pBridge)->GetGirderSpacing(station))
   {
      spaces.emplace_back(space.firstGdrIdx, space.lastGdrIdx, space.spacing);
   }
   return spaces;
}

std::vector<Float64> CPyBridge::GetGirderSpacing(SpanIndexType spanIdx, Float64 Xspan) const
{
   return Lock(m_pBridge)->GetGirderSpacing(spanIdx, Xspan);
}

std::vector<Float64> CPyBridge::GetGirderSpacing(PierIndexType pierIdx, pgsTypes::PierFaceType pierFace, pgsTypes::MeasurementLocation measureLocation, pgsTypes::MeasurementType measureType) const
{
   return Lock(m_pBridge)->GetGirderSpacing(pierIdx, pierFace, measureLocation, measureType);
}

Float64 CPyBridge::GetGirderOffset(GirderIndexType gdrIdx, PierIndexType pierIdx, pgsTypes::PierFaceType pierFace, pgsTypes::OffsetMeasurementType offsetMeasureDatum) const
{
   return Lock(m_pBridge)->GetGirderOffset(gdrIdx, pierIdx, pierFace, offsetMeasureDatum);
}

std::pair<Float64, Float64> CPyBridge::GetSpacingAlongGirder(const CGirderKey& girderKey, Float64 Xg) const
{
   std::pair<Float64, Float64> result;
   Lock(m_pBridge)->GetSpacingAlongGirder(girderKey, Xg, &result.first, &result.second);
   return result;
}

std::pair<Float64, Float64> CPyBridge::GetSpacingAlongGirder(const pgsPointOfInterest& poi) const
{
   std::pair<Float64, Float64> result;
   Lock(m_pBridge)->GetSpacingAlongGirder(poi, &result.first, &result.second);
   return result;
}
