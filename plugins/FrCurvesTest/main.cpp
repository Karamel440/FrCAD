#include "main.h"

#include <FrOutput.h>
#include <FrPolyline.h>
#include <FrSelection.h>
#include <FrText.h>

void FrTestSegments() {
    auto selected = FrSelect<FrPolyline>();
    if (selected.empty()) return;

    auto& boundary = selected.front();

    auto db = FrDbCurrent();
    auto polylines = db.modelSpace().entities<FrPolyline>();

    for (auto& polyline : polylines) {
        if (polyline.id() == boundary.id()) continue;

        auto params = polyline.intersectWith(boundary);
        if (params.empty()) continue;

        std::sort(params.begin(), params.end());

        const double start = polyline.startParameter();
        const double end = polyline.endParameter();

        acutPrintf(L"\nДиапазон кривой: %.12f - %.12f", start, end);

        for (double param : params) {
            acutPrintf(L"\nПараметр: %.12f", param);
        }

        auto segments = polyline.split(params);

        for (auto& segment : segments) db.append(segment);
    }
}