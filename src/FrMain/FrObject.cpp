#include "FrObject.h"

#include <FrDatabase.h>

#include <optional>
#include <utility>

FrObject::FrObject(std::unique_ptr<AcDbObject> obj)
    : state_(std::make_shared<ObjectState>(std::move(obj))) {}

FrObject::FrObject(std::shared_ptr<ObjectState> state)
    : state_(std::move(state)) {}

FrObject::FrObject(AcDbObjectId id)
    : state_(std::make_shared<ObjectState>(id)) {}

AcDbObjectId FrObject::id() const {
    const auto* objectId = std::get_if<AcDbObjectId>(state_.get());
    return objectId ? *objectId : AcDbObjectId::kNull;
}

AcDbObject* FrObject::object() const {
    const auto* owned = std::get_if<std::unique_ptr<AcDbObject>>(state_.get());
    return owned ? owned->get() : nullptr;
}

FrRefDatabase FrObject::database() const {
    if (id().isNull()) throw FrException{L"Объект еще не добавлен в базу"};

    return FrRefDatabase{id().database()};
}

bool FrObject::isInDatabase() const { return !id().isNull(); }

bool FrObject::isErased() const {
    const auto objectId = id();
    return !objectId.isNull() && objectId.isErased();
}

void FrObject::erase() {
    const auto objectId = id();
    if (objectId.isNull()) {
        throw FrException{L"Объект не добавлен в базу"};
    }

    if (objectId.isErased()) {
        throw FrException{L"Объект уже удалён"};
    }

    AcDbObjectPointer<AcDbObject> object{objectId, AcDb::kForWrite};
    
    FrCheckStatus(object.openStatus(),
                  L"Не удалось открыть объект для удаления");
    FrCheckStatus(object->erase(), L"Не удалось удалить объект");
}

FrObject FrObject::clone() const {
    std::optional<AcDbObjectPointer<AcDbObject>> opened;
    const AcDbObject* source = object();

    if (!source) {
        const auto objectId = id();
        if (objectId.isNull()) {
            throw FrException{L"Нет объекта для клонирования"};
        }

        opened.emplace(objectId, AcDb::kForRead);
        FrCheckStatus(opened->openStatus(),
                      L"Не удалось открыть объект для клонирования");
        source = opened->object();
    }

    std::unique_ptr<AcRxObject> copy{source->clone()};
    auto* nativeCopy = AcDbObject::cast(copy.get());
    if (!nativeCopy) {
        throw FrException{L"Не удалось клонировать объект"};
    }

    copy.release();
    return FrObject{std::unique_ptr<AcDbObject>{nativeCopy}};
}
