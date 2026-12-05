bin/main: src/main.c
	clang $< \
		-L lib/ -l minifb \
		-framework AppKit \
		-framework CoreGraphics \
		-framework CoreFoundation \
		-framework Carbon \
		-framework Metal \
		-framework MetalKit \
	   	-o $@ -Wall -I minifb/include -lstdc++

run: bin/main
	./$<

.PHONY: run
