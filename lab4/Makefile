all: linked dynamic

lib%.dylib: lib%.c
	$(CC) -dynamiclib -install_name @loader_path/$@ $< -o $@

linked: linked.c lib1.dylib
	$(CC) linked.c lib1.dylib -o $@

dynamic: dynamic.c lib1.dylib lib2.dylib
	$(CC) dynamic.c -o $@

clean:
	rm -f linked dynamic lib1.dylib lib2.dylib

.PHONY: clean
