#pragma once
#include <FrEntity.h>
#include <FrCurve.h>

class FrHatch : public FrEntity {
	
	explicit FrHatch(AcDbObjectId id);

  public:
	  using NativeType = AcDbHatch;

    FrHatch();
    FrHatch(const FrCurve& curve);

	void setHatch(const std::wstring& name);
    void evaluate();

	std::wstring hatch() const;

	void addLoop(const FrCurve& loop);
};