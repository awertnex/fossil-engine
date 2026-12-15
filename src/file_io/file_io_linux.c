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
 *  @file file_io_linux.c
 *
 *  @brief directory and file parsing, writing, copying and path resolution.
 *
 *  @remark code specific to the platform: linux.
 */

#include "../common/diagnostics.h"
#include "../common/limits.h"
#include "../common/types.h"

#include "../logger/logger.h"
#include "../logger/logger_messages_internal.h"
#include "../memory/memory.h"

#include "file_io.h"
#include "file_io_internal.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>

u32 path_absolute_get_internal(const fsl_fs_path *path, str *dst)
{
    if (!realpath(path, dst))
    {
        fsl_err = FSL_ERR_GET_PATH_ABSOLUTE_FAIL;
        return fsl_err;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 file_copy_internal(const fsl_fs_path *src, const fsl_fs_path *dst)
{
    str str_lnk[FSL_PATH_CAP] = {0}; /* if is symlink, store symlink's link in this buffer */
    str *in_file = NULL;
    FILE *out_file = NULL;
    u64 len = 0;
    u32 file_type = 0;
    struct stat stats = {0};
    struct timespec ts[2] = {0};

    if (fsl_file_type_get(src, &file_type) != FSL_ERR_SUCCESS)
        return fsl_err;

    switch (file_type)
    {
        case FSL_FILE_TYPE_REG:
            if ((out_file = fopen(dst, "wb")) == NULL)
            {
                LOGERROR(FSL_ERR_FILE_OPEN_FAIL, 0,
                        MSG_FILE_COPY_FAIL(src, dst));
                return fsl_err;
            }

            len = fsl_file_contents_get(src, (void*)&in_file, FALSE);
            if (fsl_err != FSL_ERR_SUCCESS || !in_file)
            {
                fclose(out_file);
                return fsl_err;
            }

            fwrite(in_file, 1, len, out_file);

            LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                    MSG_FILE_COPY(src, dst));

            fclose(out_file);
            fsl_mem_free((void*)&in_file, strlen(in_file), "fsl_file_copy().in_file");

            if (fsl_stat(src, &stats) == 0)
                fsl_chmod(dst, stats.st_mode & (S_IRWXU | S_IRWXG | S_IRWXO));
            else
            {
                LOGWARNING(FSL_ERR_FILE_STAT_FAIL,
                        FSL_FLAG_LOG_NO_VERBOSE,
                        MSG_FILE_PERMISSION_COPY_FAIL(src, dst));
                return fsl_err;
            }
            break;

        case FSL_FILE_TYPE_LNK:
            if (readlink(src, str_lnk, FSL_PATH_CAP - 1) < 1)
            {
                LOGERROR(FSL_ERR_FILE_OPEN_FAIL, 0,
                        MSG_FILE_SYMLINK_COPY_FAIL(src, dst));
                return fsl_err;
            }

            if (fsl_file_is_exists(dst, FALSE) == FSL_ERR_SUCCESS)
                remove(dst);

            str_lnk[strnlen(str_lnk, FSL_PATH_CAP - 1)] = '\0';
            symlink(str_lnk, dst);

            LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                    MSG_FILE_SYMLINK_COPY(src, dst));

            if (fsl_stat(src, &stats) == 0)
                fsl_chmod(dst, stats.st_mode & (S_IRWXU | S_IRWXG | S_IRWXO));
            else
            {
                LOGWARNING(FSL_ERR_FILE_STAT_FAIL,
                        FSL_FLAG_LOG_NO_VERBOSE,
                        MSG_FILE_PERMISSION_COPY_FAIL(src, dst));
                return fsl_err;
            }
            break;
    }

    if (stats.st_atim.tv_nsec == 0)
        stats.st_atim.tv_nsec = 1;
    else if (stats.st_atim.tv_nsec >= 1000000000L)
        stats.st_atim.tv_nsec = 1000000000L - 1;

    if (stats.st_mtim.tv_nsec == 0)
        stats.st_mtim.tv_nsec = 1;
    else if (stats.st_mtim.tv_nsec >= 1000000000L)
        stats.st_mtim.tv_nsec = 1000000000L - 1;

    ts[0] = stats.st_atim;
    ts[1] = stats.st_mtim;
    utimensat(AT_FDCWD, dst, ts, AT_SYMLINK_NOFOLLOW);

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}
