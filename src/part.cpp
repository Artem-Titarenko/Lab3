#include "part.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {
// Журнал є навчальним; його помилка не перериває знищення об'єкта.
void logPart(const char* event, const Part& part, int live) noexcept {
    try {
        std::clog << "Part " << event << " " << part.sku()
                  << " live=" << live << '\n';
    } catch (...) {
    }
}
}

Part::Part() : Part("UNSET", "Невідома деталь", 0, 0) {}

Part::Part(std::string sku)
    : Part(std::move(sku), "Невідома деталь", 0, 0) {}

Part::Part(std::string sku, std::string name, int priceCents, int quantity)
    : sku_(std::move(sku)),
      name_(std::move(name)),
      priceCents_(priceCents),
      quantity_(quantity) {
    if (!isValidSku(sku_) || !isValidText(name_)) {
        throw std::invalid_argument("invalid SKU or part name");
    }
    if (priceCents_ < 0 || quantity_ < 0) {
        throw std::out_of_range("negative price or quantity");
    }
    ++liveCount_;
    logPart("ctor", *this, liveCount_);
}

Part::Part(const Part& other)
    : Part(other.sku_, other.name_, other.priceCents_, other.quantity_) {}

Part::~Part() noexcept {
    --liveCount_;
    logPart("dtor", *this, liveCount_);
}

bool Part::isValidSku(const std::string& sku) {
    if (sku.empty()) {
        return false;
    }
    for (unsigned char ch : sku) {
        const bool letter = (ch >= 'A' && ch <= 'Z') ||
                            (ch >= 'a' && ch <= 'z');
        const bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '-' && ch != '_' && ch != '.') {
            return false;
        }
    }
    return true;
}

bool Part::isValidText(const std::string& text) {
    bool content = false;
    for (unsigned char ch : text) {
        if (ch < 32 || ch == 127) {
            return false;
        }
        if (ch != ' ') {
            content = true;
        }
    }
    return content;
}

bool Part::checkInvariant() const {
    return isValidSku(sku_) && isValidText(name_) &&
           priceCents_ >= 0 && quantity_ >= 0;
}

bool Part::isValid() const {
    return checkInvariant();
}

long long Part::stockValueCents() const {
    return static_cast<long long>(priceCents_) * quantity_;
}

bool Part::issue(int count) {
    if (count <= 0 || count > quantity_) {
        return false;
    }
    quantity_ -= count;
    return true;
}

bool Part::restock(int count) {
    if (count <= 0 || count > std::numeric_limits<int>::max() - quantity_) {
        return false;
    }
    quantity_ += count;
    return true;
}
