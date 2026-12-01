.PHONY: clean

sonic-x11: sonic-x11.c
	gcc $^ -lX11 -lXi -g -o $@

clean:
	rm sonic-x11
