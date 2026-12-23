#include "src/common/engine_info.h"

#include "src/external/buildtool/buildtool.h"
#include "src/buildtool_config.h"

#define DIR_SRC "src/"
#define DIR_DEPS "deps/"
#define DIR_DST "fossil/" /* your project name */

bt_buf cmd = {0};

static str str_cflags[][CMD_SIZE] =
{
    "-shared",
    "-fPIC",
    "-fvisibility=hidden",
    "-std="FSL_ENGINE_C_STD,
    "-DGLAD_API_CALL_EXPORT",
    "-DGLAD_API_CALL_EXPORT_BUILD"
};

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

static str str_files[][CMD_SIZE] =
{
    DIR_SRC"external/glad/gl.c",
    DIR_SRC"assets/assets.c",
    DIR_SRC"assets/model.c",
    DIR_SRC"assets/mesh/mesh.c",
    DIR_SRC"assets/mesh/mesh_loader_fmesh.c",
    DIR_SRC"assets/mesh/mesh_loader_gltf.c",
    DIR_SRC"assets/mesh/mesh_loader_obj.c",
    DIR_SRC"engine/engine.c",
    DIR_SRC"engine/engine_assets.c",
    DIR_SRC"engine/engine_deps_implementation.c",
    DIR_SRC"file_io/file_io.c",
    DIR_SRC"file_io/file_io_"FSL_PLATFORM".c",
    DIR_SRC"input/input.c",
    DIR_SRC"input/input_key_codes.c",
    DIR_SRC"logger/logger.c",
    DIR_SRC"math/math.c",
    DIR_SRC"math/perlin_noise.c",
    DIR_SRC"memory/memory.c",
    DIR_SRC"memory/memory_"FSL_PLATFORM".c",
    DIR_SRC"physics/collision.c",
    DIR_SRC"physics/physics.c",
    DIR_SRC"process/process_"FSL_PLATFORM".c",
    DIR_SRC"serialization/serialization.c",
    DIR_SRC"shaders/shaders.c",
    DIR_SRC"shaders/shader_pre_processor.c",
    DIR_SRC"string/string.c",
    DIR_SRC"time/time.c",
    DIR_SRC"ui/ui.c",
    DIR_SRC"ui/ui_element.c",
    DIR_SRC"ui/ui_event.c"
};

static str str_files_plugins[][CMD_SIZE] =
{
    DIR_SRC"plugins/fsl_native/big_num_separator/big_num_separator.c",
    DIR_SRC"plugins/fsl_native/torus_noise/torus_noise.c",
    DIR_SRC"plugins/fsl_native/torus_noise/torus_sample.c"
};

static str str_make_dir[][CMD_SIZE] =
{
    DIR_DST,
    DIR_DST DIR_DEPS,
    DIR_DST DIR_DEPS DIR_DST,
    DIR_DST DIR_DEPS DIR_DST"assets/",
    DIR_DST DIR_DEPS DIR_DST"assets/mesh/",
    DIR_DST DIR_DEPS DIR_DST"common/",
    DIR_DST DIR_DEPS DIR_DST"debug/",
    DIR_DST DIR_DEPS DIR_DST"engine/",
    DIR_DST DIR_DEPS DIR_DST"file_io/",
    DIR_DST DIR_DEPS DIR_DST"input/",
    DIR_DST DIR_DEPS DIR_DST"external/",
    DIR_DST DIR_DEPS DIR_DST"external/glad/",
    DIR_DST DIR_DEPS DIR_DST"logger/",
    DIR_DST DIR_DEPS DIR_DST"math/",
    DIR_DST DIR_DEPS DIR_DST"memory/",
    DIR_DST DIR_DEPS DIR_DST"physics/",
    DIR_DST DIR_DEPS DIR_DST"process/",
    DIR_DST DIR_DEPS DIR_DST"serialization/",
    DIR_DST DIR_DEPS DIR_DST"shaders/",
    DIR_DST DIR_DEPS DIR_DST"string/",
    DIR_DST DIR_DEPS DIR_DST"time/",
    DIR_DST DIR_DEPS DIR_DST"ui/",

    DIR_DST DIR_DST,
    DIR_DST DIR_DST DIR_DST,
    DIR_DST DIR_DST DIR_DST"logs/",

    DIR_DST"lib/",
    DIR_DST"lib/"FSL_PLATFORM
};

