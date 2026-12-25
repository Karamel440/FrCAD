#pragma once
#include <FrEntity.h>

#include <vector>

class FrCurve : public FrEntity {
    friend class FrObject;

  protected:
    explicit FrCurve(std::shared_ptr<ObjectState> state);
    explicit FrCurve(std::unique_ptr<AcDbCurve> curve);

  public:
    using NativeType = AcDbCurve;

    double startParameter() const;
    double endParameter() const;

    double parameter(const AcGePoint3d& pt) const;
    double parameter(double distance) const;

    AcGePoint3d perpendicular(double parameter, double distance) const;
    AcGePoint3d perpendicular(const AcGePoint3d& pt, double distance) const;

    double distance(double parameter) const;
    double length() const;

    /// <summary>
    /// –азрезает исходную кривую на набор кривых по параметрам.
    /// </summary>
    /// <returns>Ќабор кривых из исходной</returns>
    std::vector<FrCurve> split(std::vector<double>& parameters);

    /// <summary>
    /// ¬озвращает набор параметров на кривой, у которой вызываетс€ метод.
    /// </summary>
    /// <param name="ent"></param>
    /// <returns></returns>
    std::vector<double> intersectWith(const FrEntity& ent) const;

    bool contains(const AcGePoint3d& point) const;

    AcGePoint3d point(double parameter) const;
    AcGePoint3d pointAtDistance(double distance) const;

    AcGePoint3d closestPoint(const AcGePoint3d& pt) const;
};