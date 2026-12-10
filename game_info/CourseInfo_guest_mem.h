#pragma once

#include <cstdint>

// Guest loads at a 32-bit EA (used where the compiler must not fold base+offset).
u32 CourseInfo_guest_ld32(uint32_t ea);
u8 CourseInfo_guest_ld8(uint32_t ea);