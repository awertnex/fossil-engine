-include Makefile.prefix

OUT0 = lib$(FSL_NAME).so
OUT1 = lib$(FSL_NAME).so.$(FSL_ENGINE_VERSION_MAJOR)
OUT2 = lib$(FSL_NAME).so.$(FSL_ENGINE_VERSION_MAJOR).$(FSL_ENGINE_VERSION_MINOR).$(FSL_ENGINE_VERSION_PATCH)
DEPLOYMENT = $(FSL_NAME)-engine-$(FSL_ENGINE_VERSION)-$(PLATFORM_FULL)

SRC = external/glad/gl.c \
	  assets/assets.c \
	  assets/model.c \
	  assets/mesh/mesh.c \
	  assets/mesh/mesh_loader_fmesh.c \
	  assets/mesh/mesh_loader_gltf.c \
	  assets/mesh/mesh_loader_obj.c \
	  engine/engine.c \
	  engine/engine_assets.c \
	  engine/engine_deps_implementation.c \
	  file_io/file_io.c \
	  file_io/file_io_$(PLATFORM).c \
	  input/input.c \
	  input/input_key_codes.c \
	  logger/logger.c \
	  math/math.c \
	  math/perlin_noise.c \
	  memory/memory.c \
	  memory/memory_$(PLATFORM).c \
	  physics/collision.c \
	  physics/physics.c \
	  process/process_$(PLATFORM).c \
	  serialization/serialization.c \
	  shaders/shaders.c \
	  shaders/shader_pre_processor.c \
	  string/string.c \
	  time/time.c \
	  ui/ui.c \
	  ui/ui_element.c \
	  ui/ui_event.c \
	  plugins/fsl_native/big_num_separator/big_num_separator.c \
	  plugins/fsl_native/torus_noise/torus_noise.c \
	  plugins/fsl_native/torus_noise/torus_sample.c

OBJ = $(patsubst %.c,$(DIR_OBJ_BUILD)/%.o,$(SRC))

.PHONY: all link release examples package archive-$(PLATFORM) clean

all: link package notify examples

$(DIR_OBJ_BUILD)/%.o: $(DIR_SRC)/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(FSL_CFLAGS) -MF $(@:.o=.d) -c $< -o $@

-include $(OBJ:.o=.d)

link: $(OBJ)
	$(CC) $(LDFLAGS) $(FSL_LDFLAGS) $^ -o $(FSL_DIR_OUT)/$(OUT2) $(LDLIBS)

release: link package archive-$(PLATFORM) notify examples

