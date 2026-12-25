#pragma once
#include "FrObject.h"

#include <dbsymtb.h>

class FrStyle : public FrObject {
    friend class FrObject;
    explicit FrStyle(std::shared_ptr<ObjectState> state);

  public:
    using NativeType = AcDbTextStyleTableRecord;
};
