#include <gtest/gtest.h>
#include <string>
#include <string_view>

#include "scan.hpp"

/*TEST(ScanTest, SimpleTest) {

    std::print("Hello\n");

    auto result = stdx::scan<std::string>("number", "{}");
    ASSERT_FALSE(result);
}*/

//  Тесты успеха для int
TEST(ScanTest, TestIntSuccess) {
    // Примеры значений
    // (1  << 7)-1 // 127
    // (1  <<15)-1 // 32767
    // (1  <<31)-1 // 2147483647
    // (1ll<<63)-1 // 9223372036854775807

    auto res = stdx::scan<int8_t, int16_t, int32_t, int64_t>("{%d} {%d} {%d} {%d}",
                                                             "-127 32767 -2147483647 9223372036854775807");
    ASSERT_TRUE(res);

    auto [i8, i16, i32, i64] = res.value().values();

    bool success = std::is_same_v<decltype(i8), int8_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(i8 == -127);
    success = std::is_same_v<decltype(i16), int16_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(i16 == 32767);
    success = std::is_same_v<decltype(i32), int32_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(i32 == -2147483647);
    success = std::is_same_v<decltype(i64), int64_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(i64 == 9223372036854775807);
}

TEST(ScanTest, TestIntCVSuccess) {
    auto res = stdx::scan<const int8_t, volatile int16_t, const int32_t, volatile int64_t>(
        "{%d} {%d} {%d} {%d}", "-127 32767 -2147483647 9223372036854775807");
    ASSERT_TRUE(res);

    auto [i8, i16, i32, i64] = res.value().values();

    bool success = std::is_same_v<decltype(i8), const int8_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(i8 == -127);
    success = std::is_same_v<decltype(i16), volatile int16_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(i16 == 32767);
    success = std::is_same_v<decltype(i32), const int32_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(i32 == -2147483647);
    success = std::is_same_v<decltype(i64), volatile int64_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(i64 == 9223372036854775807);
}

//  Тест неуспеха для int
TEST(ScanTest, TestIntFailure) {
    {
        auto res = stdx::scan<int *>("{%d}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<const int *>("{%d}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<int &>("{%d}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<const int &>("{%d}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<float>("{%d}", "123");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type mismatch for %d");
    }

    auto res = stdx::scan<int8_t>("{%d}", "");
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.error().message == "Empty string for number");

    res = stdx::scan<int8_t>("{%d}", "abc");
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.error().message == "abc is not a number");
}

//  Тест успеха для unsigned
TEST(ScanTest, TestUnsignedSuccess) {
    // Примеры значений
    // (1  << 8)-1 // 255
    // (1  <<16)-1 // 65535
    // (1  <<32)-1 // 4294967295
    // (1ll<<64)-1 // 18446744073709551615

    auto res = stdx::scan<uint8_t, uint16_t, uint32_t, uint64_t>("{%u} {%u} {%u} {%u}",
                                                                 "255 65535 4294967295 18446744073709551615");
    ASSERT_TRUE(res);

    auto [u8, u16, u32, u64] = res.value().values();

    bool success = std::is_same_v<decltype(u8), uint8_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(u8 == 255);
    success = std::is_same_v<decltype(u16), uint16_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(u16 == 65535);
    success = std::is_same_v<decltype(u32), uint32_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(u32 == 4294967295);
    success = std::is_same_v<decltype(u64), uint64_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(u64 == 18446744073709551615u);
}

TEST(ScanTest, TestUnsignedCVSuccess) {
    auto res = stdx::scan<const uint8_t, volatile uint16_t, const uint32_t, volatile uint64_t>(
        "{%u} {%u} {%u} {%u}", "255 65535 4294967295 18446744073709551615");
    ASSERT_TRUE(res);

    auto [u8, u16, u32, u64] = res.value().values();

    bool success = std::is_same_v<decltype(u8), const uint8_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(u8 == 255);
    success = std::is_same_v<decltype(u16), volatile uint16_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(u16 == 65535);
    success = std::is_same_v<decltype(u32), const uint32_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(u32 == 4294967295);
    success = std::is_same_v<decltype(u64), volatile uint64_t>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(u64 == 18446744073709551615u);
}

//  Тест неуспеха для unsigned
TEST(ScanTest, TestUnsignedFailure) {
    {
        auto res = stdx::scan<unsigned *>("{%u}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<const unsigned *>("{%u}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<unsigned &>("{%u}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<const unsigned &>("{%u}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<float>("{%u}", "123");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type mismatch for %u");
    }

    auto res = stdx::scan<uint8_t>("{%u}", "");
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.error().message == "Empty string for number");

    res = stdx::scan<uint8_t>("{%u}", "-1");
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.error().message == "Sign found in string for unsigned");

    res = stdx::scan<uint8_t>("{%u}", "abc");
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.error().message == "abc is not a number");
}

