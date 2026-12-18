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
 *  @brief write data to and read data from byte buffers in a predictable byte
 *  order.
 */

#ifndef FSL_SERIALIZATION_H
#define FSL_SERIALIZATION_H

#include "../common/api.h"
#include "../common/types.h"

/**
 *  @brief write an unsigned 8-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_u8(u8 *dst, u8 src);

/**
 *  @brief write a signed 8-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_i8(u8 *dst, i8 src);

/**
 *  @brief write an unsigned 16-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_u16(u8 *dst, u16 src);

/**
 *  @brief write a signed 16-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_i16(u8 *dst, i16 src);

/**
 *  @brief write an unsigned 32-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_u32(u8 *dst, u32 src);

/**
 *  @brief write a signed 32-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_i32(u8 *dst, i32 src);

/**
 *  @brief write a 32-bit float into a byte buffer, in little-endian byte-order.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_f32(u8 *dst, f32 src);

/**
 *  @brief write an unsigned 64-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_u64(u8 *dst, u64 src);

/**
 *  @brief write a signed 64-bit integer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_i64(u8 *dst, i64 src);

/**
 *  @brief write a 64-bit float into a byte buffer, in little-endian byte-order.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_f64(u8 *dst, f64 src);

/**
 *  @brief read an unsigned 8-bit integer from a byte buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_u8(u8 *dst, const u8 *src);

/**
 *  @brief read a signed 8-bit integer from a byte buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_i8(i8 *dst, const u8 *src);

/**
 *  @brief read an unsigned 16-bit integer from a byte buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_u16(u16 *dst, const u8 *src);

/**
 *  @brief read a signed 16-bit integer from a byte buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_i16(i16 *dst, const u8 *src);

/**
 *  @brief read an unsigned 32-bit integer from a byte buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_u32(u32 *dst, const u8 *src);

/**
 *  @brief read a signed 32-bit integer from a byte buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_i32(i32 *dst, const u8 *src);

/**
 *  @brief read a 32-bit float from a byte buffer, in little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_f32(f32 *dst, const u8 *src);

/**
 *  @brief read an unsigned 64-bit integer from a byte buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_u64(u64 *dst, const u8 *src);

/**
 *  @brief read a signed 64-bit integer from a byte buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_i64(i64 *dst, const u8 *src);

/**
 *  @brief read a 64-bit float from a byte buffer, in little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_f64(f64 *dst, const u8 *src);

/**
 *  @brief write an unsigned 8-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `src`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_len_u8(u8 *dst, const u8 *src, u64 len);

/**
 *  @brief write a signed 8-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `src`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_len_i8(u8 *dst, const i8 *src, u64 len);

/**
 *  @brief write an unsigned 16-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `src`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_len_u16(u8 *dst, const u16 *src, u64 len);

/**
 *  @brief write a signed 16-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `src`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_len_i16(u8 *dst, const i16 *src, u64 len);

/**
 *  @brief write an unsigned 32-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `src`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_len_u32(u8 *dst, const u32 *src, u64 len);

/**
 *  @brief write a signed 32-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `src`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_len_i32(u8 *dst, const i32 *src, u64 len);

/**
 *  @brief write a 32-bit float buffer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `src`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_len_f32(u8 *dst, const f32 *src, u64 len);

/**
 *  @brief write an unsigned 64-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `src`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_len_u64(u8 *dst, const u64 *src, u64 len);

/**
 *  @brief write a signed 64-bit integer buffer into a byte buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `src`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_len_i64(u8 *dst, const i64 *src, u64 len);

/**
 *  @brief write a 64-bit float buffer into a byte buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `src`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_write_len_f64(u8 *dst, const f64 *src, u64 len);

/**
 *  @brief read a byte buffer into an unsigned 8-bit integer buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `dst`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_len_u8(u8 *dst, const u8 *src, u64 len);

/**
 *  @brief read a byte buffer into a signed 8-bit integer buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `dst`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_len_i8(i8 *dst, const u8 *src, u64 len);

/**
 *  @brief read a byte buffer into an unsigned 16-bit integer buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `dst`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_len_u16(u16 *dst, const u8 *src, u64 len);

/**
 *  @brief read a byte buffer into a signed 16-bit integer buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `dst`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_len_i16(i16 *dst, const u8 *src, u64 len);

/**
 *  @brief read a byte buffer into an unsigned 32-bit integer buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `dst`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_len_u32(u32 *dst, const u8 *src, u64 len);

/**
 *  @brief read a byte buffer into a signed 32-bit integer buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `dst`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_len_i32(i32 *dst, const u8 *src, u64 len);

/**
 *  @brief read a byte buffer into a 32-bit float buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `dst`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_len_f32(f32 *dst, const u8 *src, u64 len);

/**
 *  @brief read a byte buffer into an unsigned 64-bit integer buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `dst`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_len_u64(u64 *dst, const u8 *src, u64 len);

/**
 *  @brief read a byte buffer into a signed 64-bit integer buffer, in
 *  little-endian byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `dst`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_len_i64(i64 *dst, const u8 *src, u64 len);

/**
 *  @brief read a byte buffer into a 64-bit float buffer, in little-endian
 *  byte-order.
 *
 *  @param src buffer to read from.
 *  @param dst buffer to write to.
 *  @param len number of elements in `dst`, not number of bytes.
 *
 *  @return length written, in bytes.
 */
FSLAPI u64 fsl_buf_read_len_f64(f64 *dst, const u8 *src, u64 len);

#endif /* FSL_SERIALIZATION_H */
