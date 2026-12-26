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
 *  @file ui_element.c
 *
 *  @brief initializing, setting up, drawing and attaching/detaching UI
 *  elements.
 */

#include "../common/feature_macros.h"
#include "../common/config.h"

#include "../debug/debug_assert.h"

#include "../engine/engine.h"
#include "../engine/engine_assets.h"
#include "../logger/logger.h"
#include "../logger/logger_messages_internal.h"
#include "../math/math.h"
#include "../memory/memory.h"
#include "../time/time.h"

#include "ui_config.h"
#include "ui_element.h"
#include "ui_internal.h"
#include "ui_types.h"

#include <stdio.h>
#include <string.h>

/* ---- section: dispatch --------------------------------------------------- */

str *ui_element_type_name_internal[FSL_UI_ELEMENT_TYPE_COUNT] =
{
    "none",
    "container",
    "rectangle",
    "sprite",
    "panel",
    "button",
    "label",
    "graph",
    "custom"
};

u64 ui_element_memory_size_internal[FSL_UI_ELEMENT_TYPE_COUNT] =
{
    0,
    sizeof(fsl_ui_element_container),
    sizeof(fsl_ui_element_rectangle),
    sizeof(fsl_ui_element_sprite),
    sizeof(fsl_ui_element_panel),
    sizeof(fsl_ui_element_button),
    sizeof(fsl_ui_element_label),
    sizeof(fsl_ui_element_graph),
    sizeof(fsl_ui_element_custom)
};

u64 ui_element_capability_def_internal[FSL_UI_ELEMENT_TYPE_COUNT] =
{
    /* none */
    0,

    /* container */
    FSL_FLAG_UI_CAN_EXPAND_X |
        FSL_FLAG_UI_CAN_EXPAND_Y,

    /* rectangle */
    FSL_FLAG_UI_CAN_TEXTURE |
        FSL_FLAG_UI_CAN_EXPAND_X |
        FSL_FLAG_UI_CAN_EXPAND_Y |
        FSL_FLAG_UI_CAN_TINT,

    /* sprite */
    FSL_FLAG_UI_CAN_TEXTURE |
        FSL_FLAG_UI_CAN_EXPAND_X |
        FSL_FLAG_UI_CAN_EXPAND_Y |
        FSL_FLAG_UI_CAN_TINT,

    /* panel */
    FSL_FLAG_UI_CAN_TEXTURE |
        FSL_FLAG_UI_CAN_9_SLICE |
        FSL_FLAG_UI_CAN_EXPAND_X |
        FSL_FLAG_UI_CAN_EXPAND_Y |
        FSL_FLAG_UI_CAN_TINT,

    /* button */
    FSL_FLAG_UI_CAN_TEXTURE |
        FSL_FLAG_UI_CAN_9_SLICE |
        FSL_FLAG_UI_CAN_EXPAND_X |
        FSL_FLAG_UI_CAN_EXPAND_Y |
        FSL_FLAG_UI_CAN_TINT,

    /* label */
    FSL_FLAG_UI_CAN_TINT |
        FSL_FLAG_UI_CAN_TEXT,

    /* graph */
    FSL_FLAG_UI_CAN_EXPAND_X |
        FSL_FLAG_UI_CAN_EXPAND_Y |
        FSL_FLAG_UI_CAN_TINT |
        FSL_FLAG_UI_CAN_GRAPH,

    /* custom */
    FSL_FLAG_UI_CAN_EXPAND_X |
        FSL_FLAG_UI_CAN_EXPAND_Y |
        FSL_FLAG_UI_CAN_CUSTOM_DRAW
};

/**
 *  @internal
 */
static void (*ui_element_bake_func_internal[FSL_UI_ELEMENT_TYPE_COUNT])(
        fsl_ui_element *element) =
{
    ui_element_none_bake_func,
    ui_element_container_bake_func,
    ui_element_rectangle_bake_func,
    ui_element_sprite_bake_func,
    ui_element_panel_bake_func,
    ui_element_button_bake_func,
    ui_element_label_bake_func,
    ui_element_graph_bake_func,
    ui_element_custom_bake_func
};

/**
 *  @internal
 */
static void (*ui_element_draw_func_internal[FSL_UI_ELEMENT_TYPE_COUNT])(
        fsl_ui_element *element) =
{
    ui_element_none_draw_func,
    ui_element_container_draw_func, /* TODO: make function `ui_element_container_draw_func()` */
    ui_element_rectangle_draw_func,
    ui_element_sprite_draw_func,
    ui_element_panel_draw_func,
    ui_element_button_draw_func,
    ui_element_label_draw_func,
    ui_element_graph_draw_func,
    ui_element_custom_draw_func
};

/**
 *  @brief global UI element unique ID, used in initialization of UI elements.
 *
 *  @internal
 */
static u64 element_id_curr_internal = 0;

/**
 *  @brief global UI element group ID, used in initialization of UI elements.
 *
 *  @internal
 */
static u64 element_gid_curr_internal[FSL_UI_ELEMENT_TYPE_COUNT] = {0};

/* ---- section: signatures ------------------------------------------------- */

/**
 *  @brief set default transforms for an element.
 *
 *  @internal
 */
static void ui_element_transform_defaults_set_internal(fsl_ui_transform *transform);

/**
 *  @internal
 */
