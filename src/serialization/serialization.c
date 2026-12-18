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
 *  @brief write data to and read data from buffers in an explicit byte-order.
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

u64 fsl_write_le_u8(void *dst, u8 src) BUF_FUNC_IMPL(fsl_htole8, &src, u8, u8, 1, 1)
u64 fsl_write_le_i8(void *dst, i8 src) BUF_FUNC_IMPL(fsl_htole8, &src, i8, u8, 1, 1)
u64 fsl_write_le_u16(void *dst, u16 src) BUF_FUNC_IMPL(fsl_htole16, &src, u16, u16, 2, 1)
u64 fsl_write_le_i16(void *dst, i16 src) BUF_FUNC_IMPL(fsl_htole16, &src, i16, u16, 2, 1)
u64 fsl_write_le_u32(void *dst, u32 src) BUF_FUNC_IMPL(fsl_htole32, &src, u32, u32, 4, 1)
u64 fsl_write_le_i32(void *dst, i32 src) BUF_FUNC_IMPL(fsl_htole32, &src, i32, u32, 4, 1)
u64 fsl_write_le_f32(void *dst, f32 src) BUF_FUNC_IMPL(fsl_htole32, &src, f32, u32, 4, 1)
u64 fsl_write_le_u64(void *dst, u64 src) BUF_FUNC_IMPL(fsl_htole64, &src, u64, u64, 8, 1)
u64 fsl_write_le_i64(void *dst, i64 src) BUF_FUNC_IMPL(fsl_htole64, &src, i64, u64, 8, 1)
u64 fsl_write_le_f64(void *dst, f64 src) BUF_FUNC_IMPL(fsl_htole64, &src, f64, u64, 8, 1)

u64 fsl_write_le_buf_u8(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htole8, src, u8, u8, 1, len)
u64 fsl_write_le_buf_i8(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htole8, src, i8, u8, 1, len)
u64 fsl_write_le_buf_u16(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htole16, src, u16, u16, 2, len)
u64 fsl_write_le_buf_i16(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htole16, src, i16, u16, 2, len)
u64 fsl_write_le_buf_u32(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htole32, src, u32, u32, 4, len)
u64 fsl_write_le_buf_i32(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htole32, src, i32, u32, 4, len)
u64 fsl_write_le_buf_f32(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htole32, src, f32, u32, 4, len)
u64 fsl_write_le_buf_u64(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htole64, src, u64, u64, 8, len)
u64 fsl_write_le_buf_i64(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htole64, src, i64, u64, 8, len)
u64 fsl_write_le_buf_f64(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htole64, src, f64, u64, 8, len)

u64 fsl_write_be_u8(void *dst, u8 src) BUF_FUNC_IMPL(fsl_htobe8, &src, u8, u8, 1, 1)
u64 fsl_write_be_i8(void *dst, i8 src) BUF_FUNC_IMPL(fsl_htobe8, &src, i8, u8, 1, 1)
u64 fsl_write_be_u16(void *dst, u16 src) BUF_FUNC_IMPL(fsl_htobe16, &src, u16, u16, 2, 1)
u64 fsl_write_be_i16(void *dst, i16 src) BUF_FUNC_IMPL(fsl_htobe16, &src, i16, u16, 2, 1)
u64 fsl_write_be_u32(void *dst, u32 src) BUF_FUNC_IMPL(fsl_htobe32, &src, u32, u32, 4, 1)
u64 fsl_write_be_i32(void *dst, i32 src) BUF_FUNC_IMPL(fsl_htobe32, &src, i32, u32, 4, 1)
u64 fsl_write_be_f32(void *dst, f32 src) BUF_FUNC_IMPL(fsl_htobe32, &src, f32, u32, 4, 1)
u64 fsl_write_be_u64(void *dst, u64 src) BUF_FUNC_IMPL(fsl_htobe64, &src, u64, u64, 8, 1)
u64 fsl_write_be_i64(void *dst, i64 src) BUF_FUNC_IMPL(fsl_htobe64, &src, i64, u64, 8, 1)
u64 fsl_write_be_f64(void *dst, f64 src) BUF_FUNC_IMPL(fsl_htobe64, &src, f64, u64, 8, 1)
                     
u64 fsl_write_be_buf_u8(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htobe8, src, u8, u8, 1, len)
u64 fsl_write_be_buf_i8(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htobe8, src, i8, u8, 1, len)
u64 fsl_write_be_buf_u16(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htobe16, src, u16, u16, 2, len)
u64 fsl_write_be_buf_i16(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htobe16, src, i16, u16, 2, len)
u64 fsl_write_be_buf_u32(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htobe32, src, u32, u32, 4, len)
u64 fsl_write_be_buf_i32(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htobe32, src, i32, u32, 4, len)
u64 fsl_write_be_buf_f32(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htobe32, src, f32, u32, 4, len)
u64 fsl_write_be_buf_u64(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htobe64, src, u64, u64, 8, len)
u64 fsl_write_be_buf_i64(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htobe64, src, i64, u64, 8, len)
u64 fsl_write_be_buf_f64(void *dst, const void *src, u64 len) BUF_FUNC_IMPL(fsl_htobe64, src, f64, u64, 8, len)