static str str_make_dir_plugins[][CMD_SIZE] =
{
    DIR_DST DIR_DEPS DIR_DST"plugins/",
    DIR_DST DIR_DEPS DIR_DST"plugins/fsl_native/",
    DIR_DST DIR_DEPS DIR_DST"plugins/fsl_native/big_num_separator/",
    DIR_DST DIR_DEPS DIR_DST"plugins/fsl_native/torus_noise/"
};

static str *str_copy_operations[][48] =
{
    {DIR_SRC"external/glfw3.h",             DIR_DST DIR_DEPS DIR_DST"external/"},
    {DIR_SRC"external/glad/gl.h",           DIR_DST DIR_DEPS DIR_DST"external/glad/"},
    {DIR_SRC"external/glad/khrplatform.h",  DIR_DST DIR_DEPS DIR_DST"external/glad/"},

    {DIR_SRC"buildtool_config.h",           DIR_DST DIR_DEPS DIR_DST},
    {DIR_SRC"fossil_engine.h",              DIR_DST DIR_DEPS DIR_DST},
    {DIR_SRC"assets/asset_types.h",         DIR_DST DIR_DEPS DIR_DST"assets/"},
    {DIR_SRC"assets/assets.h",              DIR_DST DIR_DEPS DIR_DST"assets/"},
    {DIR_SRC"assets/mesh/mesh.h",           DIR_DST DIR_DEPS DIR_DST"assets/mesh/"},
    {DIR_SRC"debug/debug_assert.h",         DIR_DST DIR_DEPS DIR_DST"debug/"},
    {DIR_SRC"debug/debug_static_assert.h",  DIR_DST DIR_DEPS DIR_DST"debug/"},
    {DIR_SRC"engine/engine.h",              DIR_DST DIR_DEPS DIR_DST"engine/"},
    {DIR_SRC"engine/engine_assets.h",       DIR_DST DIR_DEPS DIR_DST"engine/"},
    {DIR_SRC"file_io/file_io.h",            DIR_DST DIR_DEPS DIR_DST"file_io/"},
    {DIR_SRC"input/input.h",                DIR_DST DIR_DEPS DIR_DST"input/"},
    {DIR_SRC"input/input_key_codes.h",      DIR_DST DIR_DEPS DIR_DST"input/"},
    {DIR_SRC"logger/logger.h",              DIR_DST DIR_DEPS DIR_DST"logger/"},
    {DIR_SRC"math/math.h",                  DIR_DST DIR_DEPS DIR_DST"math/"},
    {DIR_SRC"math/matrix.h",                DIR_DST DIR_DEPS DIR_DST"math/"},
    {DIR_SRC"math/noise.h",                 DIR_DST DIR_DEPS DIR_DST"math/"},
    {DIR_SRC"math/trigonometry.h",          DIR_DST DIR_DEPS DIR_DST"math/"},
    {DIR_SRC"math/vector.h",                DIR_DST DIR_DEPS DIR_DST"math/"},
    {DIR_SRC"memory/memory.h",              DIR_DST DIR_DEPS DIR_DST"memory/"},
    {DIR_SRC"memory/memory_types.h",        DIR_DST DIR_DEPS DIR_DST"memory/"},
    {DIR_SRC"physics/collision.h",          DIR_DST DIR_DEPS DIR_DST"physics/"},
    {DIR_SRC"physics/transform.h",          DIR_DST DIR_DEPS DIR_DST"physics/"},
    {DIR_SRC"physics/physics_types.h",      DIR_DST DIR_DEPS DIR_DST"physics/"},
    {DIR_SRC"process/process.h",            DIR_DST DIR_DEPS DIR_DST"process/"},
    {DIR_SRC"serialization/serialization.h", DIR_DST DIR_DEPS DIR_DST"serialization/"},
    {DIR_SRC"serialization/serialization_endianness.h", DIR_DST DIR_DEPS DIR_DST"serialization/"},
    {DIR_SRC"shaders/shader_types.h",       DIR_DST DIR_DEPS DIR_DST"shaders/"},
    {DIR_SRC"shaders/shaders.h",            DIR_DST DIR_DEPS DIR_DST"shaders/"},
    {DIR_SRC"string/string.h",              DIR_DST DIR_DEPS DIR_DST"string/"},
    {DIR_SRC"time/time.h",                  DIR_DST DIR_DEPS DIR_DST"time/"},
    {DIR_SRC"ui/ui.h",                      DIR_DST DIR_DEPS DIR_DST"ui/"},
    {DIR_SRC"ui/ui_config.h",               DIR_DST DIR_DEPS DIR_DST"ui/"},
    {DIR_SRC"ui/ui_element.h",              DIR_DST DIR_DEPS DIR_DST"ui/"},
    {DIR_SRC"ui/ui_event.h",                DIR_DST DIR_DEPS DIR_DST"ui/"},
    {DIR_SRC"ui/ui_types.h",                DIR_DST DIR_DEPS DIR_DST"ui/"}
};