static void ui_element_label_init_internal(fsl_ui_element *element);

/**
 *  @internal
 */
static void ui_element_graph_init_internal(fsl_ui_element *element);

/* ---- section: implementation --------------------------------------------- */

b8 ui_element_is_valid_internal(fsl_ui_element *element)
{
    if (!element)
    {
        LOGERROR(FSL_ERR_POINTER_NULL,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_POINTER_NULL_ACTION("Validate UI Element Type"));
        return FALSE;
    }

    if (element->head.type == FSL_UI_ELEMENT_TYPE_NONE)
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                "UI Element Not Initialized");
        return FALSE;
    }

    if (
            element->head.type < FSL_UI_ELEMENT_TYPE_NONE ||
            element->head.type >= FSL_UI_ELEMENT_TYPE_COUNT)
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                "UI Element Type Invalid");
        return FALSE;
    }

    return TRUE;
}

b8 ui_element_init_is_valid_internal(fsl_ui_element *element, fsl_ui_element_type type)
{
    if (!element)
    {
        LOGERROR(FSL_ERR_POINTER_NULL,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_POINTER_NULL_ACTION("Validate UI Element Type"));
        return FALSE;
    }

    if (type == FSL_UI_ELEMENT_TYPE_NONE)
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                "UI Element Not Initialized");
        return FALSE;
    }

    if (
            type < FSL_UI_ELEMENT_TYPE_NONE ||
            type >= FSL_UI_ELEMENT_TYPE_COUNT)
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                "UI Element Type Invalid");
        return FALSE;
    }

    return TRUE;
}

static void ui_element_transform_defaults_set_internal(fsl_ui_transform *transform)
{
    transform->pos.x = 0;
    transform->pos.y = 0;
    transform->offset.x = 0;
    transform->offset.y = 0;
    transform->offset_scaled.x = 0;
    transform->offset_scaled.y = 0;

    transform->size.x = FSL_UI_WIDTH_DEFAULT;
    transform->size.y = FSL_UI_HEIGHT_DEFAULT;
    transform->size_scaled.x = 0;
    transform->size_scaled.y = 0;

    transform->scale.x = 1.0f;
    transform->scale.y = 1.0f;
    transform->align.x = 0.0f;
    transform->align.y = 0.0f;
    transform->justify.x = 0.0f;
    transform->justify.y = 0.0f;
}

static void ui_element_label_init_internal(fsl_ui_element *element)
{
    fsl_ui_element_label *label = (fsl_ui_element_label*)element->body.p;

    if (!label->vao_initialized)
    {
        label->vao_initialized = TRUE;

        glGenVertexArrays(1, &label->vao);
        glBindVertexArray(label->vao);

        glGenBuffers(1, &label->vbo);
        glBindBuffer(GL_ARRAY_BUFFER, label->vbo);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
                sizeof(fsl_glyph_render_data), (void*)0);
        glVertexAttribDivisor(0, 1);

        glEnableVertexAttribArray(1);
        glVertexAttribIPointer(1, 1, GL_UNSIGNED_INT,
                sizeof(fsl_glyph_render_data), (void*)(2 * sizeof(f32)));
        glVertexAttribDivisor(1, 1);

        glEnableVertexAttribArray(2);
        glVertexAttribIPointer(2, 1, GL_UNSIGNED_INT,
                sizeof(fsl_glyph_render_data), (void*)(2 * sizeof(f32) + sizeof(u32)));
        glVertexAttribDivisor(2, 1);

        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    fsl_ui_element_text_font_set(element, &fsl_font_buf[FSL_FONT_INDEX_DEJAVU_SANS_MONO]);
    fsl_ui_element_text_font_size_set(element, FSL_FONT_SIZE_DEFAULT, 0);
    fsl_ui_element_text_shadow_set(element, TRUE,
            FSL_TEXT_OFFSET_SHADOW, FSL_TEXT_OFFSET_SHADOW, 0, 0);
    fsl_ui_element_text_shadow_tint_hex_set(element, FSL_TEXT_COLOR_SHADOW);
}

static void ui_element_graph_init_internal(fsl_ui_element *element)
{
    fsl_ui_element_graph *graph = (fsl_ui_element_graph*)element->body.p;

    if (!graph->vao_initialized)
    {
        graph->vao_initialized = TRUE;

        glGenVertexArrays(1, &graph->vao);
        glBindVertexArray(graph->vao);

        glGenBuffers(1, &graph->vbo);
        glBindBuffer(GL_ARRAY_BUFFER, graph->vbo);

        glEnableVertexAttribArray(0);
        glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(v2f32), (void*)0);

        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    element->head.flag |= FSL_FLAG_UI_GRAPH_CLIP;
    graph->min_preferred = 0.0f;
    graph->max_preferred = 500.0f;
}

