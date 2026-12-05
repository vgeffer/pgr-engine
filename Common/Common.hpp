#pragma once

/* Common files */
#include "Exceptions.hpp"        // IWYU pragma: keep
#include "SystemMacros.hpp"      // IWYU pragma: keep
#include <Common/Private/DebugMacros.hpp> // IWYU pragma: keep

#include <cstdint>

#define PGR_NORETURN    [[noreturn]]
#define PGR_NODISCARD   [[nodiscard]]

#define ARRAY_SIZE(array) sizeof(array) / sizeof(array[0])
#define SELF std::remove_pointer<decltype(this)>::type

/* Datatypes */
using i8  = int8_t;
using i16 = int16_t;
using i32 = int32_t;
using i64 = int64_t;

using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;

namespace pgr::Common { 
    static const struct {
        const char Name[16];
        const struct { 
            const uint16_t Major;
            const uint16_t Minor;
            const uint16_t Patch;
        } Version;
    } EngineInfo { "PgrEngine", { 0, 1, 0 } };
}
