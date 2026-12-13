#include "deps/fossil/fossil_engine.h"

fsl_render *render = NULL;
fsl_key_bind bind_quit = {0};
fsl_ui_element panel = {0}; /* we don't need this, it just looks better */
fsl_ui_element graph = {0};

int main(int argc, char **argv)
{
    if (fsl_engine_init(argc, argv, NULL, 800, 800, 0) != FSL_ERR_SUCCESS)
        goto cleanup;

    render = fsl_render_get(); /* for delta time */
    bind_quit = fsl_key_bind_init(FSL_KEY_Q, 0, 0, 0, 0);

    /* element: panel */
    fsl_ui_element_init(&panel, FSL_UI_ELEMENT_TYPE_PANEL);
    fsl_ui_element_size_set(&panel, 600, 200, 0, 0);

    /* element: graph */
    fsl_ui_element_init(&graph, FSL_UI_ELEMENT_TYPE_GRAPH);
    /* allocate the graph buffer with buffer size and refresh rate respectively */
    fsl_ui_element_graph_init(&graph, 256, 60);
    fsl_ui_element_flags_add(&graph, FSL_FLAG_UI_EXPAND_X | FSL_FLAG_UI_EXPAND_Y |
            FSL_FLAG_UI_GRAPH_NORMALIZE); /* set preferred flags */
    fsl_ui_element_attach(&panel, &graph);

    while (fsl_engine_is_running(NULL))
    {
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

        /* push data as per refresh rate specified, here we're pushing FPS */
        fsl_ui_element_graph_push(&graph, 1.0f / render->time_delta_f);

        fsl_ui_start(TRUE);
        fsl_ui_element_draw(&panel);
        fsl_ui_element_draw(&graph);
        fsl_ui_stop();
        fsl_fbo_blit(0);

        if (fsl_is_key_press(bind_quit))
            fsl_request_engine_close();
    }

cleanup:

    fsl_engine_close();
    return 0;
}
