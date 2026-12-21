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
 *  @file mesh_loader_fmesh.c
 *
 *  @brief engine's mesh format 'Fossil Mesh' (.fmesh) file parsing and loading.
 */

#include "../../common/feature_macros.h"
#include "../../common/config.h"
#include "../../common/diagnostics.h"
#include "../../common/limits.h"
#include "../../common/types.h"

#include "../../file_io/file_io.h"
#include "../../logger/logger.h"
#include "../../logger/logger_messages_internal.h"
#include "../../memory/memory.h"
#include "../../serialization/serialization.h"
#include "../../string/string.h"

#include "../asset_types.h"

#include "mesh_loader_internal.h"

#include <stdio.h>
#include <string.h>

b8 mesh_is_cooked_internal(const fsl_fs_path *path)
{
    fsl_fs_path path_temp[FSL_PATH_CAP] = {0};
    str *extension = NULL;

    snprintf(path_temp, FSL_PATH_CAP, "%s", path);
    extension = strrchr(path_temp, '.');
    if (extension)
    {
        ++extension;
        snprintf(extension, strlen(FSL_FILE_FORMAT_NAME_FOSSIL_MESH) + 1, "%s", FSL_FILE_FORMAT_NAME_FOSSIL_MESH);
    }

    if (fsl_file_is_exists(path_temp, FALSE) == FSL_ERR_SUCCESS)
        return TRUE;
    return FALSE;
}

u32 mesh_load_fmesh_internal(const fsl_fs_path *path, fsl_array *vertex_buf, fsl_array *index_buf)
{
    fsl_file_format_fmesh file_format = {0};
    u64 hash_start = 0;
    u64 vertex_pos = 0;
    u64 index_pos = 0;
    u8 *data = NULL;
    u64 len = 0;
    u64 cursor = 0;
    u32 err_cache = 0;

    len = fsl_file_contents_get(path, (void*)&data, FALSE);
    if (fsl_err != FSL_ERR_SUCCESS || !data)
        return fsl_err;

    cursor += fsl_write_le_buf_u64(&file_format.asset_type, data + cursor, 1);
    if (file_format.asset_type != FSL_ASSET_MESH)
    {
        LOGERROR(FSL_ERR_FILE_FORMAT_INVALID,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_SUBJECT_REASON_ERROR("Load Mesh", path, "Wrong Asset Type"));
        goto cleanup;
    }

    cursor += fsl_write_le_buf_u64(&file_format.magic, data + cursor, 1);

    if (file_format.magic != MESH_FILE_MAGIC)
    {
        LOGERROR(FSL_ERR_FILE_FORMAT_INVALID,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_SUBJECT_REASON_ERROR("Load Mesh", path, "Format Invlid"));
        goto cleanup;
    }

    hash_start = cursor;
    cursor += fsl_write_le_buf_u64(&file_format.vertex_size, data + cursor, 1);
    cursor += fsl_write_le_buf_u64(&file_format.vertex_len, data + cursor, 1);
    cursor += fsl_write_le_buf_u64(&file_format.index_size, data + cursor, 1);
    cursor += fsl_write_le_buf_u64(&file_format.index_len, data + cursor, 1);
    cursor += fsl_write_le_buf_u64(&file_format.hash, data + cursor, 1);
    vertex_pos = cursor;
    index_pos = vertex_pos + file_format.vertex_size * file_format.vertex_len;
    if (file_format.hash != fsl_hash_fnv1a_u64(data + hash_start, 4 * sizeof(u64)))
    {
        LOGERROR(FSL_ERR_FILE_DATA_CORRUPT,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_SUBJECT_REASON_ERROR("Load Mesh", path, "File Corrupted"));
        goto cleanup;
    }

    if (file_format.vertex_size && file_format.vertex_len &&
            fsl_mem_array_init(vertex_buf) != FSL_ERR_SUCCESS)
        goto cleanup;

    if (file_format.index_size && file_format.index_len &&
            fsl_mem_array_init(index_buf) != FSL_ERR_SUCCESS)
        goto cleanup;

    fsl_mem_array_push(vertex_buf, data + vertex_pos,
            file_format.vertex_size * file_format.vertex_len);
    fsl_mem_array_push(index_buf, data + index_pos,
            file_format.index_size * file_format.index_len);

    fsl_mem_free((void*)&data, len, "mesh_load_fmesh_internal().data");
    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;

cleanup:

    err_cache = fsl_err;
    fsl_mem_array_free(index_buf);
    fsl_mem_array_free(vertex_buf);
    fsl_mem_free((void*)&data, len, "mesh_load_fmesh_internal().data");
    fsl_err = err_cache;
    return fsl_err;
}

