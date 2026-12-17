#pragma once
#include <FrExceptions.h>
#include <aced.h>
#include <dbents.h>

#include <optional>

#include "FrBounds.h"
#include "FrLayer.h"
#include "FrObject.h"

template <typename T>
class Open;

class FrEntity : public FrObject {
    
    friend class FrObject;
    friend class FrRefDatabase;
    friend class FrSpace;
    template <typename T>
    friend class Open;

  protected:
    explicit FrEntity(std::shared_ptr<ObjectState> state);
    explicit FrEntity(std::unique_ptr<AcDbEntity> ent);

  public:
    virtual ~FrEntity();

    using NativeType = AcDbEntity;

    FrEntity(const FrEntity&) = default;
    FrEntity& operator=(const FrEntity&) = default;

    FrEntity(FrEntity&&) noexcept = default;
    FrEntity& operator=(FrEntity&&) noexcept = default;



    void setLayer(const FrLayer& layer);
    void setColor(int index);
    void setLineWeight(AcDb::LineWeight weight);
    void setLinetype(const std::wstring& name);

    FrLayer layer() const;
    int color() const;
    AcDb::LineWeight lineWeight() const;
    std::wstring linetype() const;

    FrBounds bounds() const;
};
