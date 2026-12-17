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
 *  @file file_io_windows.c
 *
 *  @brief directory and file parsing, writing, copying and path resolution.
 *
 *  @remark code specific to the platform: windows.
 */

#include "../common/diagnostics.h"
#include "../common/limits.h"

#include "../logger/logger.h"
#include "../logger/logger_messages_internal.h"

#include "file_io.h"
#include "file_io_internal.h"

#include <wtypes.h>
#include <fileapi.h>
#include <winerror.h>
#include <errhandlingapi.h>
#include <winbase.h>

u32 path_absolute_get_internal(const fsl_fs_path *fs_path, str *dst)
{
    if (!GetFullPathNameA(fs_path, FSL_PATH_CAP, dst, NULL))
    {
        fsl_err = FSL_ERR_GET_PATH_ABSOLUTE_FAIL;
        return fsl_err;
    }

    fsl_slash_posix(dst);

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 file_copy_internal(const fsl_fs_path *src, const fsl_fs_path *dst)
{
    LPCSTR in_file = src;
    LPCSTR out_file = dst;
    DWORD err = 0;

    if (!CopyFileA(in_file, out_file, FALSE))
    {
        err = GetLastError();
        if (err == ERROR_FILE_NOT_FOUND)
        {
            LOGERROR(FSL_ERR_FILE_COPY_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE,
                    MSG_FILE_COPY_NOT_FOUND_FAIL(src, dst));
        }
        else
        {
            LOGERROR(FSL_ERR_FILE_COPY_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE,
                    MSG_FILE_COPY_UNKNOWN_FAIL(src, dst));
        }
        return fsl_err;
    }

    LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
            MSG_FILE_COPY(src, dst));

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 file_stat_copy_internal(const str *src, const str *dst)
{
    (void)src;
    (void)dst;
    return FSL_ERR_SUCCESS;
}