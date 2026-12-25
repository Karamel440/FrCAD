#include "FrLayer.h"

#include <Open.h>

#include <utility>

FrLayer::FrLayer(std::shared_ptr<ObjectState> state)
    : FrObject{std::move(state)} {}

FrLayer::FrLayer(const std::wstring& name)
    : FrObject{std::make_unique<AcDbLayerTableRecord>()} {
    setName(name);
}

std::wstring FrLayer::name() const {
    auto layer = open(*this, AcDb::kForRead);

    Acad::ErrorStatus status;
    const auto name = layer->name(&status);
    FrCheckStatus(status, L"Не удалось получить имя слоя");

    return name.kACharPtr();
}

void FrLayer::setName(const std::wstring& name) {
    auto layer = open(*this, AcDb::kForWrite);
    FrCheckStatus(layer->setName(name.c_str()), L"Не удалось задать имя слоя");
}

int FrLayer::color() const {
    auto layer = open(*this, AcDb::kForRead);
    return layer->color().colorIndex();
}

void FrLayer::setColor(int index) {
    if (index < 1 || index > 255) {
        throw FrException{L"Индекс цвета слоя должен быть от 1 до 255"};
    }

    AcCmColor color;
    FrCheckStatus(color.setColorIndex(static_cast<Adesk::UInt16>(index)),
                  L"Не удалось задать индекс цвета слоя");

    auto layer = open(*this, AcDb::kForWrite);
    layer->setColor(color);
}

bool FrLayer::isCurrent() const {
    const auto layerId = id();
    return !layerId.isNull() && layerId == layerId.database()->clayer();
}

bool FrLayer::isReference() const {
    auto layer = open(*this, AcDb::kForRead);

	return layer->isDependent();
}

bool FrLayer::isZeroLayer() const {
    if (!isInDatabase()) return false;

    const auto layerId = id();
    return layerId == layerId.database()->layerZero();
}

bool FrLayer::isOff() const {
    auto layer = open(*this, AcDb::kForRead);

    return layer->isOff();
}

bool FrLayer::isFrozen() const {
    auto layer = open(*this, AcDb::kForRead);

    return layer->isFrozen();
}

bool FrLayer::isLocked() const {
    auto layer = open(*this, AcDb::kForRead);
    return layer->isLocked();
}

void FrLayer::off() {
    auto layer = open(*this, AcDb::kForWrite);

	layer->setIsOff(true);
}

void FrLayer::on() {
    auto layer = open(*this, AcDb::kForWrite);

	layer->setIsOff(false);
}

void FrLayer::lock() {
    auto layer = open(*this, AcDb::kForWrite);
    layer->setIsLocked(true);
}

void FrLayer::unlock() {
    auto layer = open(*this, AcDb::kForWrite);
    layer->setIsLocked(false);
}

void FrLayer::freeze() {
    auto layer = open(*this, AcDb::kForWrite);

    FrCheckStatus(layer->setIsFrozen(true), L"Не удалось заморозить слой");
}

void FrLayer::unfreeze() {
    auto layer = open(*this, AcDb::kForWrite);

	 FrCheckStatus(layer->setIsFrozen(false), L"Не удалось заморозить слой");
}
