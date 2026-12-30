#pragma once
#include <AgentTools.h>

#include <IFace\Bridge.h>
#include <optional>
#include <tuple>
#include <utility>
#include <vector>

class CPyBridge
{
public:
   void Init(std::weak_ptr<WBFL::EAF::Broker> pBroker);
   void Reset();

   bool HasAsymmetricGirders() const;
   bool HasTiltedGirders() const;
   Float64 GetAlignmentOffset() const;
   Float64 GetLength() const;
   Float64 GetNominalSpanLength(SpanIndexType spanIdx) const;
   SpanIndexType GetSpanCount() const;
   PierIndexType GetPierCount() const;
   SupportIndexType GetTemporarySupportCount() const;
   GroupIndexType GetGirderGroupCount() const;
   GirderIndexType GetGirderlineCount() const;
   GirderIndexType GetGirderCount(GroupIndexType grpIdx) const;
   GirderIndexType GetGirderCountBySpan(SpanIndexType spanIdx) const;
   PierIndexType GetGirderGroupStartPier(GroupIndexType grpIdx) const;
   PierIndexType GetGirderGroupEndPier(GroupIndexType grpIdx) const;
   SpanIndexType GetGirderGroupStartSpan(GroupIndexType grpIdx) const;
   SpanIndexType GetGirderGroupEndSpan(GroupIndexType grpIdx) const;
   GroupIndexType GetGirderGroupIndex(SpanIndexType spanIdx) const;

   Float64 GetSpanLength(const CSpanKey& spanKey) const;
   Float64 GetFullSpanLength(const CSpanKey& spanKey) const;
   Float64 GetGirderlineLength(GirderIndexType gdrLineIdx) const;
   Float64 GetGirderLayoutLength(const CGirderKey& girderKey) const;
   Float64 GetGirderSpanLength(const CGirderKey& girderKey) const;
   Float64 GetGirderLength(const CGirderKey& girderKey) const;
   Float64 GetCantileverLength(const CSpanKey& spanKey, pgsTypes::MemberEndType endType) const;

