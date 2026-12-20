#pragma once

#include <cmath>
#include <cstdint>
#include <expected>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "types.hpp"

namespace stdx::details {

template <typename T>
auto parse_value(std::string_view str) -> std::expected<T, scan_error> {
    return {};
}

template <typename T>
auto get_digits(size_t i, std::string_view str) -> std::expected<T, scan_error> {
    T result = 0;
    for (; i < str.size(); ++i) {
        if (!std::isdigit(str[i]))
            return std::unexpected(scan_error("Invalid digit"));
        result = result * 10 + (str[i] - '0');
    }
    return result;
}

///////////////
// int types //
///////////////
template <typename T>
auto parse_int_value(std::string_view str) -> std::expected<T, scan_error> {
    if (str.empty())
        return std::unexpected(scan_error("Empty int"));

    bool negative = false;
    size_t i = 0;

    if (str[0] == '-') {
        negative = true;
        ++i;
    } else if (str[0] == '+')
        ++i;

    auto result = get_digits<T>(i, str);

    if (!result)
        return std::unexpected(std::move(result.error()));
    return negative ? -*result : *result;
}

template <>
auto parse_value<int8_t>(std::string_view str) -> std::expected<int8_t, scan_error> {
    return parse_int_value<int8_t>(str);
}

template <>
auto parse_value<const int8_t>(std::string_view str) -> std::expected<const int8_t, scan_error> {
    return parse_int_value<int8_t>(str);
}

template <>
auto parse_value<volatile int8_t>(std::string_view str) -> std::expected<volatile int8_t, scan_error> {
    return parse_int_value<int8_t>(str);
}

template <>
auto parse_value<int16_t>(std::string_view str) -> std::expected<int16_t, scan_error> {
    return parse_int_value<int16_t>(str);
}

template <>
auto parse_value<const int16_t>(std::string_view str) -> std::expected<const int16_t, scan_error> {
    return parse_int_value<int16_t>(str);
}

template <>
auto parse_value<volatile int16_t>(std::string_view str) -> std::expected<volatile int16_t, scan_error> {
    return parse_int_value<int16_t>(str);
}

template <>
auto parse_value<int32_t>(std::string_view str) -> std::expected<int32_t, scan_error> {
    return parse_int_value<int32_t>(str);
}

template <>
auto parse_value<const int32_t>(std::string_view str) -> std::expected<const int32_t, scan_error> {
    return parse_int_value<int32_t>(str);
}

template <>
auto parse_value<volatile int32_t>(std::string_view str) -> std::expected<volatile int32_t, scan_error> {
    return parse_int_value<int32_t>(str);
}

template <>
auto parse_value<int64_t>(std::string_view str) -> std::expected<int64_t, scan_error> {
    return parse_int_value<int64_t>(str);
}

template <>
auto parse_value<const int64_t>(std::string_view str) -> std::expected<const int64_t, scan_error> {
    return parse_int_value<int64_t>(str);
}

template <>
auto parse_value<volatile int64_t>(std::string_view str) -> std::expected<volatile int64_t, scan_error> {
    return parse_int_value<int64_t>(str);
}

////////////////////
// unsigned types //
////////////////////
template <typename T>
auto parse_unsigned_value(std::string_view str) -> std::expected<T, scan_error> {
    if (str.empty())
        return std::unexpected(scan_error("Empty unsigned"));

    if (str[0] == '-' || str[0] == '+')
        return std::unexpected(scan_error("Sign found in string for unsigned"));

    auto result = get_digits<T>(0, str);

    if (!result)
        return std::unexpected(std::move(result.error()));
    return *result;
}

template <>
auto parse_value<uint8_t>(std::string_view str) -> std::expected<uint8_t, scan_error> {
    return parse_unsigned_value<uint8_t>(str);
}

template <>
auto parse_value<const uint8_t>(std::string_view str) -> std::expected<const uint8_t, scan_error> {
    return parse_unsigned_value<uint8_t>(str);
}

template <>
auto parse_value<volatile uint8_t>(std::string_view str) -> std::expected<volatile uint8_t, scan_error> {
    return parse_unsigned_value<uint8_t>(str);
}

template <>
auto parse_value<uint16_t>(std::string_view str) -> std::expected<uint16_t, scan_error> {
    return parse_unsigned_value<uint16_t>(str);
}

template <>
auto parse_value<const uint16_t>(std::string_view str) -> std::expected<const uint16_t, scan_error> {
    return parse_unsigned_value<uint16_t>(str);
}
template <>

auto parse_value<volatile uint16_t>(std::string_view str) -> std::expected<volatile uint16_t, scan_error> {
    return parse_unsigned_value<uint16_t>(str);
}

template <>
auto parse_value<uint32_t>(std::string_view str) -> std::expected<uint32_t, scan_error> {
    return parse_unsigned_value<uint32_t>(str);
}

template <>
auto parse_value<const uint32_t>(std::string_view str) -> std::expected<const uint32_t, scan_error> {
    return parse_unsigned_value<uint32_t>(str);
}
template <>
auto parse_value<volatile uint32_t>(std::string_view str) -> std::expected<volatile uint32_t, scan_error> {
    return parse_unsigned_value<uint32_t>(str);
}

template <>
auto parse_value<uint64_t>(std::string_view str) -> std::expected<uint64_t, scan_error> {
    return parse_unsigned_value<uint64_t>(str);
}

template <>
auto parse_value<const uint64_t>(std::string_view str) -> std::expected<const uint64_t, scan_error> {
    return parse_unsigned_value<uint64_t>(str);
}

template <>
auto parse_value<volatile uint64_t>(std::string_view str) -> std::expected<volatile uint64_t, scan_error> {
    return parse_unsigned_value<uint64_t>(str);
}

/////////////////
// float types //
/////////////////
template <typename T>
auto parse_float_value(std::string_view str) -> std::expected<T, scan_error> {
    const char *begin = str.data();
    char *end;

    if constexpr (std::is_same_v<T, float>) {
        float result = std::strtof(begin, &end);

        if (str.empty())
            return std::unexpected(scan_error{"Empty float"});
        else if (begin == end || (end - begin != str.size()))  // "abc" || "abc123" || "123abc"
            return std::unexpected(scan_error{"Invalid digits in float"});
        else if (std::isinf(result))
            return std::unexpected(scan_error{"Float value is inf"});
        else if (std::isnan(result))
            return std::unexpected(scan_error{"Float value is nan"});

        return result;
    } else if constexpr (std::is_same_v<T, double>) {
        double result = std::strtod(begin, &end);

        if (str.empty())
            return std::unexpected(scan_error{"Empty double"});
        else if (begin == end || (end - begin != str.size()))  // "abc" || "abc123" || "123abc"
            return std::unexpected(scan_error{"Invalid digits in double"});
        else if (std::isinf(result))
            return std::unexpected(scan_error{"Double value is inf"});
        else if (std::isnan(result))
            return std::unexpected(scan_error{"Double value is nan"});

        return result;
    } else
        return std::unexpected(scan_error{"Neither float nor double type"});
}

template <>
auto parse_value<float>(std::string_view str) -> std::expected<float, scan_error> {
    return parse_float_value<float>(str);
}

template <>
auto parse_value<const float>(std::string_view str) -> std::expected<const float, scan_error> {
    return parse_float_value<float>(str);
}

template <>
auto parse_value<volatile float>(std::string_view str) -> std::expected<volatile float, scan_error> {
    return parse_float_value<float>(str);
}

template <>
auto parse_value<double>(std::string_view str) -> std::expected<double, scan_error> {
    return parse_float_value<double>(str);
}

template <>
auto parse_value<const double>(std::string_view str) -> std::expected<const double, scan_error> {
    return parse_float_value<double>(str);
}

template <>
auto parse_value<volatile double>(std::string_view str) -> std::expected<volatile double, scan_error> {
    return parse_float_value<double>(str);
}

//////////////////
// string types //
//////////////////
template <>
auto parse_value<std::string_view>(std::string_view str) -> std::expected<std::string_view, scan_error> {
    return std::move(str);
}

template <>
auto parse_value<const std::string_view>(std::string_view str) -> std::expected<const std::string_view, scan_error> {
    return std::move(str);
}

template <>
auto parse_value<volatile std::string_view>(std::string_view str)
    -> std::expected<volatile std::string_view, scan_error> {
    return std::move(str);
}

template <>
auto parse_value<std::string>(std::string_view str) -> std::expected<std::string, scan_error> {
    return std::string{str.data(), str.size()};
}

template <>
auto parse_value<const std::string>(std::string_view str) -> std::expected<const std::string, scan_error> {
    return std::string{str.data(), str.size()};
}

template <>
auto parse_value<volatile std::string>(std::string_view str) -> std::expected<volatile std::string, scan_error> {
    return std::string{str.data(), str.size()};
}
//////////////////

// Функция для парсинга значения с учетом спецификатора формата
template <typename T>
auto parse_value_with_format(std::string_view fmt, std::string_view input) -> std::expected<T, scan_error> {
    if (fmt == "")
        return parse_value<T>(input);

    // Инкапсуляция логики преобразования подстроки исходных данных в конкретный тип на основе спецификатора
    if (fmt == "%d") {  // "%d"
        if constexpr (std::is_integral_v<T>)
            return parse_value<T>(input);
        else
            // Возврат ошибки scan_error в случае несоответствия переданного типа и спецификатора конвертации
            return std::unexpected(scan_error("Type mismatch for %d"));
    } else if (fmt == "%u") {  // "%u"
        if constexpr (std::is_unsigned_v<T>)
            return parse_value<T>(input);
        else
            return std::unexpected(scan_error("Type mismatch for %u"));
    } else if (fmt == "%f") {  // "%f"
        if constexpr (std::is_floating_point_v<T>)
            return parse_value<T>(input);
        else
            return std::unexpected(scan_error("Type mismatch for %f"));
    } else if (fmt == "%s") {  // "%s"
        if constexpr (!std::is_integral_v<T> && !std::is_unsigned_v<T> && !std::is_floating_point_v<T>)
            return parse_value<T>(input);
        else
            return std::unexpected(scan_error("Type mismatch for %s"));
    } else
        return std::unexpected(scan_error("Unknown specifier"));
}

// Функция для проверки корректности входных данных и выделения из обеих строк интересующих данных для парсинга
template <typename... Ts>
std::expected<std::pair<std::vector<std::string_view>, std::vector<std::string_view>>, scan_error>
parse_sources(std::string_view format, std::string_view input) {
    std::vector<std::string_view> format_parts;  // Части формата между {}
    std::vector<std::string_view> input_parts;
    size_t start = 0;
    while (true) {
        size_t open = format.find('{', start);
        if (open == std::string_view::npos) {
            break;
        }
        size_t close = format.find('}', open);
        if (close == std::string_view::npos) {
            break;
        }

        // Если между предыдущей } и текущей { есть текст,
        // проверяем его наличие во входной строке
        if (open > start) {
            std::string_view between = format.substr(start, open - start);
            auto pos = input.find(between);
            if (input.size() < between.size() || pos == std::string_view::npos) {
                return std::unexpected(scan_error{"Unformatted text in input and format string are different"});
            }
            if (start != 0) {
                input_parts.emplace_back(input.substr(0, pos));
            }

            input = input.substr(pos + between.size());
        }

        // Сохраняем спецификатор формата (то, что между {})
        format_parts.push_back(format.substr(open + 1, close - open - 1));
        start = close + 1;
    }

    // Проверяем оставшийся текст после последней }
    if (start < format.size()) {
        std::string_view remaining_format = format.substr(start);
        auto pos = input.find(remaining_format);
        if (input.size() < remaining_format.size() || pos == std::string_view::npos) {
            return std::unexpected(scan_error{"Unformatted text in input and format string are different"});
        }
        input_parts.emplace_back(input.substr(0, pos));
        input = input.substr(pos + remaining_format.size());
    } else {
        input_parts.emplace_back(input);
    }
    return std::pair{format_parts, input_parts};  // выход в том же порядке, что и вход !!
}

}  // namespace stdx::details
