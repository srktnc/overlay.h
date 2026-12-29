CFLAGS += -std=c99 -Wall -Wextra -pedantic
.PHONY: demo test clean
demo: orbit
	./orbit
orbit: examples/demo.c overlay.h
	$(CC) $(CFLAGS) $< $$(pkg-config --cflags --libs sdl3) -lm -o $@
test:
	$(CC) $(CFLAGS) tests/check.c -o check-c
	./check-c
	$(CXX) -std=c++11 -Wall -Wextra -pedantic -x c++ tests/check.c -o check-cpp
	./check-cpp
clean:
	rm -f orbit check-c check-cpp preview.bmp
