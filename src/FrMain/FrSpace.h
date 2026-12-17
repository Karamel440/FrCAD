#pragma once
#include <aced.h>
#include <vector>

#include <dbobjptr.h>

#include <FrObject.h>
#include <FrEntity.h>

class FrSpace : public FrObject {
    friend class FrObject;
    explicit FrSpace(std::shared_ptr<ObjectState> state);

  public:
	using NativeType = AcDbBlockTableRecord;

	void append(FrEntity& ent);

    template <typename T>
        requires std::derived_from<T, FrEntity>
    std::vector<T> entities() const {
        AcDbObjectPointer<AcDbBlockTableRecord> space{id(), AcDb::kForRead};
        FrCheckStatus(space.openStatus(), L"Не удалось открыть пространство");

        AcDbBlockTableRecordIterator* rawIter = nullptr;
        const auto status = space->newIterator(rawIter);
        std::unique_ptr<AcDbBlockTableRecordIterator> iter{rawIter};
        FrCheckStatus(status, L"Не удалось получить итератор");

        std::vector<T> result;
        for (; !iter->done(); iter->step()) {
            AcDbObjectId entityId;
            if (iter->getEntityId(entityId) != Acad::eOk || entityId.isNull()) {
                continue;
            }

            FrObject object{entityId};
            if (object.isDerived<T>()) {
                result.push_back(object.as<T>());
            }
        }
        return result;
    }

    std::wstring name() const;

	bool isModelSpace() const;
	bool isLayout() const;
	bool isReference() const;
};
