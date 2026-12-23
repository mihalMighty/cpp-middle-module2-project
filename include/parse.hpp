#pragma once

#include <charconv>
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
// пробовал с requires здесь: не завелось..
std::expected<T, scan_error> parse_number_value(std::string_view input) {
    while (!input.empty() && isspace(input[0]))
        input = input.data() + 1;

    if (input.empty())
        return std::unexpected(scan_error("Empty string for number"));

    if constexpr (std::is_unsigned_v<T>) {
        if (input[0] == '+' || input[0] == '-')
            return std::unexpected(scan_error("Sign found in string for unsigned"));
    } else if constexpr (std::is_floating_point_v<T>) {
        std::string_view tmp(input);
        for (auto ch : tmp)
            ch = tolower(ch);

        if (tmp == "inf")
            return std::unexpected(scan_error("Floating number is inf"));
        if (tmp == "nan")
            return std::unexpected(scan_error("Floating number is nan"));
    }

    T result = 0;

    std::from_chars_result ret;
    if constexpr (std::is_integral_v<T> || std::is_unsigned_v<T>)
        ret = std::from_chars(input.data(), input.data() + input.size(), result);
    else /*if constexpr (std::is_floating_point_v<T>)*/
        ret = std::from_chars(input.data(), input.data() + input.size(), result, std::chars_format::general);

    if (ret.ec == std::errc()) {
        if ((ret.ptr - input.data()) == input.size())
            return result;
        else  // есть лишний хвост
            return std::unexpected(scan_error("Wrong number format"));
    } else if (ret.ec == std::errc::invalid_argument)
        return std::unexpected(scan_error(std::move(std::string(input) + " is not a number")));
    else if (ret.ec == std::errc::result_out_of_range)
        return std::unexpected(scan_error("Number is out of range"));

    return std::unexpected(scan_error("Unknown parsing error"));
}

///////////////
// int types //
///////////////
template <typename T>
concept allowed_int8_type = std::is_same_v<std::remove_cvref_t<T>, int8_t>;
template <typename T>
concept allowed_int16_type = std::is_same_v<std::remove_cvref_t<T>, int16_t>;
template <typename T>
concept allowed_int32_type = std::is_same_v<std::remove_cvref_t<T>, int32_t>;
template <typename T>
concept allowed_int64_type = std::is_same_v<std::remove_cvref_t<T>, int64_t>;

template <typename T>
concept allowed_int_type =
    allowed_int8_type<T> || allowed_int16_type<T> || allowed_int32_type<T> || allowed_int64_type<T>;

////////////////
// uint types //
////////////////
template <typename T>
concept allowed_uint8_type = std::is_same_v<std::remove_cvref_t<T>, uint8_t>;
template <typename T>
concept allowed_uint16_type = std::is_same_v<std::remove_cvref_t<T>, uint16_t>;
template <typename T>
concept allowed_uint32_type = std::is_same_v<std::remove_cvref_t<T>, uint32_t>;
template <typename T>
concept allowed_uint64_type = std::is_same_v<std::remove_cvref_t<T>, uint64_t>;

template <typename T>
concept allowed_uint_type =
    allowed_uint8_type<T> || allowed_uint16_type<T> || allowed_uint32_type<T> || allowed_uint64_type<T>;

////////////////////
// floating types //
////////////////////
template <typename T>
concept allowed_float_type = std::is_same_v<std::remove_cvref_t<T>, float>;
template <typename T>
concept allowed_double_type = std::is_same_v<std::remove_cvref_t<T>, double>;

template <typename T>
concept allowed_floating_type = allowed_float_type<std::remove_cv_t<T>> || allowed_double_type<std::remove_cv_t<T>>;
////////////////////

template <allowed_int_type T>
// без std::remove_cv_t<T> не заведется..
auto parse_value(std::string_view str) -> std::expected<std::remove_cv_t<T>, scan_error> {
    return parse_number_value<std::remove_cv_t<T>>(str);
}

template <allowed_uint_type T>
auto parse_value(std::string_view str) -> std::expected<std::remove_cv_t<T>, scan_error> {
    return parse_number_value<std::remove_cv_t<T>>(str);
}

template <allowed_floating_type T>
auto parse_value(std::string_view str) -> std::expected<std::remove_cv_t<T>, scan_error> {
    return parse_number_value<std::remove_cv_t<T>>(str);
}

//////////////////
// string types //
//////////////////
template <typename T>
concept allowed_string_view_type = std::is_same_v<std::remove_cvref_t<T>, std::string_view>;

template <allowed_string_view_type T>
auto parse_value(std::string_view str) -> std::expected<T, scan_error> {
    return str;
}

template <typename T>
concept allowed_string_type = std::is_same_v<std::remove_cvref_t<T>, std::string>;

template <allowed_string_type T>
auto parse_value(std::string_view str) -> std::expected<T, scan_error> {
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
