#include "../fossil/deps/fossil/common/engine_info.h"

#include "../fossil/deps/fossil/external/buildtool/buildtool.h"
#include "../fossil/deps/fossil/buildtool_config.h"

#define DIR_ROOT "../"
#define DIR_DEPS "../fossil/"

#define DIR_GAME                "game_hhc/"
#define DIR_SRC_GAME            DIR_GAME"src/"
#define DIR_OUT_GAME            DIR_GAME"out/"

#define DIR_TEXT_RENDERING      "text_rendering/"
#define DIR_SRC_TEXT_RENDERING  DIR_TEXT_RENDERING"src/"
#define DIR_OUT_TEXT_RENDERING  DIR_TEXT_RENDERING"out/"

#define DIR_COMPOSABLE_UI       "composable_ui/"
#define DIR_SRC_COMPOSABLE_UI   DIR_COMPOSABLE_UI"src/"
#define DIR_OUT_COMPOSABLE_UI   DIR_COMPOSABLE_UI"out/"

#define DIR_SIMPLE_GRAPH        "simple_graph/"
#define DIR_SRC_SIMPLE_GRAPH    DIR_SIMPLE_GRAPH"src/"
#define DIR_OUT_SIMPLE_GRAPH    DIR_SIMPLE_GRAPH"out/"

#define TEST_NAME_WIDTH 32
#define TEST_NAME_WIDTH_FULL 64

typedef struct fsl_test_info
{
    str *name;      /* test name (e.g., composable_ui) */
    str *abbrev;    /* test name abbreviation (e.g., ui) */
    u32 (*build_func)(int argc, char **argv);
} fsl_test_info;

bt_buf cmd = {0}; /* build cmd */

static str str_cflags_release[][CMD_SIZE] =
{
    "-DFOSSIL_RELEASE_BUILD",
    "-DFSL_DEBUG_DISABLE_ASSERTIONS",
    "-DFSL_DEBUG_DISABLE_STATIC_ASSERTIONS",
    "-DFSL_DEBUG_DISABLE_DEBUG_LOGS",
    "-DFSL_DEBUG_DISABLE_TRACE_LOGS",
    "-Ofast"
};

static str str_cflags_debug[][CMD_SIZE] =
{
    "-Wall",
    "-Wextra",
    "-Wpedantic",
    "-Wformat-truncation=0",
    "-Werror=implicit-function-declaration",
    "-Wno-long-long",
    "-O0",
    "-ggdb"
};

u32 build_game(int argc, char **argv);
u32 build_text_rendering(int argc, char **argv);
u32 build_composable_ui(int argc, char **argv);
u32 build_simple_graph(int argc, char **argv);

fsl_test_info test_list[] =
{
    /* name             abbreviation    build function */
    {"game_hhc",        "hhc",          build_game},
    {"text_rendering",  "txt",          build_text_rendering},
    {"composable_ui",   "ui",           build_composable_ui},
    {"simple_graph",    "graph",        build_simple_graph}
};

int main(int argc, char **argv)
{
    u64 i = 0;
    u64 cursor = 0;

    if (find_token("help", argc, argv))
    {
        printf("%s",
                "Usage: ./build [options]...\n"
                "Options:\n"
                "    help       print this help\n"
                "    list       list available examples\n"
                "    show       show build command in list format\n"
                "    raw        show build command in raw format\n"
                "    self       build build source\n");
        _exit(ERR_SUCCESS);
    }

    /* if error, will fail and exit */
    build_init(argc, argv, "build.c", "build"EXE);

    if (find_token("list", argc, argv))
    {
        printf("%s", "available examples:\n");
        cursor = printf("%s", "    id      name");
        for (; cursor < TEST_NAME_WIDTH; ++cursor)
            putchar(' ');
        printf("%s\n", "abbreviation");
        for (cursor = 0; cursor < TEST_NAME_WIDTH_FULL; ++cursor)
            putchar('-');
        putchar('\n');
        for (i = 0; i < arr_len(test_list); ++i)
        {
            cursor = printf("    %04" PRIu64 "    %s", i, test_list[i].name);
            for (; cursor < TEST_NAME_WIDTH; ++cursor)
                putchar(' ');
            printf("%s\n", test_list[i].abbrev);
        }
        _exit(ERR_SUCCESS);
    }

    for (i = 0; i < arr_len(test_list); ++i)
    {
        if (find_token(test_list[i].name, argc, argv) || find_token(test_list[i].abbrev, argc, argv))
            return test_list[i].build_func(argc, argv);
    }

    LOGWARNING(ERR_BUILD_FUNCTION_NOT_FOUND, FALSE,
            logger_stringf("%s\n", "No Test Specified, Pass Test Directory Name As Argument"));
    cmd_fail(NULL);

    build_err = ERR_SUCCESS;
    return build_err;
}