package: link
	@ln -sf $(OUT2) $(FSL_DIR_OUT)/$(OUT1)
	@ln -sf $(OUT1) $(FSL_DIR_OUT)/$(OUT0)
	@mkdir -p \
		$(FSL_NAME)/deps/$(FSL_NAME)/assets/mesh/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/common/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/debug/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/engine/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/file_io/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/input/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/external/glad/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/logger/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/math/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/memory/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/physics/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/process/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/serialization/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/shaders/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/string/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/time/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/ui/ \
		$(FSL_NAME)/$(FSL_NAME)/$(FSL_NAME)/logs/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/plugins/fsl_native/big_num_separator/ \
		$(FSL_NAME)/deps/$(FSL_NAME)/plugins/fsl_native/torus_noise/ \
		$(FSL_NAME)/$(FSL_DIR_OUT)/
	@cp -p 	README.md								$(FSL_NAME)/
	@cp -p 	LICENSE version.txt						$(FSL_NAME)/deps/$(FSL_NAME)/
	@cp -p 	LICENSE version.txt						$(FSL_NAME)/$(FSL_NAME)/$(FSL_NAME)/
	@cp -pr assets/									$(FSL_NAME)/$(FSL_NAME)/$(FSL_NAME)/
	@cp -pr $(FSL_DIR_OUT)/*						$(FSL_NAME)/$(FSL_DIR_OUT)/
	@cp -pr $(FSL_DIR_OUT)/*						$(FSL_NAME)/$(FSL_NAME)/
	@cp -pr $(DIR_SRC)/common/						$(FSL_NAME)/deps/$(FSL_NAME)/
	@cp -pr $(DIR_SRC)/debug/						$(FSL_NAME)/deps/$(FSL_NAME)/
	@cp -pr $(DIR_SRC)/external/buildtool/			$(FSL_NAME)/deps/$(FSL_NAME)/external/
	@cp -p	$(DIR_SRC)/external/glfw3.h				$(FSL_NAME)/deps/$(FSL_NAME)/external/
	@cp -p	$(DIR_SRC)/external/glad/gl.h			$(FSL_NAME)/deps/$(FSL_NAME)/external/glad/
	@cp -p	$(DIR_SRC)/external/glad/khrplatform.h	$(FSL_NAME)/deps/$(FSL_NAME)/external/glad/
	@cp -p	$(DIR_SRC)/assets/asset_types.h			$(FSL_NAME)/deps/$(FSL_NAME)/assets/
	@cp -p	$(DIR_SRC)/assets/assets.h				$(FSL_NAME)/deps/$(FSL_NAME)/assets/
	@cp -p	$(DIR_SRC)/assets/mesh/mesh.h			$(FSL_NAME)/deps/$(FSL_NAME)/assets/mesh/
	@cp -p	$(DIR_SRC)/engine/engine.h				$(FSL_NAME)/deps/$(FSL_NAME)/engine/
	@cp -p	$(DIR_SRC)/engine/engine_assets.h		$(FSL_NAME)/deps/$(FSL_NAME)/engine/
	@cp -p	$(DIR_SRC)/file_io/file_io.h			$(FSL_NAME)/deps/$(FSL_NAME)/file_io/
	@cp -p	$(DIR_SRC)/input/input.h				$(FSL_NAME)/deps/$(FSL_NAME)/input/
	@cp -p	$(DIR_SRC)/input/input_key_codes.h		$(FSL_NAME)/deps/$(FSL_NAME)/input/
	@cp -p	$(DIR_SRC)/logger/logger.h				$(FSL_NAME)/deps/$(FSL_NAME)/logger/
	@cp -p \
		$(DIR_SRC)/math/math.h \
		$(DIR_SRC)/math/matrix.h \
		$(DIR_SRC)/math/noise.h \
		$(DIR_SRC)/math/trigonometry.h \
		$(DIR_SRC)/math/vector.h \
		$(FSL_NAME)/deps/$(FSL_NAME)/math/
	@cp -p	$(DIR_SRC)/memory/memory.h				$(FSL_NAME)/deps/$(FSL_NAME)/memory/
	@cp -p	$(DIR_SRC)/memory/memory_types.h		$(FSL_NAME)/deps/$(FSL_NAME)/memory/
	@cp -p	$(DIR_SRC)/physics/collision.h			$(FSL_NAME)/deps/$(FSL_NAME)/physics/
	@cp -p	$(DIR_SRC)/physics/transform.h			$(FSL_NAME)/deps/$(FSL_NAME)/physics/
	@cp -p	$(DIR_SRC)/physics/physics_types.h		$(FSL_NAME)/deps/$(FSL_NAME)/physics/
	@cp -p	$(DIR_SRC)/process/process.h			$(FSL_NAME)/deps/$(FSL_NAME)/process/
	@cp -p	$(DIR_SRC)/serialization/serialization.h	$(FSL_NAME)/deps/$(FSL_NAME)/serialization/
	@cp -p	$(DIR_SRC)/serialization/serialization_endianness.h	$(FSL_NAME)/deps/$(FSL_NAME)/serialization/
	@cp -p	$(DIR_SRC)/shaders/shader_types.h		$(FSL_NAME)/deps/$(FSL_NAME)/shaders/
	@cp -p	$(DIR_SRC)/shaders/shaders.h			$(FSL_NAME)/deps/$(FSL_NAME)/shaders/
	@cp -p	$(DIR_SRC)/string/string.h				$(FSL_NAME)/deps/$(FSL_NAME)/string/
	@cp -p	$(DIR_SRC)/time/time.h					$(FSL_NAME)/deps/$(FSL_NAME)/time/
	@cp -p \
		$(DIR_SRC)/ui/ui.h \
		$(DIR_SRC)/ui/ui_config.h \
		$(DIR_SRC)/ui/ui_element.h \
		$(DIR_SRC)/ui/ui_event.h \
		$(DIR_SRC)/ui/ui_types.h \
		$(FSL_NAME)/deps/$(FSL_NAME)/ui/
	@cp -p	$(DIR_SRC)/buildtool_config.h			$(FSL_NAME)/deps/$(FSL_NAME)/
	@cp -p	$(DIR_SRC)/fossil_engine.h				$(FSL_NAME)/deps/$(FSL_NAME)/
	@cp -p	$(DIR_SRC)/plugins/fsl_native/big_num_separator/big_num_separator.h \
		$(FSL_NAME)/deps/$(FSL_NAME)/plugins/fsl_native/big_num_separator/
	@cp -p 	$(DIR_SRC)/plugins/fsl_native/torus_noise/torus_noise.h \
		$(FSL_NAME)/deps/$(FSL_NAME)/plugins/fsl_native/torus_noise/
	@cp -p 	$(DIR_SRC)/plugins/fsl_native/torus_noise/torus_sample.h \
		$(FSL_NAME)/deps/$(FSL_NAME)/plugins/fsl_native/torus_noise/

archive-windows: package
	@cp -pr $(FSL_NAME) $(DEPLOYMENT)

archive-linux: package
	@cp -pr $(FSL_NAME) $(DEPLOYMENT)
	@tar -cf - $(DEPLOYMENT).tar $(DEPLOYMENT) | gzip -c > $(DEPLOYMENT).tar.gz
	@zip -ry $(DEPLOYMENT).zip $(DEPLOYMENT)

notify: package
	@echo Fossil Engine $(BUILD_TYPE) Build: $(FSL_ENGINE_VERSION) - $(PLATFORM_FULL) - $(shell date +"%F %a %T")

examples: notify
	$(MAKE) -C examples/

clean:
	rm -rf $(DIR_OBJ) $(FSL_DIR_OUT)/$(OUT0)* $(FSL_NAME) $(DEPLOYMENT)*
	$(MAKE) -C examples clean
