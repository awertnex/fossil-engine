EXAMPLES = game_hhc \
		   text_rendering \
		   composable_ui \
		   sdf_font

.PHONY: all build-game-hhc build-text-rendering build-composable-ui build-sdf-font clean

all: build-game-hhc build-text-rendering build-composable-ui build-sdf-font

build-game-hhc:
	$(MAKE) -C game_hhc

build-text-rendering:
	$(MAKE) -C text_rendering

build-composable-ui:
	$(MAKE) -C composable_ui

build-sdf-font:
	$(MAKE) -C sdf_font

clean:
	for dir in */; do \
		rm -rf "$$dir"/out/ "$$dir"/obj/; \
	done
