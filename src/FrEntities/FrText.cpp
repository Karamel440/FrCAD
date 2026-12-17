#include "FrText.h"

#include "Open.h"

#include <numbers>
#include <utility>

FrText::FrText(std::shared_ptr<ObjectState> state)
    : FrEntity{std::move(state)} {}

void FrText::setContent(const std::wstring& text) {
    auto ent = open(*this, AcDb::kForWrite);
    FrCheckStatus(ent->setTextString(text.c_str()), L"Не удалось установить текст");
}

void FrText::setPosition(AcGePoint3d pos) {
    auto ent = open(*this, AcDb::kForWrite);
    const auto status = ent->isDefaultAlignment()
        ? ent->setPosition(pos)
        : ent->setAlignmentPoint(pos);
    FrCheckStatus(status, L"Не удалось установить позицию текста");
}

void FrText::setRotation(double degrees) {
    auto ent = open(*this, AcDb::kForWrite);
    const double radians = degrees * std::numbers::pi / 180.0;
    FrCheckStatus(ent->setRotation(radians), L"Не удалось установить поворот текста");
}

void FrText::setHeight(double units) {
    auto ent = open(*this, AcDb::kForWrite);
    FrCheckStatus(ent->setHeight(units), L"Не удалось установить высоту текста");
}

void FrText::setJustify(FrJustify just) {
    auto ent = open(*this, AcDb::kForWrite);
    const auto point = ent->isDefaultAlignment() ? ent->position() : ent->alignmentPoint();
    switch (just) {
    case FrJustify::Left:
        FrCheckStatus(ent->setHorizontalMode(AcDb::kTextLeft),
                      L"Не удалось выровнять текст по левому краю");
        FrCheckStatus(ent->setVerticalMode(AcDb::kTextBase),
                      L"Не удалось выровнять текст по базовой линии");
        FrCheckStatus(ent->setPosition(point), L"Не удалось установить позицию текста");
        break;
    case FrJustify::center:
        FrCheckStatus(ent->setHorizontalMode(AcDb::kTextCenter),
                      L"Не удалось центрировать текст по горизонтали");
        FrCheckStatus(ent->setVerticalMode(AcDb::kTextVertMid),
                      L"Не удалось центрировать текст по вертикали");
        FrCheckStatus(ent->setAlignmentPoint(point),
                      L"Не удалось установить точку выравнивания текста");
        break;
    default:
        throw FrException{L"Неизвестное выравнивание"};
    }
}

void FrText::setStyle(const FrStyle& style) {
    auto ent = open(*this, AcDb::kForWrite);
    FrCheckStatus(ent->setTextStyle(style.id()), L"Не удалось установить стиль текста");
}

void FrText::setElevation(double units) {
    auto pos = position();
    pos.z = units;
    setPosition(pos);
}

std::wstring FrText::content() const {
    auto ent = open(*this, AcDb::kForRead);
    AcString text;
    FrCheckStatus(ent->textString(text), L"Не удалось получить текст");
    return std::wstring{text.kwszPtr()};
}

AcGePoint3d FrText::position() const {
    auto ent = open(*this, AcDb::kForRead);
    return ent->isDefaultAlignment() ? ent->position() : ent->alignmentPoint();
}

double FrText::rotation() const {
    auto ent = open(*this, AcDb::kForRead);
    return ent->rotation() * 180.0 / std::numbers::pi;
}

double FrText::height() const {
    auto ent = open(*this, AcDb::kForRead);
    return ent->height();
}

FrJustify FrText::justify() const {
    auto ent = open(*this, AcDb::kForRead);
    if (ent->isDefaultAlignment()) {
        return FrJustify::Left;
    }
    if (ent->horizontalMode() == AcDb::kTextCenter &&
        ent->verticalMode() == AcDb::kTextVertMid) {
        return FrJustify::center;
    }
    throw FrException{L"Неизвестное выравнивание"};
}

double FrText::elevation() const {
    auto ent = open(*this, AcDb::kForRead);
    return ent->position().z;
}