static str *str_copy_operations_plugins[][48] =
{
    {DIR_SRC"plugins/fsl_native/big_num_separator/big_num_separator.h",
        DIR_DST DIR_DEPS DIR_DST"plugins/fsl_native/big_num_separator/"},

    {DIR_SRC"plugins/fsl_native/torus_noise/torus_noise.h",
        DIR_DST DIR_DEPS DIR_DST"plugins/fsl_native/torus_noise/"},

    {DIR_SRC"plugins/fsl_native/torus_noise/torus_sample.h",
        DIR_DST DIR_DEPS DIR_DST"plugins/fsl_native/torus_noise/"}
};

static str str_out[CMD_SIZE] = {0};
static str str_depl[CMD_SIZE] = {0};
static str str_link_operations[2][2][CMD_SIZE] = {0};

void make_the_fucking_header(void);
void make_the_fucking_source(void);

int main(int argc, char **argv)
{
    u32 i = 0;
    b8 is_release = FALSE;

    /* if error, will fail and exit */
    build_init(argc, argv, "build.c", "build"EXE);

    if (find_token("release", argc, argv))
        is_release = TRUE;

#ifdef PLATFORM_WIN
    snprintf(str_out, CMD_SIZE, "lib/"FSL_PLATFORM"/"FSL_FILE_NAME_LIB);
#else
    snprintf(str_out, CMD_SIZE, "lib/"FSL_PLATFORM"/"FSL_FILE_NAME_LIB".%u.%u.%u",
            FSL_ENGINE_VERSION_MAJOR,
            FSL_ENGINE_VERSION_MINOR,
            FSL_ENGINE_VERSION_PATCH);
    snprintf(str_link_operations[0][0], CMD_SIZE, FSL_FILE_NAME_LIB".%u.%u.%u",
            FSL_ENGINE_VERSION_MAJOR,
            FSL_ENGINE_VERSION_MINOR,
            FSL_ENGINE_VERSION_PATCH);
    snprintf(str_link_operations[0][1], CMD_SIZE, "lib/"FSL_PLATFORM"/"FSL_FILE_NAME_LIB".%u",
            FSL_ENGINE_VERSION_MAJOR);
    snprintf(str_link_operations[1][0], CMD_SIZE, FSL_FILE_NAME_LIB".%u",
            FSL_ENGINE_VERSION_MAJOR);
    snprintf(str_link_operations[1][1], CMD_SIZE, "lib/"FSL_PLATFORM"/%s", FSL_FILE_NAME_LIB);
#endif /* PLATFORM_WIN */

    snprintf(str_depl, CMD_SIZE, "fossil-engine-v%u.%u.%u%s-"FSL_DEPLOYMENT,
            FSL_ENGINE_VERSION_MAJOR,
            FSL_ENGINE_VERSION_MINOR,
            FSL_ENGINE_VERSION_PATCH,
            FSL_ENGINE_VERSION_BUILD);

    /* ---- building directories -------------------------------------------- */

    if (is_dir_exists(DIR_SRC, TRUE) != ERR_SUCCESS)
        return build_err;

    for (i = 0; i < arr_len(str_make_dir); ++i)
    {
        make_dir(str_make_dir[i]);
        if (build_err != ERR_SUCCESS && build_err != ERR_DIR_EXISTS)
            cmd_fail(&cmd);
    }

    for (i = 0; i < arr_len(str_make_dir_plugins); ++i)
    {
        make_dir(str_make_dir_plugins[i]);
        if (build_err != ERR_SUCCESS && build_err != ERR_DIR_EXISTS)
            cmd_fail(&cmd);
    }

    /* ---- building `cmd` -------------------------------------------------- */

    cmd_push(&cmd, COMPILER);

    if (is_release)
    {
        LOGINFO(FALSE, "Building Fossil Engine For Release..\n");
        for (i = 0; i < arr_len(str_cflags_release); ++i)
            cmd_push(&cmd, str_cflags_release[i]);
    }
    else
    {
        LOGINFO(FALSE, "Building Fossil Engine in Debug Mode..\n");
        for (i = 0; i < arr_len(str_cflags_debug); ++i)
            cmd_push(&cmd, str_cflags_debug[i]);
    }

    cmd_push(&cmd, stringf("-ffile-prefix-map=%s=", DIR_BUILDTOOL_BIN_ROOT));
    for (i = 0; i < arr_len(str_cflags); ++i)
        cmd_push(&cmd, str_cflags[i]);

    for (i = 0; i < arr_len(str_files); ++i)
        cmd_push(&cmd, str_files[i]);

    for (i = 0; i < arr_len(str_files_plugins); ++i)
        cmd_push(&cmd, str_files_plugins[i]);

    fsl_engine_runtime_path_set(&cmd);
    for (i = 0; i < arr_len(fsl_str_libs_internal); ++i)
        cmd_push(&cmd, fsl_str_libs_internal[i]);

    cmd_push(&cmd, "-o");
    cmd_push(&cmd, str_out);
    cmd_ready(&cmd);

    if (exec(&cmd, "build().cmd") != ERR_SUCCESS)
        cmd_fail(&cmd);

#ifdef PLATFORM_LINUX
    for (i = 0; i < arr_len(str_link_operations); ++i)
        make_symlink(str_link_operations[i][0], str_link_operations[i][1], TRUE);
#endif /* PLATFORM_LINUX */

    if (
            copy_dir(DIR_SRC"common/",      DIR_DST DIR_DEPS DIR_DST, FALSE) != ERR_SUCCESS ||
            copy_dir(DIR_SRC"external/buildtool/", DIR_DST DIR_DEPS DIR_DST"external/", FALSE) != ERR_SUCCESS ||
            copy_file("LICENSE",            DIR_DST DIR_DEPS DIR_DST) != ERR_SUCCESS ||
            copy_file("version.txt",        DIR_DST DIR_DEPS DIR_DST) != ERR_SUCCESS ||

            copy_dir("assets/",             DIR_DST DIR_DST DIR_DST, FALSE) != ERR_SUCCESS ||
            copy_file("LICENSE",            DIR_DST DIR_DST DIR_DST) != ERR_SUCCESS ||
            copy_file("version.txt",        DIR_DST DIR_DST DIR_DST) != ERR_SUCCESS ||

            copy_dir("lib/"FSL_PLATFORM,        DIR_DST "lib/"FSL_PLATFORM, TRUE) != ERR_SUCCESS ||
            copy_dir("lib/"FSL_PLATFORM,        DIR_DST DIR_DST, TRUE) != ERR_SUCCESS)
        cmd_fail(&cmd);

    for (i = 0; i < arr_len(str_copy_operations); ++i)
        if (copy_file(str_copy_operations[i][0], str_copy_operations[i][1]) != ERR_SUCCESS)
            cmd_fail(&cmd);

    for (i = 0; i < arr_len(str_copy_operations_plugins); ++i)
        if (copy_file(str_copy_operations_plugins[i][0], str_copy_operations_plugins[i][1]) != ERR_SUCCESS)
            cmd_fail(&cmd);

    if (is_release && copy_dir(DIR_DST, str_depl, FALSE) != ERR_SUCCESS)
        cmd_fail(&cmd);

    return ERR_SUCCESS;
}

