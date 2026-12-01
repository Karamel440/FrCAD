#include "FrHatch.h"

#include <FrPolyline.h>
#include <Open.h>

#include <stdexcept>

#include "dbhatch.h"

FrHatch::FrHatch() : FrEntity{std::make_unique<AcDbHatch>()} {
    setHatch(L"SOLID");
}

FrHatch::FrHatch(const FrCurve& curve) : FrHatch() { addLoop(curve); }

void FrHatch::setHatch(const std::wstring& name) {
    auto hatch = open<>(*this, AcDb::kForWrite);

    FrCheckStatus(hatch->setPattern(AcDbHatch::kPreDefined, name.c_str()),
                  L"Не удалось поставить паттерн штриховки");

    if (hatch->numLoops() > 0) {
        FrCheckStatus(hatch->evaluateHatch(),
                      L"Не удалось пересчитать штриховку");
    }
}

void FrHatch::evaluate() {
    auto hatch = open<>(*this, AcDb::kForWrite);

    FrCheckStatus(hatch->evaluateHatch(), L"Не удалось пересчитать штриховку");
}

void FrHatch::addLoop(const FrCurve& loop) {
    auto hatch = open<>(*this, AcDb::kForWrite);

    if (loop.isInDatabase()) {
        AcDbObjectIdArray ids;
        ids.append(loop.id());

        FrCheckStatus(hatch->appendLoop(AcDbHatch::kDefault, ids),
                      L"Не удалось добавить контур в штриховку");
    } else {
        if (!loop.is<FrPolyline>())
            throw std::invalid_argument("Unsupported curve type");

        auto line = loop.as<FrPolyline>();
        auto poly = open<>(line, AcDb::kForRead);

        if (!poly->isClosed() || poly->numVerts() < 2)
            throw std::invalid_argument("Invalid polyline boundary");

        AcGePoint2dArray vertices;
        AcGeDoubleArray bulges;

        for (unsigned int i = 0; i < poly->numVerts(); ++i) {
            AcGePoint2d point;
            double bulge = 0.0;

            poly->getPointAt(i, point);
            poly->getBulgeAt(i, bulge);

            vertices.append(point);
            bulges.append(bulge);
        }

        vertices.append(vertices[0]);
        bulges.append(0.0);

        FrCheckStatus(hatch->appendLoop(AcDbHatch::kDefault, vertices, bulges),
                      L"Не удалось добавить контур в штриховку");
    }

    FrCheckStatus(hatch->evaluateHatch(), L"Не удалось пересчитать штриховку");
}
