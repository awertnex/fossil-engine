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
 *  @file input.c
 *
 *  @brief keyboard and mouse input handling.
 */

#include "../common/diagnostics.h"
#include "../common/limits.h"
#include "../common/types.h"

#include "../engine/engine.h"
#include "../logger/logger.h"
#include "../logger/logger_messages_internal.h"
#include "../math/vector.h"
#include "../time/time.h"

#include "input.h"
#include "input_internal.h"

#include <stdio.h>

/**
 *  @internal
 */
static input_state input_state_internal[FSL_KEY_CODES_MAX] = {0};

/**
 *  @internal
 */
static const u64 DOUBLE_PRESS_TIME_INTERVAL_INTERNAL =
    (u64)(FSL_DOUBLE_PRESS_TIME_INTERVAL * FSL_SEC2NSEC);

/**
 *  @internal
 */
static void input_state_update_internal(fsl_key_code code,
        b8 key_is_press, b8 key_is_release);

fsl_key_bind fsl_key_bind_init(fsl_key_code code,
        fsl_mod_key shift, fsl_mod_key ctrl, fsl_mod_key alt, fsl_mod_key super)
{
    fsl_key_bind bind = {0};
    str str_bind[FSL_ID_CAP] = {0};
    str str_mod[4][FSL_ID_CAP] = {0};

    snprintf(str_bind, FSL_ID_CAP, "%u", code);
    if (code >= FSL_KEY_CODES_MAX)
    {
        LOGERROR(FSL_ERR_OUT_OF_BOUNDS,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_SUBJECT_REASON_ERROR("Initialize Key Bind", str_bind, "Out of Bounds"));
        return bind;
    }

    snprintf(str_bind, FSL_ID_CAP, "%s", key_code_name_internal[code]);

    bind.code = code;

    switch (shift)
    {
        case FSL_SHIFT_LEFT:
            bind.mod |= FLAG_MOD_KEY_LEFT_SHIFT;
            snprintf(str_mod[0], FSL_ID_CAP, " + %s", key_code_name_internal[FSL_KEY_LEFT_SHIFT]);
            break;

        case FSL_SHIFT_RIGHT:
            bind.mod |= FLAG_MOD_KEY_RIGHT_SHIFT;
            snprintf(str_mod[0], FSL_ID_CAP, " + %s", key_code_name_internal[FSL_KEY_RIGHT_SHIFT]);
            break;
    }

    switch (ctrl)
    {
        case FSL_CONTROL_LEFT:
            bind.mod |= FLAG_MOD_KEY_LEFT_CONTROL;
            snprintf(str_mod[1], FSL_ID_CAP, " + %s", key_code_name_internal[FSL_KEY_LEFT_CONTROL]);
            break;

        case FSL_CONTROL_RIGHT:
            bind.mod |= FLAG_MOD_KEY_RIGHT_CONTROL;
            snprintf(str_mod[1], FSL_ID_CAP, " + %s", key_code_name_internal[FSL_KEY_RIGHT_CONTROL]);
            break;
    }

    switch (alt)
    {
        case FSL_ALT_LEFT:
            bind.mod |= FLAG_MOD_KEY_LEFT_ALT;
            snprintf(str_mod[2], FSL_ID_CAP, " + %s", key_code_name_internal[FSL_KEY_LEFT_ALT]);
            break;

        case FSL_ALT_RIGHT:
            bind.mod |= FLAG_MOD_KEY_RIGHT_ALT;
            snprintf(str_mod[2], FSL_ID_CAP, " + %s", key_code_name_internal[FSL_KEY_RIGHT_ALT]);
            break;
    }

    switch (super)
    {
        case FSL_SUPER_LEFT:
            bind.mod |= FLAG_MOD_KEY_LEFT_SUPER;
            snprintf(str_mod[3], FSL_ID_CAP, " + %s", key_code_name_internal[FSL_KEY_LEFT_SUPER]);
            break;

        case FSL_SUPER_RIGHT:
            bind.mod |= FLAG_MOD_KEY_RIGHT_SUPER;
            snprintf(str_mod[3], FSL_ID_CAP, " + %s", key_code_name_internal[FSL_KEY_RIGHT_SUPER]);
            break;
    }

    LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE,
            MSG_INPUT_KEY_BIND_INIT(str_bind, str_mod[0], str_mod[1], str_mod[2], str_mod[3]));

    return bind;
}

fsl_key_bind key_bind_init_internal(fsl_key_code code,
        fsl_mod_key shift, fsl_mod_key ctrl, fsl_mod_key alt, fsl_mod_key super)
{
    fsl_key_bind bind = {0};

    bind.code = code;

    switch (shift)
    {
        case FSL_SHIFT_LEFT:
            bind.mod |= FLAG_MOD_KEY_LEFT_SHIFT;
            break;

        case FSL_SHIFT_RIGHT:
            bind.mod |= FLAG_MOD_KEY_RIGHT_SHIFT;
            break;
    }

    switch (ctrl)
    {
        case FSL_CONTROL_LEFT:
            bind.mod |= FLAG_MOD_KEY_LEFT_CONTROL;
            break;

        case FSL_CONTROL_RIGHT:
            bind.mod |= FLAG_MOD_KEY_RIGHT_CONTROL;
            break;
    }

    switch (alt)
    {
        case FSL_ALT_LEFT:
            bind.mod |= FLAG_MOD_KEY_LEFT_ALT;
            break;

        case FSL_ALT_RIGHT:
            bind.mod |= FLAG_MOD_KEY_RIGHT_ALT;
            break;
    }

    switch (super)
    {
        case FSL_SUPER_LEFT:
            bind.mod |= FLAG_MOD_KEY_LEFT_SUPER;
            break;

        case FSL_SUPER_RIGHT:
            bind.mod |= FLAG_MOD_KEY_RIGHT_SUPER;
            break;
    }

    return bind;
}

