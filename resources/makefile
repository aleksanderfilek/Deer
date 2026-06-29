RES_EXT := png obj glsl pack ttf anim
RES := $(foreach ext,$(RES_EXT),$(wildcard *.$(ext)))

TOOL := ../bin/packer.exe

all: clean
	@for f in $(RES); do \
		./$(TOOL) $$f; \
	done

clean:
	rm -rf *.ted