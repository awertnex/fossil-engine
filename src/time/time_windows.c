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
 *  @file time_windows.c
 *
 *  @brief get time, many formats available.
 *
 *  @remark code specific to the platform: windows.
 */

#include "../common/diagnostics.h"

#include "../logger/logger.h"

#include "time.h"

#include <time.h>

/* TODO: make time functions for windows */

u64 fsl_time_raw_nsec_get(void)
{
    LOGFATAL(FSL_ERR_FUNCTION_NOT_IMPLEMENT,
            0,
            "Function `fsl_time_raw_nsec_get()` Not Implemented for Platform: Windows");
    return 0;
}

u64 fsl_time_raw_usec_get(void)
{
    LOGFATAL(FSL_ERR_FUNCTION_NOT_IMPLEMENT,
            0,
            "Function `fsl_time_raw_usec_get()` Not Implemented for Platform: Windows");
    return 0;
}

u64 fsl_time_raw_msec_get(void)
{
    LOGFATAL(FSL_ERR_FUNCTION_NOT_IMPLEMENT,
            0,
            "Function `fsl_time_raw_msec_get()` Not Implemented for Platform: Windows");
    return 0;
}

u64 fsl_time_nsec_get(void)
{
    LOGFATAL(FSL_ERR_FUNCTION_NOT_IMPLEMENT,
            0,
            "Function `fsl_time_nsec_get()` Not Implemented for Platform: Windows");
    return 0;
}

f64 fsl_time_nsecf_get(void)
{
    LOGFATAL(FSL_ERR_FUNCTION_NOT_IMPLEMENT,
            0,
            "Function `fsl_time_nsecf_get()` Not Implemented for Platform: Windows");
    return 0.0;
}

u64 fsl_time_delta_nsec_get(void)
{
    LOGFATAL(FSL_ERR_FUNCTION_NOT_IMPLEMENT,
            0,
            "Function `fsl_time_delta_nsec_get()` Not Implemented for Platform: Windows");
    return 0;
}

void fsl_time_str_get(str *dst, const str *format)
{
    LOGFATAL(FSL_ERR_FUNCTION_NOT_IMPLEMENT,
            0,
            "Function `fsl_time_str_get()` Not Implemented for Platform: Windows");
}

void fsl_sleep_nsec(u64 nsec)
{
    LOGFATAL(FSL_ERR_FUNCTION_NOT_IMPLEMENT,
            0,
            "Function `fsl_sleep_nsec()` Not Implemented for Platform: Windows");
}
