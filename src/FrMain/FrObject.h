#pragma once
#include <aced.h>

#include <concepts>
#include <memory>
#include <variant>

#include "FrExceptions.h"

template <typename T>
class Open;
class FrRefDatabase;

using ObjectState = std::variant<AcDbObjectId, std::unique_ptr<AcDbObject>>;

class FrObject {
    std::shared_ptr<ObjectState> state_;
    template <typename>
    friend class Open;
    friend class FrSpace;
    friend class FrRefDatabase;

  protected:
    explicit FrObject(std::unique_ptr<AcDbObject> obj);
    explicit FrObject(std::shared_ptr<ObjectState> state);

    AcDbObject* object() const;

  public:
    explicit FrObject(AcDbObjectId id);

    virtual ~FrObject() = default;

    using NativeType = AcDbObject;

    FrObject(const FrObject&) = default;
    FrObject& operator=(const FrObject&) = default;

    FrObject(FrObject&&) noexcept = default;
    FrObject& operator=(FrObject&&) noexcept = default;


    /// <summary>
    /// Проверяет, является ли класс выбранным или его наследником
    /// </summary>
    /// <typeparam name="T"></typeparam>
    /// <returns></returns>
    template <typename T>
        requires std::derived_from<T, FrObject>
    bool isDerived() const {
        const auto* expected = T::NativeType::desc();

        if (isInDatabase()) {
            const auto* actual = id().objectClass();

            return actual && actual->isDerivedFrom(expected);
        }
        const auto* native = object();
        return native && native->isA()->isDerivedFrom(expected);
    }

    template <typename T>
        requires std::derived_from<T, FrObject>
    bool is() const {
        const auto* expected = T::NativeType::desc();

        if (isInDatabase()) {
            const auto* actual = id().objectClass();

            return actual == expected;
        }
        const auto* native = object();
        return native && native->isA() == expected;
    }

    /// <summary>
    /// Возвращает обертку данного объекта, приведенную к выбранному классу.
    /// </summary>
    /// <typeparam name="T"></typeparam>
    /// <returns></returns>
    template <typename T>
        requires std::derived_from<T, FrObject>
    T as() const {
        if (!isDerived<T>()) {
            throw FrException{L"Несовместимый тип объекта"};
        }
        return T{state_};
    }

    AcDbObjectId id() const;

    FrRefDatabase database() const;

    bool isInDatabase() const;
    bool isErased() const;

    void erase();
    FrObject clone() const;
};