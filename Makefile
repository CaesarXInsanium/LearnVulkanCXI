BUILD_DIR=build
BIN=$(BUILD_DIR)/vk


all: $(BUILD_DIR)
	meson compile --verbose -C $(BUILD_DIR)

$(BUILD_DIR):
	meson setup $(BUILD_DIR)

run: all
	./$(BIN)	

debug: all
	gdb $(BIN)

clean:
	rm -rf $(BUILD_DIR)

tags: src/main.c
	fd --extension c --extension h . src | ctags -
