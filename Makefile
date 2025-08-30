SOURCE := $(wildcard src/*.c)
OBJECT := $(SOURCE:src/%.c=out/%.o)

.PHONY: out edger clean
	
out:
	mkdir -p out
	
out/%.o: src/%.c | out
	gcc -O3 -march=haswell -Wall -Wextra -Isrc/ -c -o $@ $<
	
edger: ${OBJECT} | out
	gcc -o out/edger ${OBJECT}

clean:
	rm -rf out