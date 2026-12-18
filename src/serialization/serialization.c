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

#include <string.h>

#define BUF_WRITE_FUNC_IMPL(src, len) \
{ \
    u64 i = 0; \
    for (; i < len; ++dst, ++i) \
        *dst = src; \
    return len; \
}

#define BUF_WRITE_F_FUNC_IMPL(cast, len) \
{ \
    u64 i = 0; \
    for (; i < len; ++dst, ++i) \
        *dst = (u8)(*(cast*)&src >> ((len - 1 - i) << 3)); \
    return len; \
}

#define BUF_WRITE_LEN_FUNC_IMPL(type, size, len) \
{ \
    u64 i = 0; \
    const type *end = src + len; \
    for (; src < end; src += !((i + 1) & (size - 1)), ++dst, ++i) \
        *dst = (u8)(*src >> ((i & (size - 1)) << 3)); \
    return size * len; \
}

#define BUF_WRITE_LEN_F_FUNC_IMPL(type, cast, size, len) \
{ \
    u64 i = 0; \
    const type *end = src + len; \
    for (; src < end; src += !((i + 1) & (size - 1)), ++dst, ++i) \
        *dst = (u8)(*(cast*)src >> ((i & (size - 1)) << 3)); \
    return size * len; \
}

#define BUF_READ_FUNC_IMPL(len) \
{ \
    u8 *d = (u8*)dst; \
    const u8 *end = (const u8 *)d + len; \
    for (; d < end; ++src, ++d) \
        *d = *src; \
    return len; \
}

u64 fsl_buf_write_u8(u8 *dst, u8 src) BUF_WRITE_FUNC_IMPL(src, 1)
u64 fsl_buf_write_i8(u8 *dst, i8 src) BUF_WRITE_FUNC_IMPL((u8)src, 1)
u64 fsl_buf_write_u16(u8 *dst, u16 src) BUF_WRITE_FUNC_IMPL((u8)(src >> (i << 3)), 2)
u64 fsl_buf_write_i16(u8 *dst, i16 src) BUF_WRITE_FUNC_IMPL((u8)(src >> (i << 3)), 2)
u64 fsl_buf_write_u32(u8 *dst, u32 src) BUF_WRITE_FUNC_IMPL((u8)(src >> (i << 3)), 4)
u64 fsl_buf_write_i32(u8 *dst, i32 src) BUF_WRITE_FUNC_IMPL((u8)(src >> (i << 3)), 4)
u64 fsl_buf_write_f32(u8 *dst, f32 src) BUF_WRITE_F_FUNC_IMPL(u32, 4)
u64 fsl_buf_write_u64(u8 *dst, u64 src) BUF_WRITE_FUNC_IMPL((u8)(src >> (i << 3)), 8)
u64 fsl_buf_write_i64(u8 *dst, i64 src) BUF_WRITE_FUNC_IMPL((u8)(src >> (i << 3)), 8)
u64 fsl_buf_write_f64(u8 *dst, f64 src) BUF_WRITE_F_FUNC_IMPL(u64, 8)

u64 fsl_buf_read_u8(u8 *dst, const u8 *src) BUF_READ_FUNC_IMPL(1)
u64 fsl_buf_read_i8(i8 *dst, const u8 *src) BUF_READ_FUNC_IMPL(1)
u64 fsl_buf_read_u16(u16 *dst, const u8 *src) BUF_READ_FUNC_IMPL(2)
u64 fsl_buf_read_i16(i16 *dst, const u8 *src) BUF_READ_FUNC_IMPL(2)
u64 fsl_buf_read_u32(u32 *dst, const u8 *src) BUF_READ_FUNC_IMPL(4)
u64 fsl_buf_read_i32(i32 *dst, const u8 *src) BUF_READ_FUNC_IMPL(4)
u64 fsl_buf_read_f32(f32 *dst, const u8 *src) BUF_READ_FUNC_IMPL(4)
u64 fsl_buf_read_u64(u64 *dst, const u8 *src) BUF_READ_FUNC_IMPL(8)
u64 fsl_buf_read_i64(i64 *dst, const u8 *src) BUF_READ_FUNC_IMPL(8)
u64 fsl_buf_read_f64(f64 *dst, const u8 *src) BUF_READ_FUNC_IMPL(8)

u64 fsl_buf_write_len_u8(u8 *dst, const u8 *src, u64 len) BUF_WRITE_LEN_FUNC_IMPL(u8, 1, len)
u64 fsl_buf_write_len_i8(u8 *dst, const i8 *src, u64 len) BUF_WRITE_LEN_FUNC_IMPL(i8, 1, len)
u64 fsl_buf_write_len_u16(u8 *dst, const u16 *src, u64 len) BUF_WRITE_LEN_FUNC_IMPL(u16, 2, len)
u64 fsl_buf_write_len_i16(u8 *dst, const i16 *src, u64 len) BUF_WRITE_LEN_FUNC_IMPL(i16, 2, len)
u64 fsl_buf_write_len_u32(u8 *dst, const u32 *src, u64 len) BUF_WRITE_LEN_FUNC_IMPL(u32, 4, len)
u64 fsl_buf_write_len_i32(u8 *dst, const i32 *src, u64 len) BUF_WRITE_LEN_FUNC_IMPL(i32, 4, len)
u64 fsl_buf_write_len_f32(u8 *dst, const f32 *src, u64 len) BUF_WRITE_LEN_F_FUNC_IMPL(f32, u32, 4, len)
u64 fsl_buf_write_len_u64(u8 *dst, const u64 *src, u64 len) BUF_WRITE_LEN_FUNC_IMPL(u64, 8, len)
u64 fsl_buf_write_len_i64(u8 *dst, const i64 *src, u64 len) BUF_WRITE_LEN_FUNC_IMPL(i64, 8, len)
u64 fsl_buf_write_len_f64(u8 *dst, const f64 *src, u64 len) BUF_WRITE_LEN_F_FUNC_IMPL(f64, u64, 8, len)

u64 fsl_buf_read_len_u8(u8 *dst, const u8 *src, u64 len) BUF_READ_FUNC_IMPL(len)
u64 fsl_buf_read_len_i8(i8 *dst, const u8 *src, u64 len) BUF_READ_FUNC_IMPL(len)
u64 fsl_buf_read_len_u16(u16 *dst, const u8 *src, u64 len) BUF_READ_FUNC_IMPL(len)
u64 fsl_buf_read_len_i16(i16 *dst, const u8 *src, u64 len) BUF_READ_FUNC_IMPL(len)
u64 fsl_buf_read_len_u32(u32 *dst, const u8 *src, u64 len) BUF_READ_FUNC_IMPL(len)
u64 fsl_buf_read_len_i32(i32 *dst, const u8 *src, u64 len) BUF_READ_FUNC_IMPL(len)
u64 fsl_buf_read_len_f32(f32 *dst, const u8 *src, u64 len) BUF_READ_FUNC_IMPL(len)
u64 fsl_buf_read_len_u64(u64 *dst, const u8 *src, u64 len) BUF_READ_FUNC_IMPL(len)
u64 fsl_buf_read_len_i64(i64 *dst, const u8 *src, u64 len) BUF_READ_FUNC_IMPL(len)
u64 fsl_buf_read_len_f64(f64 *dst, const u8 *src, u64 len) BUF_READ_FUNC_IMPL(len)
