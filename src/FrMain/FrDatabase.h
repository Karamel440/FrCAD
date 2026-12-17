#pragma once
#include <aced.h>
#include <stdexcept>
#include <filesystem>
#include <optional>
#include <dbobjptr2.h>
#include <dbapserv.h>
#include <vector>
#include <dbidmap.h>

#include "FrEntity.h"
#include "FrExceptions.h"
#include "FrLayer.h"
#include "FrSpace.h"
#include "FrStyle.h"

class FrRefDatabase {
protected:
	AcDbDatabase* db_;

public:
	FrRefDatabase() = delete;

	explicit FrRefDatabase(AcDbDatabase* db) : db_(db) {
		if (!db_)
			throw FrException {
			L"Ошибка конструктора FrRefDatabase"
		};
	}

	std::filesystem::path path() const;

    std::filesystem::path folder() const;
  

    template <typename T = FrEntity>
        requires std::derived_from<T, FrEntity>
    std::vector<T> clone(const std::vector<T>& ents) {
        if (ents.empty()) return {};

        AcDbObjectIdArray ids;
        AcDbDatabase* sourceDb = nullptr;

        for (const auto& ent : ents) {
            const auto id = ent.id();
            if (id.isNull() || !id.database()) {
                throw FrException{L"Сущность не добавлена в базу"};
            }
            if (id.isErased()) {
                throw FrException{L"Сущность удалена"};
            }
            if (!sourceDb) {
                sourceDb = id.database();
                if (sourceDb == db_) {
                    throw FrException{L"Копирование в ту же базу запрещено"};
                }
            } else if (id.database() != sourceDb) {
                throw FrException{L"Сущности из разных баз"};
            }
            ids.append(id);
        }

        AcDbIdMapping map;
        FrCheckStatus(sourceDb->wblockCloneObjects(ids, modelSpace().id(), map,
                                                   AcDb::kDrcIgnore),
                      L"Не удалось клонировать сущности");

        std::vector<T> result;
        result.reserve(ents.size());
        for (const auto& id : ids) {
            AcDbIdPair pair;
            pair.setKey(id);
            if (!map.compute(pair) || pair.value().isNull()) {
                throw FrException{L"Не удалось получить ID клонированной сущности"};
            }
            result.push_back(FrObject{pair.value()}.as<T>());
        }
        return result;
    }

	std::optional<FrLayer> layer(const std::wstring& layerName);

	std::vector<FrLayer> layers() const;


	std::optional<FrSpace> space(const std::wstring& name) const;

	std::vector<FrSpace> spaces() const;

	FrSpace modelSpace() const;

	FrSpace createSpace(const std::wstring& name);

	FrSpace cloneSpace(const FrSpace& space);


	std::optional<FrStyle> style(const std::wstring& styleName);


	FrLayer createLayer (const std::wstring& layerName);

	template <typename T>
		requires std::derived_from<T, FrEntity>
	std::vector<T> entities() const {
		return modelSpace().entities<T>();
	}

	void append(FrEntity& ent);
	void append(FrLayer& layer);

	void saveAs(const std::filesystem::path& path);
};

class FrDatabase : public FrRefDatabase {

	static AcDbDatabase* loadDatabase(const std::filesystem::path& fileToRead);
	void read(std::filesystem::path& path);

public:
	~FrDatabase() {
		delete db_;
	}

	FrDatabase()
		:FrRefDatabase(new AcDbDatabase(Adesk::kTrue, Adesk::kTrue))
	{}

	explicit FrDatabase(const std::filesystem::path& fileToRead)
		:FrRefDatabase(loadDatabase(fileToRead)) {}

	FrDatabase(const FrDatabase&) = delete;
	FrDatabase& operator=(const FrDatabase&) = delete;

	FrDatabase(FrDatabase&& other) noexcept
		: FrRefDatabase(other.db_) {
		other.db_ = nullptr;
	}

	FrDatabase& operator=(FrDatabase&& other) noexcept {
		if (this != &other) {
			delete db_;

			db_ = other.db_;
			other.db_ = nullptr;
		}
		return *this;
	}
};

inline FrRefDatabase FrDbCurrent() {
	return FrRefDatabase{
		acdbHostApplicationServices()->workingDatabase()
	};
}