#include "stdafx.h"
#include "PyPointOfInterestTypes.h"

#include "PyPointOfInterest.h"

void export_point_of_interest_types(py::module_& m)
{
   py::class_<CPyPointOfInterest>(m, "PointsOfInterest")
      .def("get_points_of_interest", &CPyPointOfInterest::GetPointsOfInterest, py::arg("segment_key"))
      .def("get_span_points_of_interest", &CPyPointOfInterest::GetSpanPointsOfInterest, py::arg("span_key"))
      ;
}
