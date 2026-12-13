EXAMPLES = game_hhc \
		   text_rendering \
		   composable_ui

.PHONY: all build-game-hhc build-text-rendering build-composable-ui build-simple-graph clean

all: build-game-hhc build-text-rendering build-composable-ui build-simple-graph

build-game-hhc:
	$(MAKE) -C game_hhc

build-text-rendering:
	$(MAKE) -C text_rendering

build-composable-ui:
	$(MAKE) -C composable_ui

build-simple-graph:
	$(MAKE) -C simple_graph

clean:
	for dir in */; do \
		rm -rf "$$dir"/out/ "$$dir"/obj/; \
	done
