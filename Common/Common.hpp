#pragma once

/* Common files */
#include "Exceptions.hpp"        // IWYU pragma: keep
#include <Common/Private/SystemMacros.hpp> // IWYU pragma: keep
#include <Common/Private/DebugMacros.hpp> // IWYU pragma: keep


#define PGR_NORETURN    [[noreturn]]
#define PGR_NODISCARD   [[nodiscard]]

#define ARRAY_SIZE(array) sizeof(array) / sizeof(array[0])
#define SELF std::remove_pointer<decltype(this)>::type

/* Datatypes */
using i8  = signed char;
using i16 = signed short;
using i32 = signed int;
using i64 = signed long long;

using u8  = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = unsigned long long;

namespace pgr::Common { 

    constexpr static char EngineName[] = "PgrEngine\00";
    constexpr static u16  EngineVersionMajor = 0;
    constexpr static u16  EngineVersionMinor = 0;
    constexpr static u16  EngineVersionPatch = 0;

}
