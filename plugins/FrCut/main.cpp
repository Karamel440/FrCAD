#include "main.h"

#include "CutController.h"

void FrCutMain() {
    std::vector<FrPolyline> lines;

    for (auto& line : FrDbCurrent().entities<FrPolyline>()) {
        if (line.layer().name() == L"18_Зарамочное оформление" &&
            line.color() == 2)
            lines.push_back(std::move(line));
    }

    auto db = FrDbCurrent();

    CutController controller{db};

    controller.setBoundary(std::move(lines.at(0)));

    controller.exec();
}