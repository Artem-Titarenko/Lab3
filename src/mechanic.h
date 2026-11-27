#pragma once

#include <string>

class Part;

// Інваріант Mechanic:
// 1. Табельний номер невід'ємний (0 означає ще не призначений).
// 2. Ім'я непорожнє, не лише пробіли, без керувальних ASCII-символів.
// 3. Кількість оформлених одиниць невід'ємна.
class Mechanic {
public:
    Mechanic();
    explicit Mechanic(std::string name);
    Mechanic(int employeeId, std::string name);
    explicit Mechanic(const Mechanic& other);
    ~Mechanic() noexcept;

    int employeeId() const { return employeeId_; }
    const std::string& name() const { return name_; }
    int issuedUnits() const { return issuedUnits_; }
    bool isValid() const;
    bool issue(Part& part, int count);
    static int liveCount() { return liveCount_; }

private:
    bool checkInvariant() const;
    const int employeeId_;
    std::string name_;
    int issuedUnits_ = 0;
    inline static int liveCount_ = 0;
};
