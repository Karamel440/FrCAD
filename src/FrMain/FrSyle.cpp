#include "FrStyle.h"

#include <utility>

FrStyle::FrStyle(std::shared_ptr<ObjectState> state)
    : FrObject{std::move(state)} {}
