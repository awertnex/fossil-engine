#include "deps/fossil/fossil_engine.h"

fsl_render *render = {0};
fsl_key_bind bind_quit = {0};
fsl_ui_element font_test = {0};

int main(int argc, char **argv)
{
    if (fsl_engine_init(argc, argv, NULL, 800, 800, 0) != FSL_ERR_SUCCESS)
        goto cleanup;

    render = fsl_render_get();
    bind_quit = fsl_key_bind_init(FSL_KEY_Q, 0, 0, 0, 0);
    fsl_ui_element_init(&font_test, FSL_UI_ELEMENT_TYPE_LABEL);
    fsl_ui_element_size_set(&font_test, render->size.y, render->size.y, 0, 0);
    fsl_ui_element_text_font_set(&font_test, &fsl_font_buf[2]);
    fsl_ui_element_text_font_size_set(&font_test, 128, 0);
    fsl_ui_element_text_string_set(&font_test,
            "the quick brown fox jumps over the lazy dog\n"
            "THE QUICK BROWN FOX JUMPS OVER THE LAZY DOG\n"
            "0oO8 iIl|1L 0123456789\n"
            "`'\",._ (){}[]<> -+=/\\ ~!@#$%^&*?");

    while (fsl_engine_is_running(NULL))
    {
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);

        fsl_ui_start(FALSE);
        fsl_ui_element_draw(&font_test);
        fsl_fbo_blit(0);
        fsl_ui_stop();

        if (fsl_is_key_press(bind_quit))
            fsl_request_engine_close();
    }

cleanup:

    fsl_engine_close();
    return 0;
}
