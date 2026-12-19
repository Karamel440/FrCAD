#pragma once
#include <FrPolyline.h>
#include <FrHatch.h>
#include <FrDatabase.h>

inline void FrJigTest() {
    
    auto db = FrDbCurrent();
    FrPolyline line;

    line.addVertex({0,0,0});
    line.addVertex({0, 10, 0});
    line.addVertex({10, 10, 0});
    line.addVertex({10, 0, 0});
    line.setClose();

    FrHatch hatch(line);
    hatch.evaluate();

    db.append(hatch);

    FrPolyline poly;
    poly.addVertex({2, 2, 0});
    poly.addVertex({2, 5, 0});
    poly.addVertex({5, 5, 0});
    poly.addVertex({12,12, 0});
    poly.setClose();
    hatch.setColor(255);
    hatch.addLoop(poly);

    line.setColor(7);
    poly.setColor(7);

    db.append(line);
    db.append(poly);

    FrLayer layerHatch(L"Заливка");

    db.append(layerHatch);
    hatch.setLayer(layerHatch);
    line.setLayer(layerHatch);
    poly.setLayer(layerHatch);
}
