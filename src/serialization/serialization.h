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
 *  @file serialization.h
 *
 *  @brief write data to and read data from buffers in an explicit byte-order.
 */

#ifndef FSL_SERIALIZATION_H
#define FSL_SERIALIZATION_H

#include "../common/api.h"
#include "../common/types.h"

#define fsl_write_le_u8(dst, src) write_le_u8_func((dst), (src))
#define fsl_write_le_i8(dst, src) write_le_i8_func((dst), (src))
#define fsl_write_le_u16(dst, src) write_le_u16_func((dst), (src))
#define fsl_write_le_i16(dst, src) write_le_i16_func((dst), (src))
#define fsl_write_le_u32(dst, src) write_le_u32_func((dst), (src))
#define fsl_write_le_i32(dst, src) write_le_i32_func((dst), (src))
#define fsl_write_le_f32(dst, src) write_le_f32_func((dst), (src))
#define fsl_write_le_u64(dst, src) write_le_u64_func((dst), (src))
#define fsl_write_le_i64(dst, src) write_le_i64_func((dst), (src))
#define fsl_write_le_f64(dst, src) write_le_f64_func((dst), (src))

#define fsl_write_le_buf_u8(dst, src, len) write_le_buf_u8_func((dst), (src), len)
#define fsl_write_le_buf_i8(dst, src, len) write_le_buf_i8_func((dst), (src), len)
#define fsl_write_le_buf_u16(dst, src, len) write_le_buf_u16_func((dst), (src), len)
#define fsl_write_le_buf_i16(dst, src, len) write_le_buf_i16_func((dst), (src), len)
#define fsl_write_le_buf_u32(dst, src, len) write_le_buf_u32_func((dst), (src), len)
#define fsl_write_le_buf_i32(dst, src, len) write_le_buf_i32_func((dst), (src), len)
#define fsl_write_le_buf_f32(dst, src, len) write_le_buf_f32_func((dst), (src), len)
#define fsl_write_le_buf_u64(dst, src, len) write_le_buf_u64_func((dst), (src), len)
#define fsl_write_le_buf_i64(dst, src, len) write_le_buf_i64_func((dst), (src), len)
#define fsl_write_le_buf_f64(dst, src, len) write_le_buf_f64_func((dst), (src), len)

#define fsl_write_be_u8(dst, src) write_be_u8_func((dst), (src))
#define fsl_write_be_i8(dst, src) write_be_i8_func((dst), (src))
#define fsl_write_be_u16(dst, src) write_be_u16_func((dst), (src))
#define fsl_write_be_i16(dst, src) write_be_i16_func((dst), (src))
#define fsl_write_be_u32(dst, src) write_be_u32_func((dst), (src))
#define fsl_write_be_i32(dst, src) write_be_i32_func((dst), (src))
#define fsl_write_be_f32(dst, src) write_be_f32_func((dst), (src))
#define fsl_write_be_u64(dst, src) write_be_u64_func((dst), (src))
#define fsl_write_be_i64(dst, src) write_be_i64_func((dst), (src))
#define fsl_write_be_f64(dst, src) write_be_f64_func((dst), (src))

#define fsl_write_be_buf_u8(dst, src, len) write_be_buf_u8_func((dst), (src), (len))
#define fsl_write_be_buf_i8(dst, src, len) write_be_buf_i8_func((dst), (src), (len))
#define fsl_write_be_buf_u16(dst, src, len) write_be_buf_u16_func((dst), (src), (len))
#define fsl_write_be_buf_i16(dst, src, len) write_be_buf_i16_func((dst), (src), (len))
#define fsl_write_be_buf_u32(dst, src, len) write_be_buf_u32_func((dst), (src), (len))
#define fsl_write_be_buf_i32(dst, src, len) write_be_buf_i32_func((dst), (src), (len))
#define fsl_write_be_buf_f32(dst, src, len) write_be_buf_f32_func((dst), (src), (len))
#define fsl_write_be_buf_u64(dst, src, len) write_be_buf_u64_func((dst), (src), (len))
#define fsl_write_be_buf_i64(dst, src, len) write_be_buf_i64_func((dst), (src), (len))
#define fsl_write_be_buf_f64(dst, src, len) write_be_buf_f64_func((dst), (src), (len))