   SegmentIndexType GetSegmentCount(const CGirderKey& girderKey) const;
   Float64 GetSegmentLength(const CSegmentKey& segmentKey) const;
   Float64 GetSegmentSpanLength(const CSegmentKey& segmentKey) const;
   Float64 GetSegmentLayoutLength(const CSegmentKey& segmentKey) const;
   Float64 GetSegmentFramingLength(const CSegmentKey& segmentKey) const;
   Float64 GetSegmentPlanLength(const CSegmentKey& segmentKey) const;
   Float64 GetSegmentStartEndDistance(const CSegmentKey& segmentKey) const;
   Float64 GetSegmentEndEndDistance(const CSegmentKey& segmentKey) const;
   Float64 GetSegmentStartBearingOffset(const CSegmentKey& segmentKey) const;
   Float64 GetSegmentEndBearingOffset(const CSegmentKey& segmentKey) const;
   Float64 GetSegmentStartSupportWidth(const CSegmentKey& segmentKey) const;
   Float64 GetSegmentEndSupportWidth(const CSegmentKey& segmentKey) const;
   bool ModelCantilever(const CSegmentKey& segmentKey,pgsTypes::MemberEndType endType) const;
   Float64 GetSegmentSlope(const CSegmentKey& segmentKey) const;
   Float64 GetSlabOffset(const CSegmentKey& segmentKey, pgsTypes::MemberEndType end) const;
   Float64 GetElevationAdjustment(IntervalIndexType intervalIdx, const pgsPointOfInterest& poi) const;
   Float64 GetRotationAdjustment(IntervalIndexType intervalIdx, const pgsPointOfInterest& poi) const;
   Float64 GetCLPierToCLBearingDistance(const CSegmentKey& segmentKey, pgsTypes::MemberEndType endType, pgsTypes::MeasurementType measure) const;
   Float64 GetCLPierToSegmentEndDistance(const CSegmentKey& segmentKey, pgsTypes::MemberEndType endType, pgsTypes::MeasurementType measure) const;
   // Directions and angles are wbfl.cogo.Direction and wbfl.cogo.Angle, and points are wbfl.geometry.Point2d in Python
   WBFL::COGO::Direction GetSegmentBearing(const CSegmentKey& segmentKey) const;
   WBFL::COGO::Direction GetSegmentNormal(const CSegmentKey& segmentKey) const;
   WBFL::COGO::Angle GetSegmentAngle(const CSegmentKey& segmentKey, pgsTypes::MemberEndType endType) const;
   WBFL::COGO::Angle GetSegmentSkewAngle(const CSegmentKey& segmentKey, pgsTypes::MemberEndType endType) const;
   CSegmentKey GetSegmentAtPier(PierIndexType pierIdx, const CGirderKey& girderKey) const;
   std::pair<SpanIndexType, SpanIndexType> GetSpansForSegment(const CSegmentKey& segmentKey) const; ///< start and end span
   Float64 GetSegmentOffset(const CSegmentKey& segmentKey, Float64 station) const;
   WBFL::Geometry::Point2d GetPoint(const CSegmentKey& segmentKey, Float64 Xpoi, pgsTypes::PlanCoordinateType pcType) const;
   WBFL::Geometry::Point2d GetPoint(const pgsPointOfInterest& poi, pgsTypes::PlanCoordinateType pcType) const;
   std::pair<Float64, Float64> GetStationAndOffset(const CSegmentKey& segmentKey, Float64 Xpoi) const;
   std::pair<Float64, Float64> GetStationAndOffset(const pgsPointOfInterest& poi) const;
   std::optional<WBFL::Geometry::Point2d> GetSegmentPierIntersection(const CSegmentKey& segmentKey, PierIndexType pierIdx, pgsTypes::PlanCoordinateType pcType) const;
   std::optional<WBFL::Geometry::Point2d> GetSegmentTempSupportIntersection(const CSegmentKey& segmentKey, SupportIndexType tsIdx, pgsTypes::PlanCoordinateType pcType) const;
   bool IsInteriorGirder(const CGirderKey& girderKey) const;
   bool IsExteriorGirder(const CGirderKey& girderKey) const;
   bool IsLeftExteriorGirder(const CGirderKey& girderKey) const;
   bool IsRightExteriorGirder(const CGirderKey& girderKey) const;
   bool IsObtuseCorner(const CSpanKey& spanKey, pgsTypes::MemberEndType endType) const;
   bool AreGirderTopFlangesRoughened(const CSegmentKey& segmentKey) const;
   std::optional<SpanIndexType> GetSpan(Float64 station) const;
   std::pair<Float64, Float64> GetDistanceBetweenGirders(const pgsPointOfInterest& poi) const;  ///< left and right
   std::pair<Float64, Float64> GetBottomFlangeClearance(const pgsPointOfInterest& poi) const;   ///< left and right
   std::vector<std::tuple<GirderIndexType, GirderIndexType, Float64>> GetGirderSpacing(Float64 station) const; ///< first girder, last girder, spacing
   std::vector<Float64> GetGirderSpacing(SpanIndexType spanIdx, Float64 Xspan) const;
   std::vector<Float64> GetGirderSpacing(PierIndexType pierIdx, pgsTypes::PierFaceType pierFace, pgsTypes::MeasurementLocation measureLocation, pgsTypes::MeasurementType measureType) const;
   Float64 GetGirderOffset(GirderIndexType gdrIdx, PierIndexType pierIdx, pgsTypes::PierFaceType pierFace, pgsTypes::OffsetMeasurementType offsetMeasureDatum) const;
   std::pair<Float64, Float64> GetSpacingAlongGirder(const CGirderKey& girderKey, Float64 Xg) const; ///< left and right
   std::pair<Float64, Float64> GetSpacingAlongGirder(const pgsPointOfInterest& poi) const;           ///< left and right

private:
   std::weak_ptr<IBridge> m_pBridge;
}; 