/* ---- code generation stuff, ---------------------------------------------- */

void make_the_fucking_header(void)
{
    FILE *file = fopen("serialization.h", "w");
    str line_buf[STRING_MAX] = {0};
    str *line_buf_separator = NULL;
    i32 i = 0;
    u64 i_op = 0;
    u64 i_endian = 0;
    u64 i_len = 0;
    u64 i_type = 0;
    str doc_op[2][8] = {"write", "read"};
    str doc_endian[3][8] = {"data", "le", "be"};
    str doc_len[2][8] = {"", "buf_"};
    str doc_buf[2][2][2][16] =
    {
        {{"void *dst", "src"}, {"src", "void *dst"}},
        {{"void *dst", "const void *src"}, {"const void *src", "void *dst"}}
    };
    str doc_type[10][8] = {"u8", "i8", "u16", "i16", "u32", "i32", "f32", "u64", "i64", "f64"};
    str doc_type2[2][2][2][10][8] =
    {
        {
            {
                {"", "", "", "", "", "", "", "", "", ""},
                {"u8 ", "i8 ", "u16 ", "i16 ", "u32 ", "i32 ", "f32 ", "u64 ", "i64 ", "f64 "}
            },
            {
                {"u8 ", "i8 ", "u16 ", "i16 ", "u32 ", "i32 ", "f32 ", "u64 ", "i64 ", "f64 "},
                {"", "", "", "", "", "", "", "", "", ""}
            },
        },
        {
            {
                {"", "", "", "", "", "", "", "", "", ""},
                {"", "", "", "", "", "", "", "", "", ""}
            },
            {
                {"", "", "", "", "", "", "", "", "", ""},
                {"", "", "", "", "", "", "", "", "", ""}
            },
        },
    };
    str doc_desc[2][10][36] =
    {
        {
            "an unsigned 8-bit integer",
            "a signed 8-bit integer",
            "an unsigned 16-bit integer",
            "a signed 16-bit integer",
            "an unsigned 32-bit integer",
            "a signed 32-bit integer",
            "a 32-bit float",
            "an unsigned 64-bit integer",
            "a signed 64-bit integer",
            "a 64-bit float"
        },
        {
            "an unsigned 8-bit integer buffer",
            "a signed 8-bit integer buffer",
            "an unsigned 16-bit integer buffer",
            "a signed 16-bit integer buffer",
            "an unsigned 32-bit integer buffer",
            "a signed 32-bit integer buffer",
            "a 32-bit float buffer",
            "an unsigned 64-bit integer buffer",
            "a signed 64-bit integer buffer",
            "a 64-bit float buffer"
        }
    };
    str doc_order[3][32] = {".", ", in little-endian byte-order.", ", in big-endian byte-order."};
    str doc_param_1[2][2][40] =
    {
        {" *  @param dst buffer to write to.\n", " *  @param dst buffer to write to.\n"},
        {" *  @param src value to write.\n", " *  @param src buffer to read from.\n"}
    };
    str doc_param_2[2][2][40] =
    {
        {" *  @param src value to write.\n", " *  @param src buffer to read from.\n"},
        {" *  @param dst buffer to write to.\n", " *  @param dst buffer to write to.\n"}
    };
    str doc_param_3[2][68] = {"", " *  @param len number of elements to write to `dst` from `src`.\n"};

    fprintf(file, "%s",
            "/**\n"
            " *  Copyright 2026 Lily Awertnex\n"
            " *\n"
            " *  Licensed under the Apache License, Version 2.0 (the \"License\");\n"
            " *  you may not use this file except in compliance with the License.\n"
            " *  You may obtain a copy of the License at\n"
            " *\n"
            " *      http://www.apache.org/licenses/LICENSE-2.0\n"
            " *\n"
            " *  Unless required by applicable law or agreed to in writing, software\n"
            " *  distributed under the License is distributed on an \"AS IS\" BASIS,\n"
            " *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.\n"
            " *  See the License for the specific language governing permissions and\n"
            " *  limitations under the License.\n"
            " */\n"
            "\n"
            "/**\n"
            " *  @file serialization.h\n"
            " *\n"
            " *  @brief write data to and read data from buffers in an explicit byte-order or\n"
            " *  ignoring byte-order.\n"
            " */\n"
            "\n"
            "#ifndef FSL_SERIALIZATION_H\n"
            "#define FSL_SERIALIZATION_H\n"
            "\n"
            "#include \"../common/api.h\"\n"
            "#include \"../common/types.h\"\n"
            );

    for (i_op = 0; i_op < 2; ++i_op)
        for (i_endian = 0; i_endian < 3; ++i_endian)
            for (i_len = 0; i_len < 2; ++i_len)
            {
                if (i_op == 1 && i_len == 0)
                    continue;
                for (i_type = 0; i_type < 10; ++i_type)
                {
                    fprintf(file, "%s",
                            "\n"
                            "/**\n");

                    snprintf(line_buf, STRING_MAX,
                            " *  @brief %s %s into a buffer%s",
                            doc_op[i_op],
                            doc_desc[i_len][i_type],
                            doc_order[i_endian]);

                    if (strnlen(line_buf, STRING_MAX) > 80)
                    {
                        line_buf_separator = NULL;
                        for (i = 80; i >= 0; --i)
                            if (line_buf[i] == ' ')
                            {
                                line_buf_separator = &line_buf[i];
                                break;
                            }
                        if (line_buf_separator)
                            *line_buf_separator++ = 0;
                        fprintf(file, "%s\n", line_buf);
                        if (line_buf_separator && *line_buf_separator)
                            fprintf(file, " *  %s\n", line_buf_separator);
                    }
                    else
                        fprintf(file, "%s\n", line_buf);

                    fprintf(file,
                            " *\n"
                            "%s"
                            "%s"
                            "%s"
                            " *\n"
                            " *  @return length written, in bytes.\n"
                            " */\n"
                            "FSLAPI u64 fsl_%s_%s_%s%s(%s%s, %s%s%s);\n",

                            /* documentation */
                            doc_param_1[i_op][i_len],
                            doc_param_2[i_op][i_len],
                            doc_param_3[i_len],

                            /* signature */
                            doc_op[i_op],
                            doc_endian[i_endian],
                            doc_len[i_len],
                            doc_type[i_type],

                            /* param 1 */
                            doc_type2[i_len][i_op][0][i_type],
                            doc_buf[i_len][i_op][0],

                            /* param 2 */
                            doc_type2[i_len][i_op][1][i_type],
                            doc_buf[i_len][i_op][1],

                            /* param 3 */
                            i_len ? ", u64 len" : "");
                }
            }

    fprintf(file,
            "\n"
            "#endif /* FSL_SERIALIZATION_H */\n");
    fclose(file);
}

