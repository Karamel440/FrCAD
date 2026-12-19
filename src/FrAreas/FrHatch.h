#pragma once
#include <FrEntity.h>
#include <FrCurve.h>

class FrHatch : public FrEntity {
	
	explicit FrHatch(const std::shared_ptr<ObjectState> state)
        : FrEntity(state) {}
  public:
	  using NativeType = AcDbHatch;

    FrHatch();
    FrHatch(const FrCurve& curve);

	void setHatch(const std::wstring& name);
    void evaluate();

	void addLoop(const FrCurve& loop);
};