u32 build_game(int argc, char **argv)
{
    u32 i = 0;
    LOGWARNING(0, FALSE, "THIS VERSION SAVES CHUNKS AS SEPARATE FILES ON DISK, VERY DISK-HEAVY AND PERFORMANCE INTENSIVE\n\n");

    if (is_dir_exists(DIR_SRC_GAME, TRUE) != ERR_SUCCESS)
        return build_err;

    make_dir(DIR_OUT_GAME);

    cmd_push(&cmd, COMPILER);

    if (find_token("release", argc, argv))
        for (i = 0; i < arr_len(str_cflags_release); ++i)
            cmd_push(&cmd, str_cflags_release[i]);
    else
        for (i = 0; i < arr_len(str_cflags_debug); ++i)
            cmd_push(&cmd, str_cflags_debug[i]);

    cmd_push(&cmd, DIR_SRC_GAME"main.c");
    cmd_push(&cmd, DIR_SRC_GAME"chunking/chunk_draw.c");
    cmd_push(&cmd, DIR_SRC_GAME"chunking/chunk_work.c");
    cmd_push(&cmd, DIR_SRC_GAME"chunking/chunking.c");
    cmd_push(&cmd, DIR_SRC_GAME"gui/gui.c");
    cmd_push(&cmd, DIR_SRC_GAME"gui/gui_callbacks.c");
    cmd_push(&cmd, DIR_SRC_GAME"gui/gui_graphs.c");
    cmd_push(&cmd, DIR_SRC_GAME"gui/gui_menus.c");
    cmd_push(&cmd, DIR_SRC_GAME"plugins/chunking_debug_tools/chunk_gizmo.c");
    cmd_push(&cmd, DIR_SRC_GAME"plugins/chunking_debug_tools/chunking_debug_tools.c");
    cmd_push(&cmd, DIR_SRC_GAME"plugins/super_debugger/super_debugger.c");
    cmd_push(&cmd, DIR_SRC_GAME"plugins/super_debugger/super_debugger_callbacks.c");
    cmd_push(&cmd, DIR_SRC_GAME"settings/settings.c");
    cmd_push(&cmd, DIR_SRC_GAME"terrain/biome.c");
    cmd_push(&cmd, DIR_SRC_GAME"terrain/terrain.c");
    cmd_push(&cmd, DIR_SRC_GAME"terrain/terrain_shapers/default.c");
    cmd_push(&cmd, DIR_SRC_GAME"assets.c");
    cmd_push(&cmd, DIR_SRC_GAME"common.c");
    cmd_push(&cmd, DIR_SRC_GAME"dir.c");
    cmd_push(&cmd, DIR_SRC_GAME"input.c");
    cmd_push(&cmd, DIR_SRC_GAME"player.c");
    cmd_push(&cmd, DIR_SRC_GAME"world.c");
    cmd_push(&cmd, "-I"DIR_DEPS);
    cmd_push(&cmd, "-std="FSL_ENGINE_C_STD);
    cmd_push(&cmd, "-Ofast");
    cmd_push(&cmd, "-L"DIR_ROOT"lib/"FSL_PLATFORM);
    fsl_engine_runtime_path_set(&cmd);
    fsl_engine_libs_link(&cmd);
    cmd_push(&cmd, "-o");
    cmd_push(&cmd, DIR_OUT_GAME"hhc");
    cmd_ready(&cmd);

    if (exec(&cmd, "build_game().cmd") != ERR_SUCCESS)
        cmd_fail(&cmd);

    if (
            copy_dir(DIR_ROOT"fossil/fossil/", DIR_OUT_GAME, TRUE) != ERR_SUCCESS ||
            copy_dir(DIR_GAME"assets/", DIR_OUT_GAME, FALSE) != ERR_SUCCESS)
        cmd_fail(&cmd);

    build_err = ERR_SUCCESS;
    return build_err;
}

