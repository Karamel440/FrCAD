#pragma once
#include "FrObject.h"
#include <dbsymtb.h>
#include <string>

class FrLayer : public FrObject {
    friend class FrObject;
    explicit FrLayer(std::shared_ptr<ObjectState> state);

  public:
    using NativeType = AcDbLayerTableRecord;

    FrLayer(const std::wstring& name);

    std::wstring name() const;
    void setName(const std::wstring& name);

    int color() const;
    void setColor(int index);

    bool isCurrent() const;

    bool isReference() const;
    bool isZeroLayer() const;
    bool isOff() const;
    bool isFrozen() const;
    bool isLocked() const;

    void off();
    void on();

    void lock();
    void unlock();

    void freeze();
    void unfreeze();
};