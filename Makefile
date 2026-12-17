.PHONY: all build assembler stack clean

BUILD_DIR := $(CURDIR)/build

all: build

build: assembler stack
	mkdir -p "$(BUILD_DIR)"
	mv "$(CURDIR)/assembler/assembler" "$(BUILD_DIR)/"
	mv "$(CURDIR)/stack/stack-vm" "$(BUILD_DIR)/"

assembler:
	$(MAKE) -C ./assembler

stack:
	$(MAKE) -C ./stack

clean:
	rm -rf "$(BUILD_DIR)"
	$(MAKE) -C ./assembler clean
	$(MAKE) -C ./stack clean