void make_the_fucking_source(void)
{
    FILE *file = fopen("serialization.c", "w");
    u64 i_op = 0;
    u64 i_endian = 0;
    u64 i_len = 0;
    u64 i_type = 0;
    str doc_op[2][8] = {"write", "read"};
    str doc_endian[3][8] = {"data", "le", "be"};
    str doc_len[2][8] = {"", "buf_"};
    str doc_buf[2][2][2][16] =
    {
        {{"void *dst", "src"}, {"src", "void *dst"}},
        {{"void *dst", "const void *src"}, {"const void *src", "void *dst"}}
    };
    str doc_type[2][10][8] =
    {
        {"u8", "i8", "u16", "i16", "u32", "i32", "f32", "u64", "i64", "f64"},
        {"u8", "u8", "u16", "u16", "u32", "u32", "u32", "u64", "u64", "u64"}
    };
    str doc_type2[2][2][2][10][8] =
    {
        {
            {
                {"", "", "", "", "", "", "", "", "", ""},
                {"u8 ", "i8 ", "u16 ", "i16 ", "u32 ", "i32 ", "f32 ", "u64 ", "i64 ", "f64 "}
            },
            {
                {"u8 ", "i8 ", "u16 ", "i16 ", "u32 ", "i32 ", "f32 ", "u64 ", "i64 ", "f64 "},
                {"", "", "", "", "", "", "", "", "", ""}
            },
        },
        {
            {
                {"", "", "", "", "", "", "", "", "", ""},
                {"", "", "", "", "", "", "", "", "", ""}
            },
            {
                {"", "", "", "", "", "", "", "", "", ""},
                {"", "", "", "", "", "", "", "", "", ""}
            },
        },
    };
    str doc_bswap[2][3][4][8] =
    {
        {
            {"", "", "", ""},
            {"htole8", "htole16", "htole32", "htole64"},
            {"htobe8", "htobe16", "htobe32", "htobe64"},
        },
        {
            {"", "", "", ""},
            {"le8toh", "le16toh", "le32toh", "le64toh"},
            {"be8toh", "be16toh", "be32toh", "be64toh"},
        }
    };
    i32 doc_type_index[10] = {0, 0, 1, 1, 2, 2, 2, 3, 3, 3};
    str doc_src_type[2][8] = {"&src", "src"};
    u32 doc_data_size[4] = {1, 2, 4, 8};
    str doc_macro[3][32] =
    {
        "SERIALIZE_DATA_FUNC_IMPL",
        "SERIALIZE_ENDIAN_FUNC_IMPL",
        "SERIALIZE_ENDIAN_BUF_FUNC_IMPL"
    };
    i32 doc_macro_index[2][2][3] =
    {
        {{0, 1, 1}, {0, 2, 2}},
        {{0, 2, 2}, {0, 2, 2}}
    };

    fprintf(file, "%s",
            "/**\n"
            " *  Copyright 2026 Lily Awertnex\n"
            " *\n"
            " *  Licensed under the Apache License, Version 2.0 (the \"License\");\n"
            " *  you may not use this file except in compliance with the License.\n"
            " *  You may obtain a copy of the License at\n"
            " *\n"
            " *      http://www.apache.org/licenses/LICENSE-2.0\n"
            " *\n"
            " *  Unless required by applicable law or agreed to in writing, software\n"
            " *  distributed under the License is distributed on an \"AS IS\" BASIS,\n"
            " *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.\n"
            " *  See the License for the specific language governing permissions and\n"
            " *  limitations under the License.\n"
            " */\n"
            "\n"
            "/**\n"
            " *  @file serialization.c\n"
            " *\n"
            " *  @brief write data to and read data from buffers in an explicit byte-order.\n"
            " */\n"
            "\n"
            "#include \"serialization.h\"\n"
            "#include \"serialization_endianness.h\"\n"
            "\n"
            "#include <string.h>\n"
            "\n"
            );

    fprintf(file,
            "#define %s(src, size, len) \\\n"
            "{ \\\n"
            "    memcpy((void*)dst, (const void *)src, size * len); \\\n"
            "    return size * len; \\\n"
            "}\n"
            "\n",
            doc_macro[0]
            );

    fprintf(file,
            "#define %s(func, src, type, size) \\\n"
            "{ \\\n"
            "    type tmp = 0; \\\n"
            "    memcpy((void*)&tmp, (const void *)src, size); \\\n"
            "    tmp = func(tmp); \\\n"
            "    memcpy((void*)dst, (const void *)&tmp, size); \\\n"
            "    return size; \\\n"
            "}\n"
            "\n",
            doc_macro[1]
            );

    fprintf(file,
            "#define %s(func, src, type, size, len) \\\n"
            "{ \\\n"
            "    type b = 0; \\\n"
            "    const type *s = (const type *)src; \\\n"
            "    const type *e = s + len; \\\n"
            "    type *d = (type*)dst; \\\n"
            "    for (; s < e; ++s, ++d) \\\n"
            "    { \\\n"
            "        memcpy((void*)&b, (const void *)s, size); \\\n"
            "        b = func(b); \\\n"
            "        memcpy((void*)d, (const void *)&b, size); \\\n"
            "    } \\\n"
            "    return size * len; \\\n"
            "}\n"
            "\n",
            doc_macro[2]
            );

    for (i_op = 0; i_op < 2; ++i_op)
        for (i_endian = 0; i_endian < 3; ++i_endian)
            for (i_len = 0; i_len < 2; ++i_len)
            {
                if (i_op == 1 && i_len == 0)
                    continue;
                fprintf(file, "%s", "\n");
                for (i_type = 0; i_type < 10; ++i_type)
                {
                    fprintf(file,
                            "u64 fsl_%s_%s_%s%s(%s%s, %s%s%s) ",

                            /* signature */
                            doc_op[i_op],
                            doc_endian[i_endian],
                            doc_len[i_len],
                            doc_type[0][i_type],

                            /* param 1 */
                            doc_type2[i_len][i_op][0][i_type],
                            doc_buf[i_len][i_op][0],

                            /* param 2 */
                            doc_type2[i_len][i_op][1][i_type],
                            doc_buf[i_len][i_op][1],

                            /* param 3 */
                            i_len ? ", u64 len" : "");

                    switch (doc_macro_index[i_op][i_len][i_endian])
                    {
                        case 0:
                            fprintf(file,
                                    "%s(%s, %u, %s)\n",
                                    doc_macro[doc_macro_index[i_op][i_len][i_endian]],
                                    doc_src_type[i_len],
                                    doc_data_size[doc_type_index[i_type]],
                                    i_len ? "len" : "1");
                            break;

                        case 1:
                            fprintf(file,
                                    "%s(fsl_%s, %s, %s, %u)\n",
                                    doc_macro[doc_macro_index[i_op][i_len][i_endian]],
                                    doc_bswap[i_op][i_endian][doc_type_index[i_type]],
                                    doc_src_type[i_len],
                                    doc_type[1][i_type],
                                    doc_data_size[doc_type_index[i_type]]);
                            break;

                        case 2:
                            fprintf(file,
                                    "%s(fsl_%s, %s, %s, %u, %s)\n",
                                    doc_macro[doc_macro_index[i_op][i_len][i_endian]],
                                    doc_bswap[i_op][i_endian][doc_type_index[i_type]],
                                    doc_src_type[i_len],
                                    doc_type[1][i_type],
                                    doc_data_size[doc_type_index[i_type]],
                                    i_len ? "len" : "1");
                            break;
                    }
                }
            }

    fclose(file);
}
