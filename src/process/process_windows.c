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
 *  @file process_windows.c
 *
 *  @brief execute commands externally, identify current process, and general
 *  process management.
 *
 *  @remark code specific to the platform: windows.
 */

#include "../common/diagnostics.h"
#include "../common/types.h"

#include "../file_io/file_io.h"
#include "../logger/logger.h"
#include "../logger/logger_messages_internal.h"
#include "../memory/memory.h"
#include "../string/string_internal.h"

#include "process.h"

#include <stdlib.h>
#include <string.h>
#include <windows.h>

u32 path_bin_root_get_internal(str *dst)
{
    /* here, "FSL_PATH_CAP - 2" to leave space for a slash (`/`) and a null (`\0`) terminator */
    if (strlen(_pgmptr) > FSL_PATH_CAP - 2)
    {
        LOGFATAL(FSL_ERR_GET_PATH_BIN_ROOT_FAIL,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_REASON_FATAL("Get Binary Root", "`path_bin_root_get_internal()` Failed"));
        return fsl_err;
    }
    memcpy(dst, _pgmptr, FSL_PATH_CAP - 2);
    fsl_path_retract(dst);
    fsl_slash_posix(dst);

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_exec(fsl_buf *cmd, str *cmd_name)
{
    int exit_code = _spawnvp(_P_WAIT, (const str *)cmd->i[0], (const str *const *)cmd->i);

    if (exit_code == -1)
    {
        LOGFATAL(FSL_ERR_PROCESS_FORK_FAIL,
                0,
                MSG_ACTION_SUBJECT_REASON_ERROR("Execute CMD", cmd_name, "`_spawnvp()` Failed"));
        return fsl_err;
    }
    else if (exit_code == 0)
        LOGSUCCESS(FSL_FLAG_LOG_NO_VERBOSE,
                MSG_EXEC(cmd_name, exit_code));
    else
    {
        LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE,
                MSG_EXEC(cmd_name, exit_code));
        fsl_err = FSL_ERR_EXEC_PROCESS_NON_ZERO;
        return fsl_err;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}
