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

#define SERIALIZE_DATA_FUNC_IMPL(src, size, len) \
{ \
    memcpy((void*)dst, (const void *)src, size * len); \
    return size * len; \
}

#define SERIALIZE_ENDIAN_FUNC_IMPL(func, src, type, size) \
{ \
    type tmp = 0; \
    memcpy((void*)&tmp, (const void *)src, size); \
    tmp = func(tmp); \
    memcpy((void*)dst, (const void *)&tmp, size); \
    return size; \
}

#define SERIALIZE_ENDIAN_BUF_FUNC_IMPL(func, src, type, size, len) \
{ \
    type b = 0; \
    const type *s = (const type *)src; \
    const type *e = s + len; \
    type *d = (type*)dst; \
    for (; s < e; ++s, ++d) \
    { \
        memcpy((void*)&b, (const void *)s, size); \
        b = func(b); \
        memcpy((void*)d, (const void *)&b, size); \
    } \
    return size * len; \
}


u64 fsl_write_data_u8(void *dst, u8 src) SERIALIZE_DATA_FUNC_IMPL(&src, 1, 1)
u64 fsl_write_data_i8(void *dst, i8 src) SERIALIZE_DATA_FUNC_IMPL(&src, 1, 1)
u64 fsl_write_data_u16(void *dst, u16 src) SERIALIZE_DATA_FUNC_IMPL(&src, 2, 1)
u64 fsl_write_data_i16(void *dst, i16 src) SERIALIZE_DATA_FUNC_IMPL(&src, 2, 1)
u64 fsl_write_data_u32(void *dst, u32 src) SERIALIZE_DATA_FUNC_IMPL(&src, 4, 1)
u64 fsl_write_data_i32(void *dst, i32 src) SERIALIZE_DATA_FUNC_IMPL(&src, 4, 1)
u64 fsl_write_data_f32(void *dst, f32 src) SERIALIZE_DATA_FUNC_IMPL(&src, 4, 1)
u64 fsl_write_data_u64(void *dst, u64 src) SERIALIZE_DATA_FUNC_IMPL(&src, 8, 1)
u64 fsl_write_data_i64(void *dst, i64 src) SERIALIZE_DATA_FUNC_IMPL(&src, 8, 1)
u64 fsl_write_data_f64(void *dst, f64 src) SERIALIZE_DATA_FUNC_IMPL(&src, 8, 1)

u64 fsl_write_data_buf_u8(void *dst, const void *src, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 1, len)
u64 fsl_write_data_buf_i8(void *dst, const void *src, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 1, len)
u64 fsl_write_data_buf_u16(void *dst, const void *src, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 2, len)
u64 fsl_write_data_buf_i16(void *dst, const void *src, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 2, len)
u64 fsl_write_data_buf_u32(void *dst, const void *src, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 4, len)
u64 fsl_write_data_buf_i32(void *dst, const void *src, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 4, len)
u64 fsl_write_data_buf_f32(void *dst, const void *src, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 4, len)
u64 fsl_write_data_buf_u64(void *dst, const void *src, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 8, len)
u64 fsl_write_data_buf_i64(void *dst, const void *src, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 8, len)
u64 fsl_write_data_buf_f64(void *dst, const void *src, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 8, len)

u64 fsl_write_le_u8(void *dst, u8 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htole8, &src, u8, 1)
u64 fsl_write_le_i8(void *dst, i8 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htole8, &src, u8, 1)
u64 fsl_write_le_u16(void *dst, u16 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htole16, &src, u16, 2)
u64 fsl_write_le_i16(void *dst, i16 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htole16, &src, u16, 2)
u64 fsl_write_le_u32(void *dst, u32 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htole32, &src, u32, 4)
u64 fsl_write_le_i32(void *dst, i32 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htole32, &src, u32, 4)
u64 fsl_write_le_f32(void *dst, f32 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htole32, &src, u32, 4)
u64 fsl_write_le_u64(void *dst, u64 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htole64, &src, u64, 8)
u64 fsl_write_le_i64(void *dst, i64 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htole64, &src, u64, 8)
u64 fsl_write_le_f64(void *dst, f64 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htole64, &src, u64, 8)

u64 fsl_write_le_buf_u8(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htole8, src, u8, 1, len)
u64 fsl_write_le_buf_i8(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htole8, src, u8, 1, len)
u64 fsl_write_le_buf_u16(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htole16, src, u16, 2, len)
u64 fsl_write_le_buf_i16(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htole16, src, u16, 2, len)
u64 fsl_write_le_buf_u32(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htole32, src, u32, 4, len)
u64 fsl_write_le_buf_i32(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htole32, src, u32, 4, len)
u64 fsl_write_le_buf_f32(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htole32, src, u32, 4, len)
u64 fsl_write_le_buf_u64(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htole64, src, u64, 8, len)
u64 fsl_write_le_buf_i64(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htole64, src, u64, 8, len)
u64 fsl_write_le_buf_f64(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htole64, src, u64, 8, len)

