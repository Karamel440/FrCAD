#include "FrEntity.h"

#include <FrLayer.h>
#include <Open.h>
#include <dbobjptr2.h>

#include <memory>
#include <string>

#include "FrExceptions.h"

FrEntity::~FrEntity() = default;

FrEntity::FrEntity(std::shared_ptr<ObjectState> state)
    : FrObject(std::move(state)) {}

FrEntity::FrEntity(std::unique_ptr<AcDbEntity> ent)
    : FrObject(std::move(ent)) {}


void FrEntity::setLayer(const FrLayer& layer) {
    auto ent = open(*this, AcDb::kForWrite);
    FrCheckStatus(ent->setLayer(layer.id()), L"Не удалось поставить слой");
}

void FrEntity::setColor(int index) {
    auto ent = open(*this, AcDb::kForWrite);
    FrCheckStatus(ent->setColorIndex(index), L"Не удалось поставить цвет");
}

void FrEntity::setLineWeight(AcDb::LineWeight weight) {
    auto ent = open(*this, AcDb::kForWrite);
    FrCheckStatus(ent->setLineWeight(weight), L"Не удалось вес линии");
}

void FrEntity::setLinetype(const std::wstring& name) {
    auto ent = open(*this, AcDb::kForWrite);
    FrCheckStatus(ent->setLinetype(name.c_str()), L"Не удалось поставить тип линии");
}

std::wstring FrEntity::linetype() const {
    auto ent = open(*this, AcDb::kForRead);

    if (ent->linetypeId().isNull()) {
        throw FrException{L"Тип линии не задан"};
    }

    AcString name;
    FrCheckStatus(ent->linetype(name), L"Не удалось получить тип линии");
    return std::wstring{name.kwszPtr()};
}

AcDb::LineWeight FrEntity::lineWeight() const {
    auto ent = open(*this, AcDb::kForRead);
    return ent->lineWeight();
}

FrLayer FrEntity::layer() const {
    auto ent = open(*this, AcDb::kForRead);
    return FrObject{ent->layerId()}.as<FrLayer>();
}

int FrEntity::color() const {
    auto ent = open(*this, AcDb::kForRead);
    return ent->colorIndex();
}

FrBounds FrEntity::bounds() const {
    auto ent = open(*this, AcDb::kForRead);
    AcDbExtents ext;

    FrCheckStatus(ent->getGeomExtents(ext), L"Не удалось получить габариты");

    return FrBounds{ext};
}

