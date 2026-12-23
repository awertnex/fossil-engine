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

#include "../common/feature_macros.h"
#include "../common/diagnostics.h"
#include "../common/limits.h"
#include "../common/types.h"

#include "../debug/debug_assert.h"

#include "../engine/engine.h"
#include "../logger/logger.h"
#include "../logger/logger_messages_internal.h"
#include "../math/vector.h"
#include "../time/time.h"

#include "input.h"
#include "input_internal.h"

#include <stdio.h>
#include <string.h>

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
                fsl_logger_stringf("Mouse Button [%s][code: %u] Pressed", key_code_name_internal[button.code], key_code_tab_internal[button.code]));
    return result;
}

b8 fsl_is_mouse_press_double(fsl_key_bind button)
{
    b8 result = input_state_internal[button.code].state == STATE_INPUT_PRESS_DOUBLE;
    if (result)
        LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Mouse Button [%s][code: %u] Double-Pressed", key_code_name_internal[button.code], key_code_tab_internal[button.code]));
    return result;
}

b8 fsl_is_mouse_hold(fsl_key_bind button)
{
    b8 result =
        input_state_internal[button.code].state == STATE_INPUT_HOLD ||
        input_state_internal[button.code].state == STATE_INPUT_HOLD_DOUBLE;
    if (result)
        LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Mouse Button [%s][code: %u] Held", key_code_name_internal[button.code], key_code_tab_internal[button.code]));
    return result;
}

b8 fsl_is_mouse_release(fsl_key_bind button)
{
    b8 result =
        input_state_internal[button.code].state == STATE_INPUT_RELEASE ||
        input_state_internal[button.code].state == STATE_INPUT_RELEASE_DOUBLE;
    if (result)
        LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Mouse Button [%s][code: %u] Released", key_code_name_internal[button.code], key_code_tab_internal[button.code]));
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
                fsl_logger_stringf("Keyboard Key [%s][code: %u] Pressed", key_code_name_internal[key.code], key_code_tab_internal[key.code]));
    return result;
}

b8 fsl_is_key_press_double(fsl_key_bind key)
{
    b8 result = input_state_internal[key.code].state == STATE_INPUT_PRESS_DOUBLE;
    if (result)
        LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Keyboard Key [%s][code: %u] Double-Pressed", key_code_name_internal[key.code], key_code_tab_internal[key.code]));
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
                fsl_logger_stringf("Keyboard Key [%s][code: %u] Held", key_code_name_internal[key.code], key_code_tab_internal[key.code]));
    return result;
}

b8 fsl_is_key_release(fsl_key_bind key)
{
    b8 result =
        input_state_internal[key.code].state == STATE_INPUT_RELEASE ||
        input_state_internal[key.code].state == STATE_INPUT_RELEASE_DOUBLE;
    if (result)
        LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
                fsl_logger_stringf("Keyboard Key [%s][code: %u] Released", key_code_name_internal[key.code], key_code_tab_internal[key.code]));
    return result;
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

    for (; code <= FSL_KEYBOARD_KEY_LAST; ++code)
    {
        key_is_press = glfwGetKey(render_internal.window, key_code_tab_internal[code]) == GLFW_PRESS;
        key_is_release = glfwGetKey(render_internal.window, key_code_tab_internal[code]) == GLFW_RELEASE;
        input_state_update_internal(code, key_is_press, key_is_release);
    }

    for (; code <= FSL_MOUSE_BUTTON_LAST; ++code)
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
        if (state->state == STATE_INPUT_IDLE ||
                state->state == STATE_INPUT_RELEASE_DOUBLE)
        {
            state->state = STATE_INPUT_PRESS;
            state->press_time_start = render_internal.time;
            return;
        }
        else if (state->state == STATE_INPUT_IDLE_DOUBLE ||
                state->state == STATE_INPUT_RELEASE)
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
        if (state->state == STATE_INPUT_PRESS || state->state == STATE_INPUT_HOLD)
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
        state->state = STATE_INPUT_IDLE_DOUBLE;

    if (state->state == STATE_INPUT_PRESS_DOUBLE)
        state->state = STATE_INPUT_HOLD_DOUBLE;
    else if (state->state == STATE_INPUT_RELEASE_DOUBLE)
        state->state = STATE_INPUT_IDLE;

    if (state->state == STATE_INPUT_IDLE_DOUBLE &&
            render_internal.time - state->press_time_start > DOUBLE_PRESS_TIME_INTERVAL_INTERNAL)
        state->state = STATE_INPUT_IDLE;
}

