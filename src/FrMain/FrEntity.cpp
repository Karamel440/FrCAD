#include "FrEntity.h"

#include <FrLayer.h>
#include <Open.h>
#include <dbobjptr2.h>

#include <memory>
#include <string>

#include "FrExceptions.h"

FrEntity::~FrEntity() = default;

void FrEntity::erase() {
    auto ent = open(*this, AcDb::kForWrite);
    FrCheckStatus(ent->erase(), L"Не удалось удалить объект");
}

void FrEntity::setLayer(const FrLayer& layer) {
    auto ent = open(*this, AcDb::kForWrite);
    FrCheckStatus(ent->setLayer(layer.id_), L"Не удалось поставить слой");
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

FrLayer FrEntity::layer() const {
    auto ent = open(*this, AcDb::kForRead);
    return FrLayer{ent->layerId()};
}

int FrEntity::color() const {
    auto ent = open(*this, AcDb::kForRead);
    return ent->colorIndex();
}

FrBounds FrEntity::bounds() const {
    if (!ent_ && id_ == AcDbObjectId::kNull)
        throw FrException{L"Пустой объект"};

    if (ent_) {
        AcDbExtents ext;

        FrCheckStatus(ent_->getGeomExtents(ext),
                      L"Ошибка при получении габаритов сущности");

        return FrBounds{ext};
    }

    AcDbObjectPointer<AcDbEntity> ent{id_, AcDb::kForRead};

    FrCheckStatus(ent.openStatus(), L"Ошибка при открытии объекта");

    AcDbExtents ext;

    FrCheckStatus(ent->getGeomExtents(ext),
                  L"Ошибка при получении габаритов сущности");

    return FrBounds{ext};
}

bool FrEntity::isInDatabase() const { return !id_.isNull(); }