#define fsl_read_le_u8(src, dst) write_le_u8_func((dst), (src))
#define fsl_read_le_i8(src, dst) write_le_i8_func((dst), (src))
#define fsl_read_le_u16(src, dst) write_le_u16_func((dst), (src))
#define fsl_read_le_i16(src, dst) write_le_i16_func((dst), (src))
#define fsl_read_le_u32(src, dst) write_le_u32_func((dst), (src))
#define fsl_read_le_i32(src, dst) write_le_i32_func((dst), (src))
#define fsl_read_le_f32(src, dst) write_le_f32_func((dst), (src))
#define fsl_read_le_u64(src, dst) write_le_u64_func((dst), (src))
#define fsl_read_le_i64(src, dst) write_le_i64_func((dst), (src))
#define fsl_read_le_f64(src, dst) write_le_f64_func((dst), (src))

#define fsl_read_le_buf_u8(src, dst, len) write_le_buf_u8_func((dst), (src), len)
#define fsl_read_le_buf_i8(src, dst, len) write_le_buf_i8_func((dst), (src), len)
#define fsl_read_le_buf_u16(src, dst, len) write_le_buf_u16_func((dst), (src), len)
#define fsl_read_le_buf_i16(src, dst, len) write_le_buf_i16_func((dst), (src), len)
#define fsl_read_le_buf_u32(src, dst, len) write_le_buf_u32_func((dst), (src), len)
#define fsl_read_le_buf_i32(src, dst, len) write_le_buf_i32_func((dst), (src), len)
#define fsl_read_le_buf_f32(src, dst, len) write_le_buf_f32_func((dst), (src), len)
#define fsl_read_le_buf_u64(src, dst, len) write_le_buf_u64_func((dst), (src), len)
#define fsl_read_le_buf_i64(src, dst, len) write_le_buf_i64_func((dst), (src), len)
#define fsl_read_le_buf_f64(src, dst, len) write_le_buf_f64_func((dst), (src), len)

#define fsl_read_be_u8(src, dst) write_be_u8_func((dst), (src))
#define fsl_read_be_i8(src, dst) write_be_i8_func((dst), (src))
#define fsl_read_be_u16(src, dst) write_be_u16_func((dst), (src))
#define fsl_read_be_i16(src, dst) write_be_i16_func((dst), (src))
#define fsl_read_be_u32(src, dst) write_be_u32_func((dst), (src))
#define fsl_read_be_i32(src, dst) write_be_i32_func((dst), (src))
#define fsl_read_be_f32(src, dst) write_be_f32_func((dst), (src))
#define fsl_read_be_u64(src, dst) write_be_u64_func((dst), (src))
#define fsl_read_be_i64(src, dst) write_be_i64_func((dst), (src))
#define fsl_read_be_f64(src, dst) write_be_f64_func((dst), (src))

#define fsl_read_be_buf_u8(src, dst, len) write_be_buf_u8_func((dst), (src), (len))
#define fsl_read_be_buf_i8(src, dst, len) write_be_buf_i8_func((dst), (src), (len))
#define fsl_read_be_buf_u16(src, dst, len) write_be_buf_u16_func((dst), (src), (len))
#define fsl_read_be_buf_i16(src, dst, len) write_be_buf_i16_func((dst), (src), (len))
#define fsl_read_be_buf_u32(src, dst, len) write_be_buf_u32_func((dst), (src), (len))
#define fsl_read_be_buf_i32(src, dst, len) write_be_buf_i32_func((dst), (src), (len))
#define fsl_read_be_buf_f32(src, dst, len) write_be_buf_f32_func((dst), (src), (len))
#define fsl_read_be_buf_u64(src, dst, len) write_be_buf_u64_func((dst), (src), (len))
#define fsl_read_be_buf_i64(src, dst, len) write_be_buf_i64_func((dst), (src), (len))
#define fsl_read_be_buf_f64(src, dst, len) write_be_buf_f64_func((dst), (src), (len))

/* ---- section: signatures ------------------------------------------------- */

