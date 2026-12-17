#include "FrSpace.h"

#include <FrExceptions.h>
#include <Open.h>
#include <dbobjptr.h>

#include <utility>

FrSpace::FrSpace(std::shared_ptr<ObjectState> state)
    : FrObject{std::move(state)} {}

void FrSpace::append(FrEntity& entity) {
    auto* owned = std::get_if<std::unique_ptr<AcDbObject>>(entity.state_.get());
    if (!owned || !*owned) {
        throw FrException{L"Для добавления нужна сущность в памяти"};
    }

    auto* native = AcDbEntity::cast(owned->get());
    if (!native) {
        throw FrException{L"Объект не является сущностью"};
    }

    auto space = open(*this, AcDb::kForWrite);

    AcDbObjectId newId;
    FrCheckStatus(space->appendAcDbEntity(newId, native),
                  L"Не удалось добавить сущность в пространство");

    owned->release();
    entity.state_->emplace<AcDbObjectId>(newId);

    FrCheckStatus(native->close(),
                  L"Сущность добавлена, но её не удалось закрыть");
}

std::wstring FrSpace::name() const {
    auto space = open(*this, AcDb::kForRead);
    AcString name;
    FrCheckStatus(space->getName(name),
                  L"Не удалось получить имя пространства");
    return std::wstring{name.kwszPtr()};
}

bool FrSpace::isModelSpace() const {
    const auto spaceId = id();
    if (spaceId.isNull() || !spaceId.database()) {
        throw FrException{L"Пространство не связано с базой"};
    }

    AcDbObjectPointer<AcDbBlockTable> table{spaceId.database()->blockTableId(),
                                           AcDb::kForRead};
    FrCheckStatus(table.openStatus(), L"Не удалось открыть таблицу блоков");

    AcDbObjectId modelSpaceId;
    FrCheckStatus(table->getAt(ACDB_MODEL_SPACE, modelSpaceId),
                  L"Не удалось получить ID пространства модели");
    return spaceId == modelSpaceId;
}

bool FrSpace::isLayout() const {
    auto space = open(*this, AcDb::kForRead);
    return space->isLayout();
}

bool FrSpace::isReference() const {
    auto space = open(*this, AcDb::kForRead);
    return space->isFromExternalReference();
}
