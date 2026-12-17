#include "FrBlockReference.h"

#include "Open.h"

#include <numbers>
#include <utility>

FrBlockReference::FrBlockReference(std::shared_ptr<ObjectState> state)
    : FrEntity{std::move(state)} {}

void FrBlockReference::setPosition(AcGePoint3d point) {
    auto block = open(*this, AcDb::kForWrite);
    FrCheckStatus(block->setPosition(point), L"Ќе удалось установить позицию блока");
}

void FrBlockReference::setRotation(double degree) {
    auto block = open(*this, AcDb::kForWrite);
    const double radians = degree * std::numbers::pi / 180.0;
    FrCheckStatus(block->setRotation(radians), L"Ќе удалось установить поворот блока");
}

void FrBlockReference::setElevation(double units) {
    auto block = open(*this, AcDb::kForWrite);
    auto point = block->position();
    point.z = units;
    FrCheckStatus(block->setPosition(point), L"Ќе удалось установить высоту блока");
}

bool FrBlockReference::isReference() const {
    return space().isReference();
}

AcGePoint3d FrBlockReference::position() const {
    auto block = open(*this, AcDb::kForRead);
    return block->position();
}

FrSpace FrBlockReference::space() const {
    auto block = open(*this, AcDb::kForRead);
    return FrObject{block->blockTableRecord()}.as<FrSpace>();
}

double FrBlockReference::elevation() const {
    return position().z;
}