b8 fsl_is_mouse_press(fsl_key_bind button)
{
    b8 result =
        input_state_internal[button.code].state == STATE_INPUT_PRESS ||
        input_state_internal[button.code].state == STATE_INPUT_PRESS_DOUBLE;
    if (result)
        LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Mouse Button [%s][code: %u] Pressed\n", key_code_name_internal[button.code], key_code_tab_internal[button.code]));
    return result;
}

b8 fsl_is_mouse_press_double(fsl_key_bind button)
{
    b8 result = input_state_internal[button.code].state == STATE_INPUT_PRESS_DOUBLE;
    if (result)
        LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Mouse Button [%s][code: %u] Double-Pressed\n", key_code_name_internal[button.code], key_code_tab_internal[button.code]));
    return result;
}

b8 fsl_is_mouse_hold(fsl_key_bind button)
{
    b8 result =
        input_state_internal[button.code].state == STATE_INPUT_HOLD ||
        input_state_internal[button.code].state == STATE_INPUT_HOLD_DOUBLE;
    if (result)
        LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Mouse Button [%s][code: %u] Held\n", key_code_name_internal[button.code], key_code_tab_internal[button.code]));
    return result;
}

b8 fsl_is_mouse_release(fsl_key_bind button)
{
    b8 result =
        input_state_internal[button.code].state == STATE_INPUT_RELEASE ||
        input_state_internal[button.code].state == STATE_INPUT_RELEASE_DOUBLE;
    if (result)
        LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Mouse Button [%s][code: %u] Released\n", key_code_name_internal[button.code], key_code_tab_internal[button.code]));
    return result;
}

b8 fsl_is_key_press(fsl_key_bind key)
{
    b8 result = TRUE;

    if (
            input_state_internal[key.code].state != STATE_INPUT_PRESS &&
            input_state_internal[key.code].state != STATE_INPUT_PRESS_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_LEFT_SHIFT) &&
            input_state_internal[FSL_KEY_LEFT_SHIFT].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_LEFT_SHIFT].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_LEFT_CONTROL) &&
            input_state_internal[FSL_KEY_LEFT_CONTROL].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_LEFT_CONTROL].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_LEFT_ALT) &&
            input_state_internal[FSL_KEY_LEFT_ALT].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_LEFT_ALT].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_LEFT_SUPER) &&
            input_state_internal[FSL_KEY_LEFT_SUPER].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_LEFT_SUPER].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_RIGHT_SHIFT) &&
            input_state_internal[FSL_KEY_RIGHT_SHIFT].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_RIGHT_SHIFT].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_RIGHT_CONTROL) &&
            input_state_internal[FSL_KEY_RIGHT_CONTROL].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_RIGHT_CONTROL].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_RIGHT_ALT) &&
            input_state_internal[FSL_KEY_RIGHT_ALT].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_RIGHT_ALT].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_RIGHT_SUPER) &&
            input_state_internal[FSL_KEY_RIGHT_SUPER].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_RIGHT_SUPER].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (result)
        LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Keyboard Key [%s][code: %u] Pressed\n", key_code_name_internal[key.code], key_code_tab_internal[key.code]));
    return result;
}

b8 fsl_is_key_press_double(fsl_key_bind key)
{
    b8 result = input_state_internal[key.code].state == STATE_INPUT_PRESS_DOUBLE;
    if (result)
        LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Keyboard Key [%s][code: %u] Double-Pressed\n", key_code_name_internal[key.code], key_code_tab_internal[key.code]));
    return result;
}

b8 fsl_is_key_hold(fsl_key_bind key)
{
    b8 result = TRUE;

    if (
            input_state_internal[key.code].state != STATE_INPUT_HOLD &&
            input_state_internal[key.code].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_LEFT_SHIFT) &&
            input_state_internal[FSL_KEY_LEFT_SHIFT].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_LEFT_SHIFT].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_LEFT_CONTROL) &&
            input_state_internal[FSL_KEY_LEFT_CONTROL].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_LEFT_CONTROL].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_LEFT_ALT) &&
            input_state_internal[FSL_KEY_LEFT_ALT].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_LEFT_ALT].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_LEFT_SUPER) &&
            input_state_internal[FSL_KEY_LEFT_SUPER].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_LEFT_SUPER].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_RIGHT_SHIFT) &&
            input_state_internal[FSL_KEY_RIGHT_SHIFT].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_RIGHT_SHIFT].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_RIGHT_CONTROL) &&
            input_state_internal[FSL_KEY_RIGHT_CONTROL].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_RIGHT_CONTROL].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_RIGHT_ALT) &&
            input_state_internal[FSL_KEY_RIGHT_ALT].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_RIGHT_ALT].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (
            (key.mod & FLAG_MOD_KEY_RIGHT_SUPER) &&
            input_state_internal[FSL_KEY_RIGHT_SUPER].state != STATE_INPUT_HOLD &&
            input_state_internal[FSL_KEY_RIGHT_SUPER].state != STATE_INPUT_HOLD_DOUBLE)
        result = FALSE;

    if (result)
        LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Keyboard Key [%s][code: %u] Held\n", key_code_name_internal[key.code], key_code_tab_internal[key.code]));
    return result;
}