/**
 *  @brief write an unsigned 8-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_u8_func(void *dst, u8 src);

/**
 *  @brief write a signed 8-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_i8_func(void *dst, i8 src);

/**
 *  @brief write an unsigned 16-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_u16_func(void *dst, u16 src);

/**
 *  @brief write a signed 16-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_i16_func(void *dst, i16 src);

/**
 *  @brief write an unsigned 32-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_u32_func(void *dst, u32 src);

/**
 *  @brief write a signed 32-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_i32_func(void *dst, i32 src);

/**
 *  @brief write a 32-bit float into a byte buffer, in little-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_f32_func(void *dst, f32 src);

/**
 *  @brief write an unsigned 64-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_u64_func(void *dst, u64 src);

/**
 *  @brief write a signed 64-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_i64_func(void *dst, i64 src);

/**
 *  @brief write a 64-bit float into a byte buffer, in little-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_f64_func(void *dst, f64 src);

/**
 *  @brief write an unsigned 8-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_buf_u8_func(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 8-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_buf_i8_func(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 16-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_buf_u16_func(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 16-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_buf_i16_func(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 32-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_buf_u32_func(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 32-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_buf_i32_func(void *dst, const void *src, u64 len);

/**
 *  @brief write a 32-bit float buffer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_buf_f32_func(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 64-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_buf_u64_func(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 64-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_buf_i64_func(void *dst, const void *src, u64 len);

/**
 *  @brief write a 64-bit float buffer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_le_buf_f64_func(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 8-bit integer into a byte buffer, in big-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_u8_func(void *dst, u8 src);

/**
 *  @brief write a signed 8-bit integer into a byte buffer, in big-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_i8_func(void *dst, i8 src);

/**
 *  @brief write an unsigned 16-bit integer into a byte buffer, in big-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_u16_func(void *dst, u16 src);

/**
 *  @brief write a signed 16-bit integer into a byte buffer, in big-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_i16_func(void *dst, i16 src);

/**
 *  @brief write an unsigned 32-bit integer into a byte buffer, in big-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_u32_func(void *dst, u32 src);

/**
 *  @brief write a signed 32-bit integer into a byte buffer, in big-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_i32_func(void *dst, i32 src);

/**
 *  @brief write a 32-bit float into a byte buffer, in big-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_f32_func(void *dst, f32 src);

/**
 *  @brief write an unsigned 64-bit integer into a byte buffer, in big-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_u64_func(void *dst, u64 src);

/**
 *  @brief write a signed 64-bit integer into a byte buffer, in big-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_i64_func(void *dst, i64 src);

/**
 *  @brief write a 64-bit float into a byte buffer, in big-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src value to write.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_f64_func(void *dst, f64 src);

/**
 *  @brief write an unsigned 8-bit integer buffer into a byte buffer, in
 *  big-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_buf_u8_func(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 8-bit integer buffer into a byte buffer, in big-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_buf_i8_func(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 16-bit integer buffer into a byte buffer, in
 *  big-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_buf_u16_func(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 16-bit integer buffer into a byte buffer, in
 *  big-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_buf_i16_func(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 32-bit integer buffer into a byte buffer, in
 *  big-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_buf_u32_func(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 32-bit integer buffer into a byte buffer, in
 *  big-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_buf_i32_func(void *dst, const void *src, u64 len);

/**
 *  @brief write a 32-bit float buffer into a byte buffer, in big-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_buf_f32_func(void *dst, const void *src, u64 len);

/**
 *  @brief write an unsigned 64-bit integer buffer into a byte buffer, in
 *  big-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_buf_u64_func(void *dst, const void *src, u64 len);

/**
 *  @brief write a signed 64-bit integer buffer into a byte buffer, in
 *  big-endian byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_buf_i64_func(void *dst, const void *src, u64 len);

/**
 *  @brief write a 64-bit float buffer into a byte buffer, in big-endian
 *  byte-order.
 *
 *  @note called indirectly via a macro-wrapper.
 *
 *  @param dst buffer to write to.
 *  @param src buffer to read from.
 *  @param len number of elements to write to `dst` from `src`.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 write_be_buf_f64_func(void *dst, const void *src, u64 len);

#endif /* FSL_SERIALIZATION_H */
