#pragma once

#include <FrObject.h>
#include <dbobjptr.h>

#include <optional>
#include <string>

template <typename T>
class Open {
    std::optional<AcDbObjectPointer<T>> opened_;
    T* ptr_ = nullptr;

  public:
    Open(const FrObject& obj, AcDb::OpenMode mode,
         const std::wstring& message) {
        if (auto* native = obj.object()) {
            ptr_ = T::cast(native);
        } else if (const auto id = obj.id(); !id.isNull()) {
            opened_.emplace(id, mode);
            FrCheckStatus(opened_->openStatus(), message);
            ptr_ = opened_->object();
        }

        if (!ptr_) {
            throw FrException{L"Пустой объект или несовместимый тип"};
        }
    }

    Open(const Open&) = delete;
    Open& operator=(const Open&) = delete;

    T* operator->() const noexcept { return ptr_; }
};

template <typename E>
auto open(const E& obj, AcDb::OpenMode mode) {
    return Open<typename E::NativeType>{obj, mode,
                                        L"Не удалось открыть объект"};
}