b8 fsl_is_key_release(fsl_key_bind key)
{
    b8 result =
        input_state_internal[key.code].state == STATE_INPUT_RELEASE ||
        input_state_internal[key.code].state == STATE_INPUT_RELEASE_DOUBLE;
    if (result)
        LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Keyboard Key [%s][code: %u] Released\n", key_code_name_internal[key.code], key_code_tab_internal[key.code]));
    return
        input_state_internal[key.code].state == STATE_INPUT_RELEASE ||
        input_state_internal[key.code].state == STATE_INPUT_RELEASE_DOUBLE;
}

void input_mouse_movement_update_internal(void)
{
    static v2f64 mouse_last = {0};

    glfwGetCursorPos(render_internal.window,
            &render_internal.mouse_pos.x, &render_internal.mouse_pos.y);
    render_internal.mouse_delta.x = render_internal.mouse_pos.x - mouse_last.x;
    render_internal.mouse_delta.y = render_internal.mouse_pos.y - mouse_last.y;
    mouse_last = render_internal.mouse_pos;
}

void input_events_update_internal(void)
{
    b8 key_is_press = FALSE;
    b8 key_is_release = FALSE;
    fsl_key_code code = 0;
    u32 end_keyboard_key = FSL_KEYBOARD_KEYS_MAX;
    u32 end_mouse_button = FSL_KEYBOARD_KEYS_MAX + FSL_MOUSE_BUTTONS_MAX;

    /* ---- listen keyboard input ------------------------------------------- */

    for (; code < end_keyboard_key; ++code)
    {
        key_is_press = glfwGetKey(render_internal.window, key_code_tab_internal[code]) == GLFW_PRESS;
        key_is_release = glfwGetKey(render_internal.window, key_code_tab_internal[code]) == GLFW_RELEASE;
        input_state_update_internal(code, key_is_press, key_is_release);
    }

    /* ---- listen mouse input ---------------------------------------------- */

    for (; code < end_mouse_button; ++code)
    {
        key_is_press = glfwGetMouseButton(render_internal.window, key_code_tab_internal[code]) == GLFW_PRESS;
        key_is_release = glfwGetMouseButton(render_internal.window, key_code_tab_internal[code]) == GLFW_RELEASE;
        input_state_update_internal(code, key_is_press, key_is_release);
    }
}

static void input_state_update_internal(fsl_key_code code,
        b8 key_is_press, b8 key_is_release)
{
    input_state *state = &input_state_internal[code];

    if (key_is_press)
    {
        if (state->state == STATE_INPUT_IDLE)
        {
            state->state = STATE_INPUT_PRESS;
            state->press_time_start = render_internal.time;
            return;
        }
        else if (state->state == STATE_INPUT_LISTEN_DOUBLE)
        {
            if (render_internal.time - state->press_time_start <= DOUBLE_PRESS_TIME_INTERVAL_INTERNAL)
                state->state = STATE_INPUT_PRESS_DOUBLE;
            else
            {
                state->state = STATE_INPUT_PRESS;
                state->press_time_start = render_internal.time;
            }
            return;
        }
    }
    else if (key_is_release)
    {
        if (state->state == STATE_INPUT_PRESS ||
                state->state == STATE_INPUT_HOLD)
        {
            state->state = STATE_INPUT_RELEASE;
            return;
        }
        else if (state->state == STATE_INPUT_PRESS_DOUBLE ||
                state->state == STATE_INPUT_HOLD_DOUBLE)
        {
            state->state = STATE_INPUT_RELEASE_DOUBLE;
            return;
        }
    }

    if (state->state == STATE_INPUT_PRESS)
        state->state = STATE_INPUT_HOLD;
    else if (state->state == STATE_INPUT_RELEASE)
        state->state = STATE_INPUT_LISTEN_DOUBLE;

    if (state->state == STATE_INPUT_PRESS_DOUBLE)
        state->state = STATE_INPUT_HOLD_DOUBLE;
    else if (state->state == STATE_INPUT_RELEASE_DOUBLE)
        state->state = STATE_INPUT_IDLE;

    if (state->state == STATE_INPUT_LISTEN_DOUBLE &&
            render_internal.time - state->press_time_start > DOUBLE_PRESS_TIME_INTERVAL_INTERNAL)
    {
        state->state = STATE_INPUT_IDLE;
    }
}
