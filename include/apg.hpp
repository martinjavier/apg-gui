// SPDX-FileCopyrightText: 2026 Martín Javier Del Percio Santamaria <martinjavierd@gmail.com>
// SPDX-License-Identifier: Apache-2.0

#ifndef APG_HPP
#define APG_HPP

#include <array>
#include <cstddef>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

namespace apg {

// ---------------------------------------------------------------------------
// Constantes de rango
// ---------------------------------------------------------------------------
inline constexpr std::size_t MIN_LEN   = 4;
inline constexpr std::size_t MAX_LEN   = 128;
inline constexpr std::size_t MIN_COUNT = 1;
inline constexpr std::size_t MAX_COUNT = 100;

inline constexpr const char* VERSION = "1.0.0";

// ---------------------------------------------------------------------------
// Grupos de caracteres
// ---------------------------------------------------------------------------
enum class Group {
    Upper,   // A-Z  (26)
    Lower,   // a-z  (26)
    Digits,  // 0-9  (10)
    Symbols  // ASCII imprimible (32)
};

inline constexpr std::array<Group, 4> ALL_GROUPS = {
    Group::Upper, Group::Lower, Group::Digits, Group::Symbols
};

// ---------------------------------------------------------------------------
// Configuración y resultado del parseo
// ---------------------------------------------------------------------------
struct Config {
    std::size_t length = 0;
    std::vector<Group> groups;
    std::size_t count = 1;
};

struct ParseResult {
    enum class Kind { Error, Help, Version, Generate };

    Kind        kind   = Kind::Error;
    std::string error;
    Config      config;
};

// ---------------------------------------------------------------------------
// API
// ---------------------------------------------------------------------------
/// Inyectable para pruebas con RNG determinista.
using RandomIndex = std::function<std::size_t(std::size_t)>;

std::string_view group_chars(Group g);

ParseResult parse_args(const std::vector<std::string>& args);

std::size_t os_random_index(std::size_t bound);

std::string generate(std::size_t length, const std::vector<Group>& groups);

std::string generate_with(const RandomIndex& rng,
                          std::size_t length,
                          const std::vector<Group>& groups);

std::string help_text();

}  // namespace apg

#endif  // APG_HPP