u32 mesh_export_fmesh_internal(const fsl_fs_path *path, fsl_array vertex_buf, fsl_array index_buf)
{
    fsl_fs_path path_temp[FSL_PATH_CAP] = {0};
    str *extension = NULL;
    fsl_file_format_fmesh file_format = {0};
    u64 hash_start = 0;
    u8 *data = NULL;
    u64 len = 0;
    u64 cursor = 0;
    u32 err_cache = 0;

    snprintf(path_temp, FSL_PATH_CAP, "%s", path);
    extension = strrchr(path_temp, '.');
    if (extension)
    {
        ++extension;
        snprintf(extension, strlen(FSL_FILE_FORMAT_NAME_FOSSIL_MESH) + 1, "%s",
                FSL_FILE_FORMAT_NAME_FOSSIL_MESH);
    }

    len += sizeof(file_format.asset_type);
    len += sizeof(file_format.magic);
    len += sizeof(file_format.vertex_size);
    len += sizeof(file_format.vertex_len);
    len += sizeof(file_format.index_size);
    len += sizeof(file_format.index_len);
    len += sizeof(file_format.hash);
    len += vertex_buf.cursor;
    len += index_buf.cursor;

    if (fsl_mem_map((void*)&data, len, "mesh_export_fmesh_internal().data") != FSL_ERR_SUCCESS)
    {
        LOGERROR(FSL_ERR_FMESH_EXPORT_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_MESH_EXPORT_FMESH_FAIL(path_temp, len));
        return fsl_err;
    }

    file_format.asset_type = FSL_ASSET_MESH;
    file_format.magic = MESH_FILE_MAGIC;
    file_format.vertex_size = sizeof(fsl_mesh_vertex);
    file_format.vertex_len = vertex_buf.cursor / sizeof(fsl_mesh_vertex);
    file_format.index_size = sizeof(u64);
    file_format.index_len = index_buf.cursor / sizeof(u64);

    cursor += fsl_write_le_u64(data + cursor, file_format.asset_type);
    cursor += fsl_write_le_u64(data + cursor, file_format.magic);
    hash_start = cursor;
    cursor += fsl_write_le_u64(data + cursor, file_format.vertex_size);
    cursor += fsl_write_le_u64(data + cursor, file_format.vertex_len);
    cursor += fsl_write_le_u64(data + cursor, file_format.index_size);
    cursor += fsl_write_le_u64(data + cursor, file_format.index_len);
    file_format.hash = fsl_hash_fnv1a_u64(data + hash_start, 4 * sizeof(u64));
    cursor += fsl_write_le_u64(data + cursor, file_format.hash);
    cursor += fsl_write_le_buf_f32(data + cursor, vertex_buf.buf, vertex_buf.cursor / sizeof(f32));
    cursor += fsl_write_le_buf_f32(data + cursor, index_buf.buf, index_buf.cursor / sizeof(f32));

    if (fsl_file_write(path_temp, cursor, data, FALSE, FALSE) != FSL_ERR_SUCCESS)
        goto cleanup;

    fsl_mem_unmap((void*)&data, cursor, "mesh_export_fmesh_internal().data");
    LOGSUCCESS(FSL_FLAG_LOG_NO_VERBOSE,
            MSG_MESH_EXPORT_FMESH(path_temp, cursor));

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;

cleanup:

    err_cache = fsl_err;
    fsl_mem_unmap((void*)&data, cursor, "mesh_export_fmesh_internal().data");
    fsl_err = err_cache;
    return fsl_err;
}
