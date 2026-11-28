#include "CutController.h"

#include <FrBlockReference.h>
#include <FrOutput.h>
#include <FrText.h>
#include <Open.h>

#include <vector>

void CutController::setBoundary(FrPolyline line) {
    boundary_ = std::move(line);
}

void CutController::setArchive(const fs::path& path) { archive_ = path; }

void CutController::exec() {
    auto ents = db_.entities<FrEntity>();

    for (auto& ent : ents) {
        if (ent.is<FrPolyline>()) {
            auto line = ent.as<FrPolyline>();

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
        } else if (ent.is<FrText>()) {
            auto text = ent.as<FrText>();
            if (!boundary_->contains(text.position())) text.erase();
        } else if (ent.is<FrBlockReference>()) {
            auto block = ent.as<FrBlockReference>();
            if (!boundary_->contains(block.position())) block.erase();
        }
    }
}
