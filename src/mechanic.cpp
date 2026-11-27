#include "mechanic.h"
#include "part.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <utility>

namespace {
void logMechanic(const char* event, int id, int live) noexcept {
    try {
        std::clog << "Mechanic " << event << " " << id
                  << " live=" << live << '\n';
    } catch (...) {
    }
}
}

Mechanic::Mechanic() : Mechanic(0, "Невідомий механік") {}

Mechanic::Mechanic(std::string name) : Mechanic(0, std::move(name)) {}

Mechanic::Mechanic(int employeeId, std::string name)
    : employeeId_(employeeId), name_(std::move(name)) {
    if (employeeId_ < 0) {
        throw std::out_of_range("negative employee ID");
    }
    if (!Part::isValidText(name_)) {
        throw std::invalid_argument("invalid mechanic name");
    }
    ++liveCount_;
    logMechanic("ctor", employeeId_, liveCount_);
}

Mechanic::Mechanic(const Mechanic& other)
    : employeeId_(other.employeeId_),
      name_(other.name_),
      issuedUnits_(other.issuedUnits_) {
    ++liveCount_;
    logMechanic("ctor", employeeId_, liveCount_);
}

Mechanic::~Mechanic() noexcept {
    --liveCount_;
    logMechanic("dtor", employeeId_, liveCount_);
}

bool Mechanic::checkInvariant() const {
    return employeeId_ >= 0 && Part::isValidText(name_) && issuedUnits_ >= 0;
}

bool Mechanic::isValid() const {
    return checkInvariant();
}

bool Mechanic::issue(Part& part, int count) {
    if (count <= 0 ||
        count > std::numeric_limits<int>::max() - issuedUnits_) {
        return false;
    }
    if (!part.issue(count)) {
        return false;
    }
    issuedUnits_ += count;
    return true;
}
