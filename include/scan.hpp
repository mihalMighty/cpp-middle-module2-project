#pragma once

#include "parse.hpp"
#include <optional>
#include <type_traits>

namespace stdx {

// замените болванку функции scan на рабочую версию
/*template <typename... Ts>
std::expected<details::scan_result<Ts...>, details::scan_error> scan(std::string_view input, std::string_view format) {
    return std::unexpected(details::scan_error{"Dumb implementation"});
}*/

// Концепт разрешенных типов
template <typename T>
concept base_allowed_type =
    !std::is_reference_v<T> && !std::is_pointer_v<T> &&
    (std::is_same_v<T, int8_t> || std::is_same_v<T, int16_t> || std::is_same_v<T, int32_t> ||
     std::is_same_v<T, int64_t> || std::is_same_v<T, uint8_t> || std::is_same_v<T, uint16_t> ||
     std::is_same_v<T, uint32_t> || std::is_same_v<T, uint64_t> || std::is_same_v<T, float> ||
     std::is_same_v<T, double> || std::is_same_v<T, std::string_view> || std::is_same_v<T, std::string>);

template <typename T>
concept allowed_scan_type =
    (base_allowed_type<T> || ((std::is_const_v<T> || std::is_volatile_v<T>) &&
                              base_allowed_type<std::remove_const_t<std::remove_volatile_t<T>>>));

// Функция разбора
template <allowed_scan_type... Ts>
auto scan(std::string_view format, std::string_view data)
    -> std::expected<details::scan_result<Ts...>, details::scan_error> {
    using namespace details;

    auto sources = parse_sources(format, data);
    if (!sources)
        return std::unexpected(scan_error(sources.error()));

    auto [format_parts, data_parts] = sources.value();

    if (format_parts.size() != sizeof...(Ts)) {
        return std::unexpected(scan_error("Mismatch in number of placeholders and types"));
    }

    // 1) Формирование кортежа результатов парсинга
    auto parsed_results = [&]<std::size_t... I>(std::index_sequence<I...>) {
        return std::make_tuple(parse_value_with_format<std::tuple_element_t<I, std::tuple<Ts...>>>(
            format_parts[I], data_parts[I])...  // fold expression для parse_value_with_format
        );
    }(std::index_sequence_for<Ts...>());  // вызов по месту

    // 2) Проверка наличия ошибок
    std::optional<scan_error> first_error;

    [&]<std::size_t... I>(std::index_sequence<I...>) {
        ((void)(
            [&]() {
                // До первой найденной ошибки
                if (!first_error && !std::get<I>(parsed_results)) {
                    first_error.emplace(std::get<I>(parsed_results).error());
                }
            }(),... // fold expression для лямбды через ','
        ));
    }(std::index_sequence_for<Ts...>());

    // Вернуть первую найденную ошибку
    if (first_error) {
        return std::unexpected(*first_error);
    }

    // 3) Ошибок нет - формирование кортежа разобранных значений
    auto values_tuple = [&]<std::size_t... I>(std::index_sequence<I...>) {
        return std::make_tuple(*std::get<I>(parsed_results)...  // fold expression для get
        );
    }(std::index_sequence_for<Ts...>());

    return scan_result<Ts...>{std::move(values_tuple)};
}

}  // namespace stdx
