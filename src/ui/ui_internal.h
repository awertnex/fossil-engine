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
 *  @file ui_internal.h
 *
 *  @brief UI internal definitions.
 *
 *  @internal
 */

#ifndef FSL_UI_INTERNAL_H
#define FSL_UI_INTERNAL_H

#include "../common/types.h"

#include "ui_element.h"
#include "ui_types.h"

/**
 *  @brief align text relative to accumulated width/height of text at any given
 *  point of parsing glyph metrics.
 *
 *  @param text raw text string.
 *  @param buf buffer of glyphs to adjust positions.
 *  @param i current parsing position in `text`.
 *  @param cursor current parsing position in `buf`.
 *  @param size_x accumulated text advance at time of invocation.
 *  @param size_y accumulated text height at time of invocation.
 *
 *  @internal
 */
typedef void ui_text_align_func(const char *text, struct fsl_glyph_render_data *buf,
	i64 i, i64 cursor, f32 size_x, f32 size_y);

typedef void ui_event_respond_func(struct fsl_ui_element *element,
	struct fsl_ui_event_callback *callback);

/**
 *  @internal
 */
enum ui_element_capability_internal {
	FSL_FLAG_UI_CAN_TEXTURE =       1 << 0,
	FSL_FLAG_UI_CAN_9_SLICE =       1 << 1,
	FSL_FLAG_UI_CAN_EXPAND_X =      1 << 2,
	FSL_FLAG_UI_CAN_EXPAND_Y =      1 << 3,
	FSL_FLAG_UI_CAN_TINT =          1 << 4,
	FSL_FLAG_UI_CAN_TEXT =          1 << 5,
	FSL_FLAG_UI_CAN_GRAPH =         1 << 6,
	FSL_FLAG_UI_CAN_CUSTOM_DRAW =   1 << 7
}; /* ui_element_capability_internal */

/**
 *  @brief white texture used for drawing UI rectangles or any element that uses
 *  tint without requiring a texture.
 *
 *  @internal
 */
extern struct fsl_texture ui_texture_blank_internal;

/**
 *  @brief string representation of element types.
 *
 *  @internal
 */
extern char *ui_element_type_name_internal[FSL_UI_ELEMENT_TYPE_COUNT];

/**
 *  @internal
 */
extern u64 ui_element_memory_size_internal[FSL_UI_ELEMENT_TYPE_COUNT];

/**
 *  @brief define capabilities of every element type.
 *
 *  @internal
 */
extern u64 ui_element_capability_def_internal[FSL_UI_ELEMENT_TYPE_COUNT];

/* ---- section: signatures: ui element ------------------------------------- */

/**
 *  @brief general error-checking for element validity.
 *
 *  @internal
 *
 *  checks for out-of-range values and logs accordingly, and possibly checks
 *  other stuff.
 */
b8 ui_element_is_valid_internal(struct fsl_ui_element *element);

/**
 *  @brief like @ref ui_element_is_valid_internal(), but only for the UI element
 *  initialization function.
 *
 *  @internal
 */
b8 ui_element_init_is_valid_internal(struct fsl_ui_element *element,
	enum fsl_ui_element_type type);

/**
 *  @brief push a UI element's body onto an internal memory arena.
 *
 *  @internal
 *
 *  gives memory handle to `element->body`.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
u32 ui_element_push_internal(struct fsl_ui_element *element, enum fsl_ui_element_type type);

/**
 *  @brief push a graph UI element's buffers onto an internal memory arena.
 *
 *  @internal
 *
 *  gives memory handle to `element->body.p.buf.data` and
 *  `element->body.p.buf.data_baked` if UI element is a graph type.
 *
 *  @param len number of members in buffer.
 *
 *  @return non-zero on failure and @ref fsl_err is set accordingly.
 */
u32 ui_element_push_graph_internal(struct fsl_ui_element *element, struct fsl_mem_handle *buf,
	struct fsl_mem_handle *buf_baked, fsl_len len);

/**
 *  @brief check whether an element needs baking, can affect attached children.
 *
 *  @internal
 *
 *  calls both default bake-notify function (if not overridden by user) and
 *  user-attached callback if provided.
 *
 *  @return TRUE if element should bake, FALSE otherwise.
 */
b8 ui_element_bake_notify_func_internal(struct fsl_ui_element *element, void *data);

/**
 *  @brief default bake-notify function for an initialized UI element.
 *
 *  @internal
 *
 *  @return TRUE if element should bake, FALSE otherwise.
 */
b8 ui_element_bake_notify_default_func_internal(struct fsl_ui_element *element, void *data);

/**
 *  @brief check whether a graph element needs baking and notify its children if
 *  so.
 *
 *  @internal
 *
 *  @return FALSE on failure.
 */
b8 ui_element_should_bake_graph_internal(struct fsl_ui_element *element);

/**
 *  @brief poll event data and parse element's callbacks (e.g., button pressed).
 *
 *  @internal
 *
 *  @remark called automatically from @ref fsl_ui_element_draw().
 */
void ui_element_listen_internal(struct fsl_ui_element *element, v2f64 mouse_pos,
	v2f64 mouse_delta);

/**
 *  @brief apply element transforms to `element->transform.baked`.
 *
 *  @internal
 *
 *  @remark called automatically from @ref fsl_ui_element_bake().
 */
void ui_element_transform_apply_internal(struct fsl_ui_element *element);

/**
 *  @brief apply element transforms to `element->transform.baked`, but for
 *  text-based elements.
 *
 *  @internal
 *
 *  @param text_dimensions outer bounding box of text contents.
 *
 *  @remark called automatically from @ref fsl_ui_element_bake().
 */
void ui_element_transform_apply_text_internal(struct fsl_ui_element *element,
	v2i32 text_dimensions);

