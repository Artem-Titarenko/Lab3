#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "mechanic.h"
#include "part.h"

#include <limits>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

static_assert(!std::is_convertible_v<std::string, Part>);
static_assert(!std::is_convertible_v<std::string, Mechanic>);
static_assert(std::is_nothrow_destructible_v<Part>);
static_assert(std::is_nothrow_destructible_v<Mechanic>);

TEST_CASE("case_1") {
    const Part p{};
    CHECK(p.isValid());
    CHECK(p.sku() == "UNSET");
    CHECK(p.priceCents() == 0);
    CHECK(p.quantity() == 0);
}

TEST_CASE("case_2") {
    const Part p{"F-01", "Фільтр", 1500, 4};
    CHECK(p.isValid());
    CHECK(p.sku() == "F-01");
    CHECK(p.name() == "Фільтр");
    CHECK(p.priceCents() == 1500);
    CHECK(p.quantity() == 4);
    CHECK(p.stockValueCents() == 6000);
}

TEST_CASE("case_3") {
    const Part p{std::string{"A-1"}};
    CHECK(p.isValid());
    CHECK(p.sku() == "A-1");
    CHECK(p.priceCents() == 0);
    CHECK(p.quantity() == 0);
}

TEST_CASE("case_4") {
    const auto before = Part::liveCount();
    CHECK_THROWS_AS(Part("", "Фільтр", 100, 1),
                    std::invalid_argument);
    CHECK_THROWS_AS(Part("A B", "Фільтр", 100, 1),
                    std::invalid_argument);
    CHECK(Part::liveCount() == before);
}

TEST_CASE("case_5") {
    CHECK_THROWS_AS(Part("A", "", 100, 1), std::invalid_argument);
    CHECK_THROWS_AS(Part("A", "   ", 100, 1), std::invalid_argument);
    CHECK_THROWS_AS(Part("A", "X\n", 100, 1), std::invalid_argument);
}

TEST_CASE("case_6") {
    const auto before = Part::liveCount();
    CHECK_THROWS_AS(Part("A", "Фільтр", -1, 1), std::out_of_range);
    CHECK_THROWS_AS(Part("A", "Фільтр", 1, -1), std::out_of_range);
    CHECK(Part::liveCount() == before);
}

TEST_CASE("case_7") {
    const Part p{"ZERO", "Нульовий запас", 0, 0};
    CHECK(p.isValid());
    CHECK(p.stockValueCents() == 0);
}

TEST_CASE("case_8") {
    const int before = Part::liveCount();
    {
        Part original{"A", "Фільтр", 100, 2};
        Part copy{original};
        CHECK(copy.isValid());
        CHECK(copy.sku() == original.sku());
        CHECK(copy.quantity() == 2);
        CHECK(Part::liveCount() == before + 2);
    }
    CHECK(Part::liveCount() == before);
}

TEST_CASE("case_9") {
    const Mechanic m{};
    CHECK(m.isValid());
    CHECK(m.employeeId() == 0);
    CHECK(m.issuedUnits() == 0);
}

TEST_CASE("case_10") {
    const Mechanic m{7, "Артем"};
    CHECK(m.isValid());
    CHECK(m.employeeId() == 7);
    CHECK(m.name() == "Артем");
    CHECK(m.issuedUnits() == 0);
}

TEST_CASE("case_11") {
    const Mechanic m{std::string{"Артем"}};
    CHECK(m.isValid());
    CHECK(m.employeeId() == 0);
    CHECK(m.name() == "Артем");
}

TEST_CASE("case_12") {
    const int before = Mechanic::liveCount();
    CHECK_THROWS_AS(Mechanic(-1, "Артем"), std::out_of_range);
    CHECK_THROWS_AS(Mechanic(1, ""), std::invalid_argument);
    CHECK_THROWS_AS(Mechanic("   "), std::invalid_argument);
    CHECK(Mechanic::liveCount() == before);
}

TEST_CASE("case_13") {
    Part p{"A", "Фільтр", 100, 3};
    Mechanic m{1, "Артем"};
    REQUIRE(m.issue(p, 2));
    CHECK(p.quantity() == 1);
    CHECK(m.issuedUnits() == 2);
    CHECK(p.isValid());
    CHECK(m.isValid());
}

TEST_CASE("case_14") {
    Part p{"A", "Фільтр", 100, 1};
    Mechanic m{1, "Артем"};
    CHECK_FALSE(m.issue(p, 2));
    CHECK_FALSE(m.issue(p, 0));
    CHECK_FALSE(m.issue(p, -1));
    CHECK(p.quantity() == 1);
    CHECK(m.issuedUnits() == 0);
    CHECK(p.isValid());
    CHECK(m.isValid());
}

TEST_CASE("case_15") {
    Part p{"A", "Фільтр", 100, 0};
    REQUIRE(p.restock(std::numeric_limits<int>::max()));
    CHECK_FALSE(p.restock(1));
    CHECK_FALSE(p.restock(0));
    CHECK(p.quantity() == std::numeric_limits<int>::max());
    CHECK(p.isValid());
}

TEST_CASE("case_16") {
    const int before = Part::liveCount();
    {
        Part outer{};
        CHECK(Part::liveCount() == before + 1);
        {
            Part inner{"INNER"};
            CHECK(Part::liveCount() == before + 2);
        }
        CHECK(Part::liveCount() == before + 1);
    }
    CHECK(Part::liveCount() == before);
}

TEST_CASE("case_17") {
    const int before = Part::liveCount();
    {
        auto owned = std::make_unique<Part>("OWNED");
        CHECK(owned->isValid());
        CHECK(Part::liveCount() == before + 1);
    }
    CHECK(Part::liveCount() == before);
}

TEST_CASE("case_18") {
    const int before = Part::liveCount();
    {
        std::vector<Part> stock;
        stock.reserve(1);
        stock.emplace_back("A");
        stock.emplace_back("B");
        CHECK(stock.size() == 2);
        CHECK(stock[0].isValid());
        CHECK(stock[1].isValid());
        CHECK(stock[0].sku() == "A");
        CHECK(Part::liveCount() == before + 2);
    }
    CHECK(Part::liveCount() == before);
}

TEST_CASE("case_19") {
    const int before = Part::liveCount();
    try {
        Part scoped{"SCOPED"};
        throw std::runtime_error("test unwind");
    } catch (const std::runtime_error&) {
    }
    CHECK(Part::liveCount() == before);
}

TEST_CASE("case_20") {
    const int before = Mechanic::liveCount();
    {
        Part p{"A", "Фільтр", 100, 3};
        Mechanic original{1, "Артем"};
        REQUIRE(original.issue(p, 1));
        const Mechanic copy{original};
        CHECK(copy.isValid());
        CHECK(copy.employeeId() == 1);
        CHECK(copy.issuedUnits() == 1);
        CHECK(Mechanic::liveCount() == before + 2);
        REQUIRE(original.issue(p, 1));
        CHECK(copy.issuedUnits() == 1);
    }
    CHECK(Mechanic::liveCount() == before);
}
