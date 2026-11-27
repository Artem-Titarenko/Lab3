#pragma once

#include <string>

// Інваріант Part:
// 1. Артикул непорожній; дозволено A-Z, a-z, 0-9, '-', '_' та '.'.
// 2. Назва непорожня, не лише пробіли, без керувальних ASCII-символів.
// 3. Ціна в євроцентах невід'ємна.
// 4. Кількість на складі невід'ємна.
class Part {
public:
    Part();
    explicit Part(std::string sku);
    Part(std::string sku, std::string name, int priceCents, int quantity);
    // Окреме журналювання копій зберігає правильний лічильник.
    explicit Part(const Part& other);
    ~Part() noexcept;

    const std::string& sku() const { return sku_; }
    const std::string& name() const { return name_; }
    int priceCents() const { return priceCents_; }
    int quantity() const { return quantity_; }
    bool isValid() const;
    long long stockValueCents() const;
    bool issue(int count);
    bool restock(int count);

    static int liveCount() { return liveCount_; }
    static bool isValidSku(const std::string& sku);
    static bool isValidText(const std::string& text);

private:
    bool checkInvariant() const;
    const std::string sku_;
    std::string name_;
    int priceCents_ = 0;
    int quantity_ = 0;
    inline static int liveCount_ = 0;
};
