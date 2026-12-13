# Builds the Hyprland plugin against the Hyprland that pkg-config finds (Omarchy: /usr).
# BUILD_DIR keeps the .so out of the plugin folder (the shell rescans it on save).
# --no-gnu-unique lets Hyprland unload and reload the plugin.
BUILD_DIR ?= .
SO        := $(BUILD_DIR)/blotter-fx.so
CXX       ?= g++
CXXFLAGS  ?= -O2
override CXXFLAGS += -shared -fPIC -std=c++2b -Wno-c++11-narrowing -fno-gnu-unique -DWLR_USE_UNSTABLE
INCLUDES  := $(shell pkg-config --cflags pixman-1 libdrm hyprland libinput libudev wayland-server xkbcommon cairo)
SRC := $(wildcard src/*.cpp)
HDR := $(wildcard src/*.hpp)

all: $(SO)

$(SO): $(SRC) $(HDR) Makefile
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SRC) -o $@.tmp && mv -f $@.tmp $@

clean:
	rm -f $(SO)

.PHONY: all clean
