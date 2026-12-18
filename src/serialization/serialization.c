/**
 *  Copyright 2026 Lily Awertnex
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/**
 *  @file serialization.c
 *
 *  @brief write data to and read data from byte buffers.
 */

#include "serialization.h"
#include "serialization_endianness.h"

#include <string.h>

#define BUF_FUNC_IMPL(func, src, type_src, type_dst, size, len) \
{ \
    type_dst b = 0; \
    const type_src *s = (const type_src *)src; \
    const type_src *e = s + len; \
    type_dst *d = (type_dst*)dst; \
    for (; s < e; ++s, ++d) \
    { \
        memcpy((void*)&b, (const void*)s, size); \
        b = func(b); \
        memcpy((void*)d, (const void*)&b, size); \
    } \
    return size * len; \
}

u64 fsl_buf_write_u8(u8 *dst, u8 src) BUF_FUNC_IMPL(fsl_htole8, &src, u8, u8, 1, 1)
u64 fsl_buf_write_i8(u8 *dst, i8 src) BUF_FUNC_IMPL(fsl_htole8, &src, i8, u8, 1, 1)
u64 fsl_buf_write_u16(u8 *dst, u16 src) BUF_FUNC_IMPL(fsl_htole16, &src, u16, u16, 2, 1)
u64 fsl_buf_write_i16(u8 *dst, i16 src) BUF_FUNC_IMPL(fsl_htole16, &src, i16, u16, 2, 1)
u64 fsl_buf_write_u32(u8 *dst, u32 src) BUF_FUNC_IMPL(fsl_htole32, &src, u32, u32, 4, 1)
u64 fsl_buf_write_i32(u8 *dst, i32 src) BUF_FUNC_IMPL(fsl_htole32, &src, i32, u32, 4, 1)
u64 fsl_buf_write_f32(u8 *dst, f32 src) BUF_FUNC_IMPL(fsl_htole32, &src, f32, u32, 4, 1)
u64 fsl_buf_write_u64(u8 *dst, u64 src) BUF_FUNC_IMPL(fsl_htole64, &src, u64, u64, 8, 1)
u64 fsl_buf_write_i64(u8 *dst, i64 src) BUF_FUNC_IMPL(fsl_htole64, &src, i64, u64, 8, 1)
u64 fsl_buf_write_f64(u8 *dst, f64 src) BUF_FUNC_IMPL(fsl_htole64, &src, f64, u64, 8, 1)

u64 fsl_buf_read_u8(u8 *dst, const u8 *src) BUF_FUNC_IMPL(fsl_htole8, src, u8, u8, 1, 1)
u64 fsl_buf_read_i8(i8 *dst, const u8 *src) BUF_FUNC_IMPL(fsl_htole8, src, i8, u8, 1, 1)
u64 fsl_buf_read_u16(u16 *dst, const u8 *src) BUF_FUNC_IMPL(fsl_htole16, src, u16, u16, 2, 1)
u64 fsl_buf_read_i16(i16 *dst, const u8 *src) BUF_FUNC_IMPL(fsl_htole16, src, i16, u16, 2, 1)
u64 fsl_buf_read_u32(u32 *dst, const u8 *src) BUF_FUNC_IMPL(fsl_htole32, src, u32, u32, 4, 1)
u64 fsl_buf_read_i32(i32 *dst, const u8 *src) BUF_FUNC_IMPL(fsl_htole32, src, i32, u32, 4, 1)
u64 fsl_buf_read_f32(f32 *dst, const u8 *src) BUF_FUNC_IMPL(fsl_htole32, src, f32, u32, 4, 1)
u64 fsl_buf_read_u64(u64 *dst, const u8 *src) BUF_FUNC_IMPL(fsl_htole64, src, u64, u64, 8, 1)
u64 fsl_buf_read_i64(i64 *dst, const u8 *src) BUF_FUNC_IMPL(fsl_htole64, src, i64, u64, 8, 1)
u64 fsl_buf_read_f64(f64 *dst, const u8 *src) BUF_FUNC_IMPL(fsl_htole64, src, f64, u64, 8, 1)

u64 fsl_buf_write_len_u8(u8 *dst, const u8 *src, u64 len) BUF_FUNC_IMPL(fsl_htole8, src, u8, u8, 1, len)
u64 fsl_buf_write_len_i8(u8 *dst, const i8 *src, u64 len) BUF_FUNC_IMPL(fsl_htole8, src, i8, u8, 1, len)
u64 fsl_buf_write_len_u16(u8 *dst, const u16 *src, u64 len) BUF_FUNC_IMPL(fsl_htole16, src, u16, u16, 2, len)
u64 fsl_buf_write_len_i16(u8 *dst, const i16 *src, u64 len) BUF_FUNC_IMPL(fsl_htole16, src, i16, u16, 2, len)
u64 fsl_buf_write_len_u32(u8 *dst, const u32 *src, u64 len) BUF_FUNC_IMPL(fsl_htole32, src, u32, u32, 4, len)
u64 fsl_buf_write_len_i32(u8 *dst, const i32 *src, u64 len) BUF_FUNC_IMPL(fsl_htole32, src, i32, u32, 4, len)
u64 fsl_buf_write_len_f32(u8 *dst, const f32 *src, u64 len) BUF_FUNC_IMPL(fsl_htole32, src, f32, u32, 4, len)
u64 fsl_buf_write_len_u64(u8 *dst, const u64 *src, u64 len) BUF_FUNC_IMPL(fsl_htole64, src, u64, u64, 8, len)
u64 fsl_buf_write_len_i64(u8 *dst, const i64 *src, u64 len) BUF_FUNC_IMPL(fsl_htole64, src, i64, u64, 8, len)
u64 fsl_buf_write_len_f64(u8 *dst, const f64 *src, u64 len) BUF_FUNC_IMPL(fsl_htole64, src, f64, u64, 8, len)

u64 fsl_buf_read_len_u8(u8 *dst, const u8 *src, u64 len) BUF_FUNC_IMPL(fsl_htole8, src, u8, u8, 1, len)
u64 fsl_buf_read_len_i8(i8 *dst, const u8 *src, u64 len) BUF_FUNC_IMPL(fsl_htole8, src, i8, u8, 1, len)
u64 fsl_buf_read_len_u16(u16 *dst, const u8 *src, u64 len) BUF_FUNC_IMPL(fsl_htole16, src, u16, u16, 2, len)
u64 fsl_buf_read_len_i16(i16 *dst, const u8 *src, u64 len) BUF_FUNC_IMPL(fsl_htole16, src, i16, u16, 2, len)
u64 fsl_buf_read_len_u32(u32 *dst, const u8 *src, u64 len) BUF_FUNC_IMPL(fsl_htole32, src, u32, u32, 4, len)
u64 fsl_buf_read_len_i32(i32 *dst, const u8 *src, u64 len) BUF_FUNC_IMPL(fsl_htole32, src, i32, u32, 4, len)
u64 fsl_buf_read_len_f32(f32 *dst, const u8 *src, u64 len) BUF_FUNC_IMPL(fsl_htole32, src, f32, u32, 4, len)
u64 fsl_buf_read_len_u64(u64 *dst, const u8 *src, u64 len) BUF_FUNC_IMPL(fsl_htole64, src, u64, u64, 8, len)
u64 fsl_buf_read_len_i64(i64 *dst, const u8 *src, u64 len) BUF_FUNC_IMPL(fsl_htole64, src, i64, u64, 8, len)
u64 fsl_buf_read_len_f64(f64 *dst, const u8 *src, u64 len) BUF_FUNC_IMPL(fsl_htole64, src, f64, u64, 8, len)
