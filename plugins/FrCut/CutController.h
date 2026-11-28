#pragma once
#include <filesystem>
#include <FrPolyline.h>
#include <FrDatabase.h>
#include <optional>

namespace fs = std::filesystem;

class CutController {
    fs::path archive_;
    std::optional<FrPolyline> boundary_;
    FrRefDatabase db_;

    public:
    CutController(FrRefDatabase& db) : db_(db) {}

    void setBoundary(FrPolyline line);
    void setArchive(const fs::path& path);
    void exec();
};