/**
 *  @brief convert glyph metrics from 'em' to normalized coordinates based on
 *  scale.
 *
 *  @internal
 */
void ui_glyph_metrics_bake_internal(const struct fsl_glyph *src, struct fsl_glyph_baked *dst,
	u64 count, f32 scale_x, f32 scale_y);

/**
 *  @brief bake nothing, placeholder for non-bake-able element types.
 *
 *  @internal
 *
 *  @note called indirectly via a function pointer array.
 */
void ui_element_none_bake_func(struct fsl_ui_element *element);

/**
 *  @brief bake a container.
 *
 *  @internal
 *
 *  @note called indirectly via a function pointer array.
 */
void ui_element_container_bake_func(struct fsl_ui_element *element);

/**
 *  @brief bake a rectangle.
 *
 *  @internal
 *
 *  @note called indirectly via a function pointer array.
 */
void ui_element_rectangle_bake_func(struct fsl_ui_element *element);

/**
 *  @brief bake a sprite.
 *
 *  @internal
 *
 *  @note called indirectly via a function pointer array.
 */
void ui_element_sprite_bake_func(struct fsl_ui_element *element);

/**
 *  @brief bake a 9-slice panel.
 *
 *  @internal
 */
void ui_element_panel_bake_func(struct fsl_ui_element *element);

/**
 *  @brief bake a button.
 *
 *  @internal
 */
void ui_element_button_bake_func(struct fsl_ui_element *element);

/**
 *  @brief bake a label.
 *
 *  @internal
 */
void ui_element_label_bake_func(struct fsl_ui_element *element);

/**
 *  @brief bake a graph.
 *
 *  @internal
 */
void ui_element_graph_bake_func(struct fsl_ui_element *element);

/**
 *  @brief bake a custom drawable.
 *
 *  @internal
 */
void ui_element_custom_bake_func(struct fsl_ui_element *element);

/**
 *  @brief make a 1-slice quad.
 *
 *  @internal
 *
 *  makes a render-ready quad from an element's baked transform.
 */
void ui_element_quad_1_slice_make_internal(struct fsl_ui_element *element,
	struct fsl_ui_quad_1_slice *quad, v2i32 texture_size);

/**
 *  @brief make a 9-slice quad.
 *
 *  @internal
 *
 *  makes 9 render-ready quads from an element's baked transform for 9-slice
 *  rendering.
 */
void ui_element_quad_9_slice_make_internal(struct fsl_ui_element *element,
	struct fsl_ui_quad_9_slice *quad, v2i32 texture_size);

/**
 *  @brief draw nothing, placeholder for non-drawable element types.
 *
 *  @internal
 *
 *  @note called indirectly via a function pointer array.
 */
void ui_element_none_draw_func(struct fsl_ui_element *element);

/**
 *  @brief draw a container.
 *
 *  @internal
 *
 *  only draws attached children.
 *
 *  @note called indirectly via a function pointer array.
 */
void ui_element_container_draw_func(struct fsl_ui_element *element);

/**
 *  @brief draw a rectangle.
 *
 *  @internal
 *
 *  @note called indirectly via a function pointer array.
 */
void ui_element_rectangle_draw_func(struct fsl_ui_element *element);

/**
 *  @brief draw a sprite.
 *
 *  @internal
 *
 *  @note called indirectly via a function pointer array.
 */
void ui_element_sprite_draw_func(struct fsl_ui_element *element);

/**
 *  @brief draw a 9-slice panel.
 *
 *  @internal
 *
 *  @note called indirectly via a function pointer array.
 */
void ui_element_panel_draw_func(struct fsl_ui_element *element);

/**
 *  @brief draw a button.
 *
 *  @internal
 *
 *  @note called indirectly via a function pointer array.
 */
void ui_element_button_draw_func(struct fsl_ui_element *element);

/**
 *  @brief draw a label.
 *
 *  @internal
 *
 *  @note called indirectly via a function pointer array.
 */
void ui_element_label_draw_func(struct fsl_ui_element *element);

/**
 *  @brief draw a graph.
 *
 *  @internal
 *
 *  @note called indirectly via a function pointer array.
 */
void ui_element_graph_draw_func(struct fsl_ui_element *element);

/**
 *  @brief draw a custom UI element.
 *
 *  @internal
 *
 *  @note called indirectly via a function pointer array.
 */
void ui_element_custom_draw_func(struct fsl_ui_element *element);

/* ---- section: signatures: ui event --------------------------------------- */

/**
 *  @internal
 */
void ui_event_init_internal(void);

/* ---- section: defaults --------------------------------------------------- */

void ui_panel_default_active_make_internal(v4u8 *buf, i32 size_x, i32 size_y);
void ui_panel_default_inactive_make_internal(v4u8 *buf, i32 size_x, i32 size_y);
void ui_button_default_active_make_internal(v4u8 *buf, i32 size_x, i32 size_y);
void ui_button_default_inactive_make_internal(v4u8 *buf, i32 size_x, i32 size_y);
void ui_button_default_pressed_make_internal(v4u8 *buf, i32 size_x, i32 size_y);
void ui_button_default_selected_make_internal(v4u8 *buf, i32 size_x, i32 size_y);

/* ---- section: assertions ------------------------------------------------- */

#ifdef FSL_DEBUG_DISABLE_ASSERTIONS
#	define ui_dispatch_assert_internal()
#else
#	define ui_dispatch_assert_internal() ui_dispatch_assert_func()

	/**
	 *  @internal
	 */
	void ui_dispatch_assert_func(void);

#endif /* FSL_DEBUG_DISABLE_ASSERTIONS */

#endif /* FSL_UI_INTERNAL_H */