// Тест успеха для ЧПТ
TEST(ScanTest, TestFloatSuccess) {
    auto res = stdx::scan<float, double>("{%f} {%f}", "1.2 -34.567");

    ASSERT_TRUE(res);

    auto [ff, dd] = res.value().values();

    bool success = std::is_same_v<decltype(ff), float>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(ff == (float)1.2);
    success = std::is_same_v<decltype(dd), double>;
    ASSERT_TRUE(success);
    ASSERT_DOUBLE_EQ(dd, -34.567);
}

TEST(ScanTest, TestFloatCVSuccess) {
    auto res = stdx::scan<const float, volatile double>("{%f} {%f}", "1.2 -34.567");

    ASSERT_TRUE(res);

    auto [ff, dd] = res.value().values();

    bool success = std::is_same_v<decltype(ff), const float>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(ff == (float)1.2);
    success = std::is_same_v<decltype(dd), volatile double>;
    ASSERT_TRUE(success);
    ASSERT_DOUBLE_EQ(dd, -34.567);
}

// Тест неуспеха для ЧПТ
TEST(ScanTest, TestFloatFailure) {
    {
        auto res = stdx::scan<float *>("{%f}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<const float *>("{%f}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<float &>("{%f}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<const float &>("{%f}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<int>("{%f}", "123");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type mismatch for %f");
    }

    auto res = stdx::scan<float>("{%f}", "");
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.error().message == "Empty string for number");

    res = stdx::scan<float>("{%f}", "abc");
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.error().message == "abc is not a number");

    res = stdx::scan<float>("{%f}", "abc123");
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.error().message == "abc123 is not a number");

    res = stdx::scan<float>("{%f}", "123abc");
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.error().message == "Wrong number format");

    res = stdx::scan<float>("{%f}", "inf");
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.error().message == "Floating number is inf");

    res = stdx::scan<float>("{%f}", "nan");
    ASSERT_FALSE(res);
    ASSERT_TRUE(res.error().message == "Floating number is nan");
}

// Тест успеха для строк
TEST(ScanTest, TestStringSuccess) {
    auto res = stdx::scan<std::string_view, std::string>("{%s} {%s}", "Hello world");

    ASSERT_TRUE(res);

    auto [sv, ss] = res.value().values();

    bool success = std::is_same_v<decltype(sv), std::string_view>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(sv == "Hello");
    success = std::is_same_v<decltype(ss), std::string>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(ss == "world");
}

TEST(ScanTest, TestStringCVSuccess) {
    // для string только const...
    auto res = stdx::scan<const std::string_view, const std::string>("{%s} {%s}", "Hello world");

    ASSERT_TRUE(res);

    auto [sv, ss] = res.value().values();

    bool success = std::is_same_v<decltype(sv), const std::string_view>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(sv == "Hello");
    success = std::is_same_v<decltype(ss), const std::string>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(ss == "world");
}

// Тест неуспеха для строк
TEST(ScanTest, TestStringFailure) {
    {
        auto res = stdx::scan<std::string *>("{%s}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<const std::string *>("{%s}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<std::string &>("{%s}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<const std::string &>("{%s}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type not supported");
    }

    {
        auto res = stdx::scan<int>("{%s}", "123");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Type mismatch for %s");
    }
}

// Тест успеха для разнотипных данных
TEST(ScanTest, TestMiscSuccess) {
    auto res = stdx::scan<int, unsigned, double, std::string>("{} {} {} {}", "-12 34 4.5 \"Hello\"");

    ASSERT_TRUE(res);

    auto [ii, uu, dd, ss] = res.value().values();

    bool success = std::is_same_v<decltype(ii), int>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(ii == -12);
    success = std::is_same_v<decltype(uu), unsigned>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(uu == 34);
    success = std::is_same_v<decltype(dd), double>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(dd == 4.5);
    success = std::is_same_v<decltype(ss), std::string>;
    ASSERT_TRUE(success);
    ASSERT_TRUE(ss == "\"Hello\"");
}

// Оставшиеся ошибки
TEST(ScanTest, TestunknownSpecifier) {
    {  // Неизвестный спецификатор
        auto res = stdx::scan<int>("{%dd}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Unknown specifier");
    }

    {  // Большшее число плейсхолдеров
        auto res = stdx::scan<int>("{%d} {}", "-12");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Unformatted text in input and format string are different");
    }

    {  // Меньшее число плейсхолдеров
        auto res = stdx::scan<int>("{%d}", "-12 34");
        ASSERT_FALSE(res);
        ASSERT_TRUE(res.error().message == "Wrong number format");
    }
}
