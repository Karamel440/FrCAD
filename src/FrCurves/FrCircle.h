#pragma once
#include "FrCurve.h"

class FrCircle : public FrCurve {
    friend class FrObject;
    explicit FrCircle(std::shared_ptr<ObjectState> state);

  public:
    using NativeType = AcDbCircle;

    FrCircle();
    explicit FrCircle(const AcGePoint3d& center);
    explicit FrCircle(double radius);
    FrCircle(const AcGePoint3d& center, double radius);

    void setRadius(double radius);
    void setCenter(const AcGePoint3d& center);

    double radius() const;
    AcGePoint3d center() const;
};