/* ---- section: assertions ------------------------------------------------- */

#ifndef FSL_DEBUG_DISABLE_ASSERTIONS
/**
 *  @internal
 */
void input_key_code_assert_func(void)
{
    /* printable keys */
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_SPACE], "<space>\0", 8) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_APOSTROPHE], "'\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_COMMA],     ",\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_MINUS], "-\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_PERIOD], ".\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_SLASH], "/\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_0], "0\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_1], "1\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_2], "2\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_3], "3\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_4], "4\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_5], "5\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_6], "6\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_7], "7\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_8], "8\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_9], "9\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_SEMICOLON], ";\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_EQUAL], "=\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_A], "A\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_B], "B\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_C], "C\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_D], "D\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_E], "E\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F], "F\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_G], "G\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_H], "H\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_I], "I\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_J], "J\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_K], "K\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_L], "L\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_M], "M\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_N], "N\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_O], "O\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_P], "P\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_Q], "Q\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_R], "R\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_S], "S\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_T], "T\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_U], "U\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_V], "V\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_W], "W\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_X], "X\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_Y], "Y\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_Z], "Z\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_LEFT_BRACKET], "[\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_BACKSLASH], "\\\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_RIGHT_BRACKET], "]\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_GRAVE_ACCENT], "`\0", 2) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_WORLD_1], "<world 1>\0", 10) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_WORLD_2], "<world 2>\0", 10) == 0);

    /* function keys */
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_ESCAPE], "<esc>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_ENTER], "<enter>\0", 8) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_TAB], "<tab>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_BACKSPACE], "<backspace>\0", 12) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_INSERT], "<ins>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_DELETE], "<del>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_RIGHT], "<right>\0", 8) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_LEFT], "<left>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_DOWN], "<down>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_UP], "<up>\0", 5) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_PAGE_UP], "<pgup>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_PAGE_DOWN], "<pgdn>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_HOME], "<home>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_END], "<end>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_CAPS_LOCK], "<caps>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_SCROLL_LOCK], "<scrlk>\0", 8) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_NUM_LOCK], "<num>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_PRINT_SCREEN], "<prtsc>\0", 8) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_PAUSE], "<pause>\0", 8) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F1], "<f1>\0", 5) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F2], "<f2>\0", 5) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F3], "<f3>\0", 5) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F4], "<f4>\0", 5) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F5], "<f5>\0", 5) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F6], "<f6>\0", 5) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F7], "<f7>\0", 5) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F8], "<f8>\0", 5) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F9], "<f9>\0", 5) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F10], "<f10>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F11], "<f11>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F12], "<f12>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F13], "<f13>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F14], "<f14>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F15], "<f15>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F16], "<f16>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F17], "<f17>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F18], "<f18>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F19], "<f19>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F20], "<f20>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F21], "<f21>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F22], "<f22>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F23], "<f23>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F24], "<f24>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_F25], "<f25>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_0], "<kp 0>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_1], "<kp 1>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_2], "<kp 2>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_3], "<kp 3>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_4], "<kp 4>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_5], "<kp 5>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_6], "<kp 6>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_7], "<kp 7>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_8], "<kp 8>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_9], "<kp 9>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_DECIMAL], "<kp .>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_DIVIDE], "<kp />\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_MULTIPLY], "<kp *>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_SUBTRACT], "<kp ->\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_ADD], "<kp +>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_ENTER], "<kp enter>\0", 10) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_KP_EQUAL], "<kp =>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_LEFT_SHIFT], "<lshift>\0", 9) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_LEFT_CONTROL], "<lctrl>\0", 8) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_LEFT_ALT], "<lalt>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_LEFT_SUPER], "<lsuper>\0", 9) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_RIGHT_SHIFT], "<rshift>\0", 9) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_RIGHT_CONTROL], "<rctrl>\0", 8) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_RIGHT_ALT], "<ralt>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_RIGHT_SUPER], "<rsuper>\0", 9) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_KEY_MENU], "<menu>\0", 7) == 0);

    /* mouse buttons */
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_MOUSE_BUTTON_1], "<lmb>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_MOUSE_BUTTON_2], "<rmb>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_MOUSE_BUTTON_3], "<mmb>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_MOUSE_BUTTON_4], "<mb 4>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_MOUSE_BUTTON_5], "<mb 5>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_MOUSE_BUTTON_6], "<mb 6>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_MOUSE_BUTTON_7], "<mb 7>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_MOUSE_BUTTON_8], "<mb 8>\0", 7) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_MOUSE_BUTTON_LEFT], "<lmb>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_MOUSE_BUTTON_RIGHT], "<rmb>\0", 6) == 0);
    FSL_ASSERT(strncmp(key_code_name_internal[FSL_MOUSE_BUTTON_MIDDLE], "<mmb>\0", 6) == 0);

    /* printable keys translation */
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_SPACE] == GLFW_KEY_SPACE);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_APOSTROPHE] == GLFW_KEY_APOSTROPHE);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_COMMA] == GLFW_KEY_COMMA);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_MINUS] == GLFW_KEY_MINUS);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_PERIOD] == GLFW_KEY_PERIOD);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_SLASH] == GLFW_KEY_SLASH);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_0] == GLFW_KEY_0);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_1] == GLFW_KEY_1);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_2] == GLFW_KEY_2);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_3] == GLFW_KEY_3);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_4] == GLFW_KEY_4);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_5] == GLFW_KEY_5);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_6] == GLFW_KEY_6);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_7] == GLFW_KEY_7);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_8] == GLFW_KEY_8);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_9] == GLFW_KEY_9);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_SEMICOLON] == GLFW_KEY_SEMICOLON);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_EQUAL] == GLFW_KEY_EQUAL);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_A] == GLFW_KEY_A);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_B] == GLFW_KEY_B);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_C] == GLFW_KEY_C);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_D] == GLFW_KEY_D);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_E] == GLFW_KEY_E);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F] == GLFW_KEY_F);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_G] == GLFW_KEY_G);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_H] == GLFW_KEY_H);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_I] == GLFW_KEY_I);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_J] == GLFW_KEY_J);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_K] == GLFW_KEY_K);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_L] == GLFW_KEY_L);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_M] == GLFW_KEY_M);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_N] == GLFW_KEY_N);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_O] == GLFW_KEY_O);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_P] == GLFW_KEY_P);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_Q] == GLFW_KEY_Q);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_R] == GLFW_KEY_R);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_S] == GLFW_KEY_S);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_T] == GLFW_KEY_T);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_U] == GLFW_KEY_U);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_V] == GLFW_KEY_V);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_W] == GLFW_KEY_W);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_X] == GLFW_KEY_X);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_Y] == GLFW_KEY_Y);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_Z] == GLFW_KEY_Z);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_LEFT_BRACKET] == GLFW_KEY_LEFT_BRACKET);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_BACKSLASH] == GLFW_KEY_BACKSLASH);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_RIGHT_BRACKET] == GLFW_KEY_RIGHT_BRACKET);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_GRAVE_ACCENT] == GLFW_KEY_GRAVE_ACCENT);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_WORLD_1] == GLFW_KEY_WORLD_1);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_WORLD_2] == GLFW_KEY_WORLD_2);

    /* function keys translation */
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_ESCAPE] == GLFW_KEY_ESCAPE);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_ENTER] == GLFW_KEY_ENTER);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_TAB] == GLFW_KEY_TAB);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_BACKSPACE] == GLFW_KEY_BACKSPACE);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_INSERT] == GLFW_KEY_INSERT);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_DELETE] == GLFW_KEY_DELETE);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_RIGHT] == GLFW_KEY_RIGHT);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_LEFT] == GLFW_KEY_LEFT);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_DOWN] == GLFW_KEY_DOWN);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_UP] == GLFW_KEY_UP);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_PAGE_UP] == GLFW_KEY_PAGE_UP);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_PAGE_DOWN] == GLFW_KEY_PAGE_DOWN);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_HOME] == GLFW_KEY_HOME);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_END] == GLFW_KEY_END);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_CAPS_LOCK] == GLFW_KEY_CAPS_LOCK);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_SCROLL_LOCK] == GLFW_KEY_SCROLL_LOCK);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_NUM_LOCK] == GLFW_KEY_NUM_LOCK);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_PRINT_SCREEN] == GLFW_KEY_PRINT_SCREEN);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_PAUSE] == GLFW_KEY_PAUSE);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F1] == GLFW_KEY_F1);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F2] == GLFW_KEY_F2);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F3] == GLFW_KEY_F3);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F4] == GLFW_KEY_F4);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F5] == GLFW_KEY_F5);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F6] == GLFW_KEY_F6);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F7] == GLFW_KEY_F7);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F8] == GLFW_KEY_F8);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F9] == GLFW_KEY_F9);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F10] == GLFW_KEY_F10);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F11] == GLFW_KEY_F11);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F12] == GLFW_KEY_F12);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F13] == GLFW_KEY_F13);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F14] == GLFW_KEY_F14);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F15] == GLFW_KEY_F15);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F16] == GLFW_KEY_F16);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F17] == GLFW_KEY_F17);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F18] == GLFW_KEY_F18);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F19] == GLFW_KEY_F19);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F20] == GLFW_KEY_F20);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F21] == GLFW_KEY_F21);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F22] == GLFW_KEY_F22);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F23] == GLFW_KEY_F23);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F24] == GLFW_KEY_F24);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_F25] == GLFW_KEY_F25);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_0] == GLFW_KEY_KP_0);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_1] == GLFW_KEY_KP_1);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_2] == GLFW_KEY_KP_2);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_3] == GLFW_KEY_KP_3);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_4] == GLFW_KEY_KP_4);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_5] == GLFW_KEY_KP_5);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_6] == GLFW_KEY_KP_6);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_7] == GLFW_KEY_KP_7);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_8] == GLFW_KEY_KP_8);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_9] == GLFW_KEY_KP_9);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_DECIMAL] == GLFW_KEY_KP_DECIMAL);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_DIVIDE] == GLFW_KEY_KP_DIVIDE);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_MULTIPLY] == GLFW_KEY_KP_MULTIPLY);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_SUBTRACT] == GLFW_KEY_KP_SUBTRACT);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_ADD] == GLFW_KEY_KP_ADD);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_ENTER] == GLFW_KEY_KP_ENTER);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_KP_EQUAL] == GLFW_KEY_KP_EQUAL);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_LEFT_SHIFT] == GLFW_KEY_LEFT_SHIFT);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_LEFT_CONTROL] == GLFW_KEY_LEFT_CONTROL);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_LEFT_ALT] == GLFW_KEY_LEFT_ALT);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_LEFT_SUPER] == GLFW_KEY_LEFT_SUPER);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_RIGHT_SHIFT] == GLFW_KEY_RIGHT_SHIFT);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_RIGHT_CONTROL] == GLFW_KEY_RIGHT_CONTROL);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_RIGHT_ALT] == GLFW_KEY_RIGHT_ALT);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_RIGHT_SUPER] == GLFW_KEY_RIGHT_SUPER);
    FSL_ASSERT(key_code_tab_internal[FSL_KEY_MENU] == GLFW_KEY_MENU);

    /* mouse buttons translation */
    FSL_ASSERT(key_code_tab_internal[FSL_MOUSE_BUTTON_1] == GLFW_MOUSE_BUTTON_1);
    FSL_ASSERT(key_code_tab_internal[FSL_MOUSE_BUTTON_2] == GLFW_MOUSE_BUTTON_2);
    FSL_ASSERT(key_code_tab_internal[FSL_MOUSE_BUTTON_3] == GLFW_MOUSE_BUTTON_3);
    FSL_ASSERT(key_code_tab_internal[FSL_MOUSE_BUTTON_4] == GLFW_MOUSE_BUTTON_4);
    FSL_ASSERT(key_code_tab_internal[FSL_MOUSE_BUTTON_5] == GLFW_MOUSE_BUTTON_5);
    FSL_ASSERT(key_code_tab_internal[FSL_MOUSE_BUTTON_6] == GLFW_MOUSE_BUTTON_6);
    FSL_ASSERT(key_code_tab_internal[FSL_MOUSE_BUTTON_7] == GLFW_MOUSE_BUTTON_7);
    FSL_ASSERT(key_code_tab_internal[FSL_MOUSE_BUTTON_8] == GLFW_MOUSE_BUTTON_8);
    FSL_ASSERT(key_code_tab_internal[FSL_MOUSE_BUTTON_LEFT] == GLFW_MOUSE_BUTTON_LEFT);
    FSL_ASSERT(key_code_tab_internal[FSL_MOUSE_BUTTON_RIGHT] == GLFW_MOUSE_BUTTON_RIGHT);
    FSL_ASSERT(key_code_tab_internal[FSL_MOUSE_BUTTON_MIDDLE] == GLFW_MOUSE_BUTTON_MIDDLE);
}
#endif /* FSL_DEBUG_DISABLE_ASSERTIONS */