u64 fsl_write_be_u8(void *dst, u8 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htobe8, &src, u8, 1)
u64 fsl_write_be_i8(void *dst, i8 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htobe8, &src, u8, 1)
u64 fsl_write_be_u16(void *dst, u16 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htobe16, &src, u16, 2)
u64 fsl_write_be_i16(void *dst, i16 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htobe16, &src, u16, 2)
u64 fsl_write_be_u32(void *dst, u32 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htobe32, &src, u32, 4)
u64 fsl_write_be_i32(void *dst, i32 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htobe32, &src, u32, 4)
u64 fsl_write_be_f32(void *dst, f32 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htobe32, &src, u32, 4)
u64 fsl_write_be_u64(void *dst, u64 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htobe64, &src, u64, 8)
u64 fsl_write_be_i64(void *dst, i64 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htobe64, &src, u64, 8)
u64 fsl_write_be_f64(void *dst, f64 src) SERIALIZE_ENDIAN_FUNC_IMPL(fsl_htobe64, &src, u64, 8)

u64 fsl_write_be_buf_u8(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htobe8, src, u8, 1, len)
u64 fsl_write_be_buf_i8(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htobe8, src, u8, 1, len)
u64 fsl_write_be_buf_u16(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htobe16, src, u16, 2, len)
u64 fsl_write_be_buf_i16(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htobe16, src, u16, 2, len)
u64 fsl_write_be_buf_u32(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htobe32, src, u32, 4, len)
u64 fsl_write_be_buf_i32(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htobe32, src, u32, 4, len)
u64 fsl_write_be_buf_f32(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htobe32, src, u32, 4, len)
u64 fsl_write_be_buf_u64(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htobe64, src, u64, 8, len)
u64 fsl_write_be_buf_i64(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htobe64, src, u64, 8, len)
u64 fsl_write_be_buf_f64(void *dst, const void *src, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_htobe64, src, u64, 8, len)

u64 fsl_read_data_buf_u8(const void *src, void *dst, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 1, len)
u64 fsl_read_data_buf_i8(const void *src, void *dst, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 1, len)
u64 fsl_read_data_buf_u16(const void *src, void *dst, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 2, len)
u64 fsl_read_data_buf_i16(const void *src, void *dst, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 2, len)
u64 fsl_read_data_buf_u32(const void *src, void *dst, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 4, len)
u64 fsl_read_data_buf_i32(const void *src, void *dst, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 4, len)
u64 fsl_read_data_buf_f32(const void *src, void *dst, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 4, len)
u64 fsl_read_data_buf_u64(const void *src, void *dst, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 8, len)
u64 fsl_read_data_buf_i64(const void *src, void *dst, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 8, len)
u64 fsl_read_data_buf_f64(const void *src, void *dst, u64 len) SERIALIZE_DATA_FUNC_IMPL(src, 8, len)

u64 fsl_read_le_buf_u8(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_le8toh, src, u8, 1, len)
u64 fsl_read_le_buf_i8(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_le8toh, src, u8, 1, len)
u64 fsl_read_le_buf_u16(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_le16toh, src, u16, 2, len)
u64 fsl_read_le_buf_i16(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_le16toh, src, u16, 2, len)
u64 fsl_read_le_buf_u32(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_le32toh, src, u32, 4, len)
u64 fsl_read_le_buf_i32(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_le32toh, src, u32, 4, len)
u64 fsl_read_le_buf_f32(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_le32toh, src, u32, 4, len)
u64 fsl_read_le_buf_u64(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_le64toh, src, u64, 8, len)
u64 fsl_read_le_buf_i64(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_le64toh, src, u64, 8, len)
u64 fsl_read_le_buf_f64(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_le64toh, src, u64, 8, len)

u64 fsl_read_be_buf_u8(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_be8toh, src, u8, 1, len)
u64 fsl_read_be_buf_i8(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_be8toh, src, u8, 1, len)
u64 fsl_read_be_buf_u16(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_be16toh, src, u16, 2, len)
u64 fsl_read_be_buf_i16(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_be16toh, src, u16, 2, len)
u64 fsl_read_be_buf_u32(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_be32toh, src, u32, 4, len)
u64 fsl_read_be_buf_i32(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_be32toh, src, u32, 4, len)
u64 fsl_read_be_buf_f32(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_be32toh, src, u32, 4, len)
u64 fsl_read_be_buf_u64(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_be64toh, src, u64, 8, len)
u64 fsl_read_be_buf_i64(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_be64toh, src, u64, 8, len)
u64 fsl_read_be_buf_f64(const void *src, void *dst, u64 len) SERIALIZE_ENDIAN_BUF_FUNC_IMPL(fsl_be64toh, src, u64, 8, len)
