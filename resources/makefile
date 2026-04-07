RES_EXT := png obj glsl pack
RES := $(foreach ext,$(RES_EXT),$(wildcard *.$(ext)))

TOOL := ../bin/tool.exe

all: clean
	@for f in $(RES); do \
		./$(TOOL) $$f; \
	done

clean:
	rm -rf *.ted