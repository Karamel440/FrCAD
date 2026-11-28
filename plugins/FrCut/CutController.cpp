#include "CutController.h"

#include <FrOutput.h>
#include <FrText.h>
#include <FrBlockReference.h>
#include <Open.h>

#include <vector>

void CutController::setBoundary(FrPolyline line) {
    boundary_ = std::move(line);
}

void CutController::setArchive(const fs::path& path) { archive_ = path; }

void CutController::exec() {
    auto plines = db_.entities<FrPolyline>();
    auto texts = db_.entities<FrText>();
    auto blocks = db_.entities<FrBlockReference>();

    for (auto& line : plines) {
        if (line.id() == boundary_->id()) continue;

        auto params = line.intersectWith(*boundary_);

        std::vector<FrCurve> pieces;

        if (!params.empty()) pieces = line.split(params);

        if (pieces.empty()) {
            auto mid = line.pointAtDistance(line.length() / 2.0);

            if (!boundary_->contains(mid)) line.erase();

            continue;
        }

        for (auto& piece : pieces) {
            auto mid = piece.pointAtDistance(piece.length() / 2.0);

            if (boundary_->contains(mid)) db_.append(piece);
        }
    }
    
    for (auto& text : texts) {
        if (!boundary_->contains(text.position())) text.erase();
    }

    for (auto& block : blocks) {
        if (!boundary_->contains(block.position())) block.erase();
    }
}