u32 fsl_ui_element_init_func(fsl_ui_element *element, fsl_ui_element_type type)
{
    u64 id_cache = 0;
    u64 gid_cache = 0;

    if (!ui_element_init_is_valid_internal(element, type))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Initialize UI Element"));
        return fsl_err;
    }

    id_cache = element->head.id;
    gid_cache = element->head.gid;
    element->head.id = element_id_curr_internal;
    element->head.gid = element_gid_curr_internal[type];
    element->head.type = type;

    if (ui_element_push_internal(element, type) != FSL_ERR_SUCCESS)
    {
        element->head.id = id_cache;
        element->head.gid = gid_cache;
        return fsl_err;
    }

    ++element->head.gen.transform;

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_CONTAINER:
            ui_element_transform_defaults_set_internal(&element->transform);
            break;

        case FSL_UI_ELEMENT_TYPE_RECTANGLE:
            ui_element_transform_defaults_set_internal(&element->transform);
            fsl_ui_element_uv_set(element, 0, 0,
                    ui_texture_blank_internal.size.x,
                    ui_texture_blank_internal.size.y);
            fsl_ui_element_tint_hex_set(element, 0xffffffff);
            break;

        case FSL_UI_ELEMENT_TYPE_SPRITE:
            ui_element_transform_defaults_set_internal(&element->transform);
            fsl_ui_element_tint_hex_set(element, 0xffffffff);
            break;

        case FSL_UI_ELEMENT_TYPE_PANEL:
            ui_element_transform_defaults_set_internal(&element->transform);
            fsl_ui_element_corner_size_set(element, FSL_UI_SLICE_SIZE_DEFAULT);
            fsl_ui_element_texture_set(element, &fsl_texture_buf[FSL_TEXTURE_INDEX_PANEL_INACTIVE]);
            fsl_ui_element_uv_set(element, 0, 0,
                    fsl_texture_buf[FSL_TEXTURE_INDEX_PANEL_INACTIVE].size.x,
                    fsl_texture_buf[FSL_TEXTURE_INDEX_PANEL_INACTIVE].size.y);
            fsl_ui_element_tint_hex_set(element, 0xffffffb0);
            break;

        case FSL_UI_ELEMENT_TYPE_BUTTON:
            ui_element_transform_defaults_set_internal(&element->transform);
            fsl_ui_element_corner_size_set(element, FSL_UI_SLICE_SIZE_DEFAULT);
            fsl_ui_element_texture_set(element, &fsl_texture_buf[FSL_TEXTURE_INDEX_BUTTON_INACTIVE]);
            fsl_ui_element_uv_set(element, 0, 0,
                    fsl_texture_buf[FSL_TEXTURE_INDEX_BUTTON_INACTIVE].size.x,
                    fsl_texture_buf[FSL_TEXTURE_INDEX_BUTTON_INACTIVE].size.y);
            fsl_ui_element_tint_hex_set(element, 0xffffffff);
            break;

        case FSL_UI_ELEMENT_TYPE_LABEL:
            ui_element_transform_defaults_set_internal(&element->transform);
            ui_element_label_init_internal(element);
            fsl_ui_element_tint_hex_set(element, 0xffffffff);
            break;

        case FSL_UI_ELEMENT_TYPE_GRAPH:
            ui_element_transform_defaults_set_internal(&element->transform);
            ui_element_graph_init_internal(element);
            fsl_ui_element_tint_hex_set(element, 0x6fff6fff);
            fsl_ui_element_graph_thickness_set(element, 2.0f);
            break;

        case FSL_UI_ELEMENT_TYPE_CUSTOM:
            ui_element_transform_defaults_set_internal(&element->transform);
            fsl_ui_element_uv_set(element, 0, 0, 1, 1);
            break;

        default:
            break;
    }

    ++element_id_curr_internal;
    ++element_gid_curr_internal[type];

    LOGDEBUG(FSL_FLAG_LOG_NO_VERBOSE,
            MSG_UI_ELEMENT_INIT(ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid));

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_flags_set_func(fsl_ui_element *element,
        fsl_ui_element_flags flags, b8 add)
{
    fsl_ui_element_flags flags_cache = 0;

    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Flags"));
        return fsl_err;
    }

    if (add)
        flags_cache = element->head.flag | flags;
    else
        flags_cache = element->head.flag & ~flags;

    if (flags_cache != element->head.flag)
    {
        element->head.flag = flags_cache;
        ++element->head.gen.transform;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_texture_set_func(fsl_ui_element *element, fsl_texture *texture)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Texture"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_TEXTURE))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_SET_ERROR("Texture", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Textures"));
        return fsl_err;
    }

    ++element->head.gen.transform;

    fsl_mem_handle_cache(&element->body);

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_SPRITE:
            ((fsl_ui_element_sprite*)element->body.p)->texture = texture;
            break;

        case FSL_UI_ELEMENT_TYPE_PANEL:
            ((fsl_ui_element_panel*)element->body.p)->texture = texture;
            break;

        case FSL_UI_ELEMENT_TYPE_BUTTON:
            ((fsl_ui_element_button*)element->body.p)->texture = texture;
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_uv_set_func(fsl_ui_element *element,
        i32 uv_pos_x, i32 uv_pos_y, i32 uv_size_x, i32 uv_size_y)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element UV"));
        return fsl_err;
    }

    if (
            element->transform.uv_pos.x == uv_pos_x &&
            element->transform.uv_pos.y == uv_pos_y &&
            element->transform.uv_size.x == uv_size_x &&
            element->transform.uv_size.y == uv_size_y)
        return FSL_ERR_SUCCESS;

    ++element->head.gen.transform;

    element->transform.uv_pos.x = uv_pos_x;
    element->transform.uv_pos.y = uv_pos_y;
    element->transform.uv_size.x = uv_size_x;
    element->transform.uv_size.y = uv_size_y;

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_position_set_func(fsl_ui_element *element,
        i32 pos_x, i32 pos_y, i32 offset_x, i32 offset_y,
        i32 offset_scaled_x, i32 offset_scaled_y)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Position"));
        return fsl_err;
    }

    if (
            element->transform.pos.x == pos_x &&
            element->transform.pos.y == pos_y &&
            element->transform.offset.x == offset_x &&
            element->transform.offset.y == offset_y &&
            element->transform.offset_scaled.x == offset_scaled_x &&
            element->transform.offset_scaled.y == offset_scaled_y)
        return FSL_ERR_SUCCESS;

    ++element->head.gen.transform;

    element->transform.pos.x = pos_x;
    element->transform.pos.y = pos_y;
    element->transform.offset.x = offset_x;
    element->transform.offset.y = offset_y;
    element->transform.offset_scaled.x = offset_scaled_x;
    element->transform.offset_scaled.y = offset_scaled_y;

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_size_set_func(fsl_ui_element *element,
        i32 size_x, i32 size_y, i32 size_scaled_x, i32 size_scaled_y)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Size"));
        return fsl_err;
    }

    if (
            element->transform.size.x == size_x &&
            element->transform.size.y == size_y &&
            element->transform.size_scaled.x == size_scaled_x &&
            element->transform.size_scaled.y == size_scaled_y)
        return FSL_ERR_SUCCESS;

    ++element->head.gen.transform;

    element->transform.size.x = size_x;
    element->transform.size.y = size_y;
    element->transform.size_scaled.x = size_scaled_x;
    element->transform.size_scaled.y = size_scaled_y;

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_scale_set_func(fsl_ui_element *element,
        f32 scale_x, f32 scale_y)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Scale"));
        return fsl_err;
    }

    if (
            element->transform.scale.x == scale_x &&
            element->transform.scale.y == scale_y)
        return FSL_ERR_SUCCESS;

    ++element->head.gen.transform;

    element->transform.scale.x = scale_x;
    element->transform.scale.y = scale_y;

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_alignment_set_func(fsl_ui_element *element,
        f32 align_x, f32 align_y)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Alignment"));
        return fsl_err;
    }

    if (
            element->transform.align.x == align_x &&
            element->transform.align.y == align_y)
        return FSL_ERR_SUCCESS;

    ++element->head.gen.transform;

    element->transform.align.x = align_x;
    element->transform.align.y = align_y;

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_justification_set_func(fsl_ui_element *element,
        f32 justify_x, f32 justify_y)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Justification"));
        return fsl_err;
    }

    if (
            element->transform.justify.x == justify_x &&
            element->transform.justify.y == justify_y)
        return FSL_ERR_SUCCESS;

    ++element->head.gen.transform;

    element->transform.justify.x = justify_x;
    element->transform.justify.y = justify_y;

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_corner_size_set_func(fsl_ui_element *element, i32 slice_size)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Corner Size"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_9_SLICE))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_SET_ERROR("Corner Size", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "9-Slice"));
        return fsl_err;
    }

    ++element->head.gen.transform;

    fsl_mem_handle_cache(&element->body);

    if (slice_size <= 0)
        slice_size = FSL_UI_SLICE_SIZE_DEFAULT;

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_PANEL:
            ((fsl_ui_element_panel*)element->body.p)->quad.slice_size = slice_size;
            break;

        case FSL_UI_ELEMENT_TYPE_BUTTON:
            ((fsl_ui_element_button*)element->body.p)->quad.slice_size = slice_size;
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_tint_set_func(fsl_ui_element *element,
        f32 tint_r, f32 tint_g, f32 tint_b, f32 tint_a)
{
    v4f32 tint = {0};

    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Tint"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_TINT))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_SET_ERROR("Tint", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Tint"));
        return fsl_err;
    }

    ++element->head.gen.transform;

    fsl_mem_handle_cache(&element->body);

    tint.x = tint_r;
    tint.y = tint_g;
    tint.z = tint_b;
    tint.w = tint_a;

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_RECTANGLE:
            ((fsl_ui_element_rectangle*)element->body.p)->tint = tint;
            break;

        case FSL_UI_ELEMENT_TYPE_SPRITE:
            ((fsl_ui_element_sprite*)element->body.p)->tint = tint;
            break;

        case FSL_UI_ELEMENT_TYPE_PANEL:
            ((fsl_ui_element_panel*)element->body.p)->tint = tint;
            break;

        case FSL_UI_ELEMENT_TYPE_BUTTON:
            ((fsl_ui_element_button*)element->body.p)->tint = tint;
            break;

        case FSL_UI_ELEMENT_TYPE_LABEL:
            ((fsl_ui_element_label*)element->body.p)->tint = tint;
            break;

        case FSL_UI_ELEMENT_TYPE_GRAPH:
            ((fsl_ui_element_graph*)element->body.p)->tint = tint;
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_text_font_set_func(fsl_ui_element* element, fsl_font *font)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Font"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_TEXT))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_SET_ERROR("Font", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Text"));
        return fsl_err;
    }

    ++element->head.gen.transform;

    fsl_mem_handle_cache(&element->body);

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_LABEL:
            ((fsl_ui_element_label*)element->body.p)->font = font;
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_text_font_size_set_func(fsl_ui_element* element, i32 size,
        i32 size_scaled)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Font Size"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_TEXT))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_SET_ERROR("Font Size", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Text"));
        return fsl_err;
    }

    ++element->head.gen.transform;

    fsl_mem_handle_cache(&element->body);

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_LABEL:
            ((fsl_ui_element_label*)element->body.p)->font_size = size;
            ((fsl_ui_element_label*)element->body.p)->font_size_scaled = size_scaled;
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_text_shadow_set_func(fsl_ui_element* element, b8 use_shadow,
        i32 distance_x, i32 distance_y, i32 distance_scaled_x, i32 distance_scaled_y)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Text Shadow"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_TEXT))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_SET_ERROR("Text Shadow", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Text"));
        return fsl_err;
    }

    ++element->head.gen.transform;

    fsl_mem_handle_cache(&element->body);

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_LABEL:
            ((fsl_ui_element_label*)element->body.p)->shadow.use = use_shadow;
            ((fsl_ui_element_label*)element->body.p)->shadow.distance.x = distance_x;
            ((fsl_ui_element_label*)element->body.p)->shadow.distance.y = distance_y;
            ((fsl_ui_element_label*)element->body.p)->shadow.distance_scaled.x = distance_scaled_x;
            ((fsl_ui_element_label*)element->body.p)->shadow.distance_scaled.y = distance_scaled_y;
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_text_shadow_tint_set_func(fsl_ui_element* element,
        f32 tint_r, f32 tint_g, f32 tint_b, f32 tint_a)
{
    v4f32 tint = {0};

    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Text Shadow Tint"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_TEXT))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_SET_ERROR("Text Shadow Tint", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Text"));
        return fsl_err;
    }

    ++element->head.gen.transform;

    fsl_mem_handle_cache(&element->body);

    tint.x = tint_r;
    tint.y = tint_g;
    tint.z = tint_b;
    tint.w = tint_a;

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_LABEL:
            ((fsl_ui_element_label*)element->body.p)->shadow.tint = tint;
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_text_string_set_func(fsl_ui_element* element,
        const str *string, i32 *len)
{
    i32 len_decoy = 0;
    i32 *p = &len_decoy;

    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Text String"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_TEXT))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_SET_ERROR("Text String", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Text"));
        return fsl_err;
    }

    if (len)
        p = len;

    ++element->head.gen.transform;

    fsl_mem_handle_cache(&element->body);

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_LABEL:
            if (!string)
            {
                memset(((fsl_ui_element_label*)element->body.p)->text, 0,
                        FSL_UI_LABEL_TEXT_CAP);
                *p = 0;
            }
            else
                *p = snprintf(((fsl_ui_element_label*)element->body.p)->text,
                        FSL_UI_LABEL_TEXT_CAP, "%s", string);
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_graph_init_func(fsl_ui_element *element,
        fsl_len buf_len, f64 refresh_rate)
{
    fsl_ui_element_graph *graph = NULL;

    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Initialize UI Element Graph"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_GRAPH))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_GRAPH_ERROR("Initialize", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Graph"));
        return fsl_err;
    }

    fsl_mem_handle_cache(&element->body);
    graph = (fsl_ui_element_graph*)element->body.p;

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_GRAPH:
            if (ui_element_push_graph_internal(element, &graph->buf.data,
                        &graph->buf.data_baked, buf_len) != FSL_ERR_SUCCESS)
                return fsl_err;
            graph->buf.len = buf_len;
            graph->refresh_interval = FSL_SEC2NSEC / refresh_rate;
            break;

        default:
            break;
    }

    ++element->head.gen.transform;

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_graph_refresh_rate_set_func(fsl_ui_element *element,
        f64 refresh_rate)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Initialize UI Element Graph"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_GRAPH))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_GRAPH_ERROR("Set Refresh Rate", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Graph"));
        return fsl_err;
    }

    ++element->head.gen.transform;

    fsl_mem_handle_cache(&element->body);

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_GRAPH:
            ((fsl_ui_element_graph*)element->body.p)->refresh_interval =
                FSL_SEC2NSEC / refresh_rate;
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_graph_range_set_func(fsl_ui_element *element,
        f32 min, f32 max)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set Range UI Element Graph"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_GRAPH))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_GRAPH_ERROR("Set Range", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Graph"));
        return fsl_err;
    }

    ++element->head.gen.transform;

    fsl_mem_handle_cache(&element->body);

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_GRAPH:
            ((fsl_ui_element_graph*)element->body.p)->min_preferred = min;
            ((fsl_ui_element_graph*)element->body.p)->max_preferred = max;
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_graph_thickness_set_func(fsl_ui_element *element, f32 thickness)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Graph Line Thickness"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_GRAPH))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_GRAPH_ERROR("Set Line Thickness", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Graph"));
        return fsl_err;
    }

    fsl_mem_handle_cache(&element->body);

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_GRAPH:
            ((fsl_ui_element_graph*)element->body.p)->thickness = thickness;
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_graph_push_func(fsl_ui_element *element, f32 value)
{
    fsl_ui_element_graph *graph = NULL;
    f32 *buf = NULL;

    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Push UI Element Graph"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_GRAPH))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_GRAPH_ERROR("Push", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Graph"));
        return fsl_err;
    }

    fsl_mem_handle_cache(&element->body);
    graph = (fsl_ui_element_graph*)element->body.p;
    fsl_mem_handle_cache(&graph->buf.data);
    buf = (f32*)graph->buf.data.p;

    if (!fsl_on_time_interval(&graph->refresh_last,
                graph->refresh_interval, render_internal.time))
        return FSL_ERR_SUCCESS;

    ++element->head.gen.transform;

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_GRAPH:
            buf[graph->buf.cursor] = value;
            graph->buf.window = fsl_clamp_u64(graph->buf.window + 1, 0, graph->buf.len);
            graph->buf.cursor = (graph->buf.cursor + 1) % graph->buf.len;
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_graph_reset_func(fsl_ui_element *element)
{
    fsl_ui_element_graph *graph = NULL;

    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Clear UI Element Graph"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_GRAPH))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_GRAPH_ERROR("Clear", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Graph"));
        return fsl_err;
    }

    ++element->head.gen.transform;

    fsl_mem_handle_cache(&element->body);
    graph = (fsl_ui_element_graph*)element->body.p;
    fsl_mem_handle_cache(&graph->buf.data);

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_GRAPH:
            graph->buf.window = 0;
            graph->buf.cursor = 0;
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_event_callback_set_func(fsl_ui_element *element,
        fsl_ui_event_type event_type, fsl_ui_event_func func, void *data)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Event Callback"));
        return fsl_err;
    }

    element->event_func[event_type].func = func;
    element->event_func[event_type].data = data;

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_bake_notify_callback_set_func(fsl_ui_element *element,
        fsl_ui_bake_notify_func func, void *data, b8 override)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Bake-Notify Callback"));
        return fsl_err;
    }

    element->bake_notify_func.func = func;
    element->bake_notify_func.data = data;
    element->bake_notify_func.override = override;

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_bake_callback_set_func(fsl_ui_element *element,
        fsl_ui_bake_func func, void *data, b8 is_post)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Bake Callback"));
        return fsl_err;
    }

    if (is_post)
    {
        element->post_bake_func.func = func;
        element->post_bake_func.data = data;
    }
    else
    {
        element->pre_bake_func.func = func;
        element->pre_bake_func.data = data;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_draw_callback_set_func(fsl_ui_element *element,
        fsl_ui_draw_func func, void *data)
{
    if (!ui_element_is_valid_internal(element))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Set UI Element Draw Callback"));
        return fsl_err;
    }

    if (!(ui_element_capability_def_internal[element->head.type] & FSL_FLAG_UI_CAN_CUSTOM_DRAW))
    {
        LOGERROR(FSL_ERR_TYPE_MISMATCH,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_UI_ELEMENT_SET_ERROR("Draw Callback", ui_element_type_name_internal[element->head.type], element->head.id, element->head.gid, "Custom Draw"));
        return fsl_err;
    }

    fsl_mem_handle_cache(&element->body);

    switch (element->head.type)
    {
        case FSL_UI_ELEMENT_TYPE_CUSTOM:
            ((fsl_ui_element_custom*)element->body.p)->draw_func.func = func;
            ((fsl_ui_element_custom*)element->body.p)->draw_func.data = data;
            break;

        default:
            break;
    }

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_attach_func(fsl_ui_element *parent, fsl_ui_element *child)
{
    if (!parent || !ui_element_is_valid_internal(parent))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_REASON_ERROR("Attach UI Element", "Parent Element Invalid"));
        return fsl_err;
    }

    if (!child || !ui_element_is_valid_internal(child))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_REASON_ERROR("Attach UI Element", "Child Element Invalid"));
        return fsl_err;
    }

    ++child->head.gen.transform;

    fsl_mem_handle_cache(&child->body);

    child->parent = parent;

    fsl_mem_array_push(&parent->children, &child->head, sizeof(fsl_ui_element_head));

    LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
            MSG_UI_ELEMENT_ATTACH(ui_element_type_name_internal[child->head.type], child->head.id, child->head.gid, ui_element_type_name_internal[parent->head.type], parent->head.id, parent->head.gid));

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_detach_func(fsl_ui_element *child)
{
    if (!ui_element_is_valid_internal(child))
    {
        LOGERROR(fsl_err,
                FSL_FLAG_LOG_NO_VERBOSE,
                MSG_ACTION_ERROR("Detach UI Element"));
        return fsl_err;
    }

    if (!child->parent)
        return FSL_ERR_SUCCESS;

    ++child->head.gen.transform;

    fsl_mem_handle_cache(&child->body);

    LOGTRACE(FSL_FLAG_LOG_NO_VERBOSE,
            MSG_UI_ELEMENT_DETACH(ui_element_type_name_internal[child->head.type], child->head.id, child->head.gid, ui_element_type_name_internal[child->parent->head.type], child->parent->head.id, child->parent->head.gid));

    child->parent = NULL;

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_bake_func(fsl_ui_element *element)
{
    ui_dispatch_assert_internal();

    if (!ui_element_is_valid_internal(element))
        return fsl_err;

    if (element->parent && ui_element_bake_notify_func_internal(element->parent, NULL))
    {
        if (fsl_ui_element_bake(element->parent) != FSL_ERR_SUCCESS)
            return fsl_err;
    }

    fsl_mem_handle_cache(&element->body);

    element->head.gen.transform_delta = element->head.gen.transform;
    if (element->parent)
        element->head.gen.self = element->parent->head.gen.attach;
    else
        element->head.gen.self = render_internal.size_gen;
    ++element->head.gen.attach;

    if (element->pre_bake_func.func)
        element->pre_bake_func.func(element, element->pre_bake_func.data);
    ui_element_bake_func_internal[element->head.type](element);
    if (element->post_bake_func.func)
        element->post_bake_func.func(element, element->post_bake_func.data);

    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

u32 fsl_ui_element_draw_func(fsl_ui_element *element)
{
    ui_dispatch_assert_internal();

    if (!ui_element_is_valid_internal(element))
        return fsl_err;

    if (element->head.flag & FSL_FLAG_UI_INACTIVE)
        return FSL_ERR_SUCCESS;

    if (ui_element_bake_notify_func_internal(element, NULL))
    {
        if (fsl_ui_element_bake(element) != FSL_ERR_SUCCESS)
            return fsl_err;
    }

    fsl_mem_handle_cache(&element->body);

    ui_element_listen_internal(element, render_internal.mouse_pos, render_internal.mouse_delta);
    ui_element_draw_func_internal[element->head.type](element);
    fsl_err = FSL_ERR_SUCCESS;
    return fsl_err;
}

/* ---- section: assertions ------------------------------------------------- */

#ifndef FSL_DEBUG_DISABLE_ASSERTIONS
/**
 *  @internal
 */
void ui_dispatch_assert_func(void)
{
    /* element type names */
    FSL_ASSERT(strncmp(ui_element_type_name_internal[FSL_UI_ELEMENT_TYPE_NONE], "none\0", 5) == 0);
    FSL_ASSERT(strncmp(ui_element_type_name_internal[FSL_UI_ELEMENT_TYPE_CONTAINER], "container\0", 10) == 0);
    FSL_ASSERT(strncmp(ui_element_type_name_internal[FSL_UI_ELEMENT_TYPE_RECTANGLE], "rectangle\0", 10) == 0);
    FSL_ASSERT(strncmp(ui_element_type_name_internal[FSL_UI_ELEMENT_TYPE_SPRITE], "sprite\0", 7) == 0);
    FSL_ASSERT(strncmp(ui_element_type_name_internal[FSL_UI_ELEMENT_TYPE_PANEL], "panel\0", 6) == 0);
    FSL_ASSERT(strncmp(ui_element_type_name_internal[FSL_UI_ELEMENT_TYPE_BUTTON], "button\0", 7) == 0);
    FSL_ASSERT(strncmp(ui_element_type_name_internal[FSL_UI_ELEMENT_TYPE_LABEL], "label\0", 6) == 0);
    FSL_ASSERT(strncmp(ui_element_type_name_internal[FSL_UI_ELEMENT_TYPE_GRAPH], "graph\0", 6) == 0);
    FSL_ASSERT(strncmp(ui_element_type_name_internal[FSL_UI_ELEMENT_TYPE_CUSTOM], "custom\0", 7) == 0);

    /* element type memory sizes */
    FSL_ASSERT(ui_element_memory_size_internal[FSL_UI_ELEMENT_TYPE_NONE] == 0);
    FSL_ASSERT(ui_element_memory_size_internal[FSL_UI_ELEMENT_TYPE_CONTAINER] == sizeof(fsl_ui_element_container));
    FSL_ASSERT(ui_element_memory_size_internal[FSL_UI_ELEMENT_TYPE_RECTANGLE] == sizeof(fsl_ui_element_rectangle));
    FSL_ASSERT(ui_element_memory_size_internal[FSL_UI_ELEMENT_TYPE_SPRITE] == sizeof(fsl_ui_element_sprite));
    FSL_ASSERT(ui_element_memory_size_internal[FSL_UI_ELEMENT_TYPE_PANEL] == sizeof(fsl_ui_element_panel));
    FSL_ASSERT(ui_element_memory_size_internal[FSL_UI_ELEMENT_TYPE_BUTTON] == sizeof(fsl_ui_element_button));
    FSL_ASSERT(ui_element_memory_size_internal[FSL_UI_ELEMENT_TYPE_LABEL] == sizeof(fsl_ui_element_label));
    FSL_ASSERT(ui_element_memory_size_internal[FSL_UI_ELEMENT_TYPE_GRAPH] == sizeof(fsl_ui_element_graph));
    FSL_ASSERT(ui_element_memory_size_internal[FSL_UI_ELEMENT_TYPE_CUSTOM] == sizeof(fsl_ui_element_custom));

    /* element type capability definitions */
    FSL_ASSERT(ui_element_capability_def_internal[FSL_UI_ELEMENT_TYPE_NONE] == 0);
    FSL_ASSERT(ui_element_capability_def_internal[FSL_UI_ELEMENT_TYPE_CONTAINER] == (
            FSL_FLAG_UI_CAN_EXPAND_X |
            FSL_FLAG_UI_CAN_EXPAND_Y));
    FSL_ASSERT(ui_element_capability_def_internal[FSL_UI_ELEMENT_TYPE_RECTANGLE] == (
            FSL_FLAG_UI_CAN_TEXTURE |
            FSL_FLAG_UI_CAN_EXPAND_X |
            FSL_FLAG_UI_CAN_EXPAND_Y |
            FSL_FLAG_UI_CAN_TINT));
    FSL_ASSERT(ui_element_capability_def_internal[FSL_UI_ELEMENT_TYPE_SPRITE] == (
            FSL_FLAG_UI_CAN_TEXTURE |
            FSL_FLAG_UI_CAN_EXPAND_X |
            FSL_FLAG_UI_CAN_EXPAND_Y |
            FSL_FLAG_UI_CAN_TINT));
    FSL_ASSERT(ui_element_capability_def_internal[FSL_UI_ELEMENT_TYPE_PANEL] == (
            FSL_FLAG_UI_CAN_TEXTURE |
            FSL_FLAG_UI_CAN_9_SLICE |
            FSL_FLAG_UI_CAN_EXPAND_X |
            FSL_FLAG_UI_CAN_EXPAND_Y |
            FSL_FLAG_UI_CAN_TINT));
    FSL_ASSERT(ui_element_capability_def_internal[FSL_UI_ELEMENT_TYPE_BUTTON] == (
            FSL_FLAG_UI_CAN_TEXTURE |
            FSL_FLAG_UI_CAN_9_SLICE |
            FSL_FLAG_UI_CAN_EXPAND_X |
            FSL_FLAG_UI_CAN_EXPAND_Y |
            FSL_FLAG_UI_CAN_TINT));
    FSL_ASSERT(ui_element_capability_def_internal[FSL_UI_ELEMENT_TYPE_LABEL] == (
            FSL_FLAG_UI_CAN_TINT |
            FSL_FLAG_UI_CAN_TEXT));
    FSL_ASSERT(ui_element_capability_def_internal[FSL_UI_ELEMENT_TYPE_GRAPH] == (
            FSL_FLAG_UI_CAN_EXPAND_X |
            FSL_FLAG_UI_CAN_EXPAND_Y |
            FSL_FLAG_UI_CAN_TINT |
            FSL_FLAG_UI_CAN_GRAPH));
    FSL_ASSERT(ui_element_capability_def_internal[FSL_UI_ELEMENT_TYPE_CUSTOM] == (
            FSL_FLAG_UI_CAN_EXPAND_X |
            FSL_FLAG_UI_CAN_EXPAND_Y |
            FSL_FLAG_UI_CAN_CUSTOM_DRAW));

    /* element type bake functions */
    FSL_ASSERT(ui_element_bake_func_internal[FSL_UI_ELEMENT_TYPE_NONE] == ui_element_none_bake_func);
    FSL_ASSERT(ui_element_bake_func_internal[FSL_UI_ELEMENT_TYPE_CONTAINER] == ui_element_container_bake_func);
    FSL_ASSERT(ui_element_bake_func_internal[FSL_UI_ELEMENT_TYPE_RECTANGLE] == ui_element_rectangle_bake_func);
    FSL_ASSERT(ui_element_bake_func_internal[FSL_UI_ELEMENT_TYPE_SPRITE] == ui_element_sprite_bake_func);
    FSL_ASSERT(ui_element_bake_func_internal[FSL_UI_ELEMENT_TYPE_PANEL] == ui_element_panel_bake_func);
    FSL_ASSERT(ui_element_bake_func_internal[FSL_UI_ELEMENT_TYPE_BUTTON] == ui_element_button_bake_func);
    FSL_ASSERT(ui_element_bake_func_internal[FSL_UI_ELEMENT_TYPE_LABEL] == ui_element_label_bake_func);
    FSL_ASSERT(ui_element_bake_func_internal[FSL_UI_ELEMENT_TYPE_GRAPH] == ui_element_graph_bake_func);
    FSL_ASSERT(ui_element_bake_func_internal[FSL_UI_ELEMENT_TYPE_CUSTOM] == ui_element_custom_bake_func);

    /* element type draw functions */
    FSL_ASSERT(ui_element_draw_func_internal[FSL_UI_ELEMENT_TYPE_NONE] == ui_element_none_draw_func);
    FSL_ASSERT(ui_element_draw_func_internal[FSL_UI_ELEMENT_TYPE_CONTAINER] == ui_element_container_draw_func);
    FSL_ASSERT(ui_element_draw_func_internal[FSL_UI_ELEMENT_TYPE_RECTANGLE] == ui_element_rectangle_draw_func);
    FSL_ASSERT(ui_element_draw_func_internal[FSL_UI_ELEMENT_TYPE_SPRITE] == ui_element_sprite_draw_func);
    FSL_ASSERT(ui_element_draw_func_internal[FSL_UI_ELEMENT_TYPE_PANEL] == ui_element_panel_draw_func);
    FSL_ASSERT(ui_element_draw_func_internal[FSL_UI_ELEMENT_TYPE_BUTTON] == ui_element_button_draw_func);
    FSL_ASSERT(ui_element_draw_func_internal[FSL_UI_ELEMENT_TYPE_LABEL] == ui_element_label_draw_func);
    FSL_ASSERT(ui_element_draw_func_internal[FSL_UI_ELEMENT_TYPE_GRAPH] == ui_element_graph_draw_func);
    FSL_ASSERT(ui_element_draw_func_internal[FSL_UI_ELEMENT_TYPE_CUSTOM] == ui_element_custom_draw_func);
}
#endif /* FSL_DEBUG_DISABLE_ASSERTIONS */