u32 build_text_rendering(int argc, char **argv)
{
    u32 i = 0;
    if (is_dir_exists(DIR_SRC_TEXT_RENDERING, TRUE) != ERR_SUCCESS)
        return build_err;

    make_dir(DIR_OUT_TEXT_RENDERING);

    cmd_push(&cmd, COMPILER);

    if (find_token("release", argc, argv))
        for (i = 0; i < arr_len(str_cflags_release); ++i)
            cmd_push(&cmd, str_cflags_release[i]);
    else
        for (i = 0; i < arr_len(str_cflags_debug); ++i)
            cmd_push(&cmd, str_cflags_debug[i]);

    cmd_push(&cmd, DIR_SRC_TEXT_RENDERING"main.c");
    cmd_push(&cmd, "-std="FSL_ENGINE_C_STD);
    cmd_push(&cmd, "-L"DIR_ROOT"lib/"FSL_PLATFORM);
    fsl_engine_libs_link(&cmd);
    fsl_engine_runtime_path_set(&cmd);
    cmd_push(&cmd, "-o");
    cmd_push(&cmd, DIR_OUT_TEXT_RENDERING"txt");
    cmd_ready(&cmd);

    if (exec(&cmd, "build_text_rendering().cmd") != ERR_SUCCESS)
        cmd_fail(&cmd);

    if (copy_dir(DIR_ROOT"fossil/fossil/", DIR_OUT_TEXT_RENDERING, TRUE) != ERR_SUCCESS)
        cmd_fail(&cmd);

    build_err = ERR_SUCCESS;
    return build_err;
}

u32 build_composable_ui(int argc, char **argv)
{
    u32 i = 0;
    if (is_dir_exists(DIR_SRC_COMPOSABLE_UI, TRUE) != ERR_SUCCESS)
        return build_err;

    make_dir(DIR_OUT_COMPOSABLE_UI);

    cmd_push(&cmd, COMPILER);

    if (find_token("release", argc, argv))
        for (i = 0; i < arr_len(str_cflags_release); ++i)
            cmd_push(&cmd, str_cflags_release[i]);
    else
        for (i = 0; i < arr_len(str_cflags_debug); ++i)
            cmd_push(&cmd, str_cflags_debug[i]);

    cmd_push(&cmd, DIR_SRC_COMPOSABLE_UI"main.c");
    cmd_push(&cmd, "-std="FSL_ENGINE_C_STD);
    cmd_push(&cmd, "-L"DIR_ROOT"lib/"FSL_PLATFORM);
    fsl_engine_libs_link(&cmd);
    fsl_engine_runtime_path_set(&cmd);
    cmd_push(&cmd, "-o");
    cmd_push(&cmd, DIR_OUT_COMPOSABLE_UI"ui");
    cmd_ready(&cmd);

    if (exec(&cmd, "build_composable_ui().cmd") != ERR_SUCCESS)
        cmd_fail(&cmd);

    if (
            copy_dir(DIR_ROOT"fossil/fossil/", DIR_OUT_COMPOSABLE_UI, TRUE) != ERR_SUCCESS ||
            copy_dir(DIR_COMPOSABLE_UI"assets/", DIR_OUT_COMPOSABLE_UI, FALSE) != ERR_SUCCESS)
        cmd_fail(&cmd);

    build_err = ERR_SUCCESS;
    return build_err;
}

u32 build_simple_graph(int argc, char **argv)
{
    u32 i = 0;
    if (is_dir_exists(DIR_SRC_SIMPLE_GRAPH, TRUE) != ERR_SUCCESS)
        return build_err;

    make_dir(DIR_OUT_SIMPLE_GRAPH);

    cmd_push(&cmd, COMPILER);

    if (find_token("release", argc, argv))
        for (i = 0; i < arr_len(str_cflags_release); ++i)
            cmd_push(&cmd, str_cflags_release[i]);
    else
        for (i = 0; i < arr_len(str_cflags_debug); ++i)
            cmd_push(&cmd, str_cflags_debug[i]);

    cmd_push(&cmd, DIR_SRC_SIMPLE_GRAPH"main.c");
    cmd_push(&cmd, "-std="FSL_ENGINE_C_STD);
    cmd_push(&cmd, "-L"DIR_ROOT"lib/"FSL_PLATFORM);
    fsl_engine_libs_link(&cmd);
    fsl_engine_runtime_path_set(&cmd);
    cmd_push(&cmd, "-o");
    cmd_push(&cmd, DIR_OUT_SIMPLE_GRAPH"graph");
    cmd_ready(&cmd);

    if (exec(&cmd, "build_simple_graph().cmd") != ERR_SUCCESS)
        cmd_fail(&cmd);

    if (copy_dir(DIR_ROOT"fossil/fossil/", DIR_OUT_SIMPLE_GRAPH, TRUE) != ERR_SUCCESS)
        cmd_fail(&cmd);

    build_err = ERR_SUCCESS;
    return build_err;
}
