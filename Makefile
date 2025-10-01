build/main: build/xdg-shell-protocol.o build/w_connection.o build/main.o build/w_layer_shell.o build/w_pointer.o build/w_surface.o build/w_buffer.o build/w_keyboard.o build/w_desktop_shell.o
	cc -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer -lwayland-client -lm -lxkbcommon -o build/main build/xdg-shell-protocol.o build/w_connection.o build/main.o build/w_layer_shell.o build/w_pointer.o build/w_surface.o build/w_buffer.o build/w_keyboard.o build/w_desktop_shell.o
build/xdg-shell-protocol.o: build/xdg-shell-protocol.c
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer  -I. -Iutil -Ibuild -o build/xdg-shell-protocol.o build/xdg-shell-protocol.c
build/w_connection.o: src/w_connection.c src/w_connection.h util/list.h \
 util/alloc.h util/ints.h util/macros.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer  -I. -Iutil -Ibuild -o build/w_connection.o src/w_connection.c
build/main.o: src/main.c util/llog.h src/w_connection.h util/list.h \
 src/w_desktop_shell.h build/xdg-shell-protocol.h src/w_surface.h \
 util/ints.h src/w_buffer.h src/w_keyboard.h src/w_pointer.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer  -I. -Iutil -Ibuild -o build/main.o src/main.c
build/w_layer_shell.o: src/w_layer_shell.c
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer  -I. -Iutil -Ibuild -o build/w_layer_shell.o src/w_layer_shell.c
build/w_pointer.o: src/w_pointer.c src/w_pointer.h util/ints.h \
 src/w_connection.h util/list.h src/w_surface.h src/w_buffer.h \
 util/alloc.h util/macros.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer  -I. -Iutil -Ibuild -o build/w_pointer.o src/w_pointer.c
build/w_surface.o: src/w_surface.c src/w_surface.h util/ints.h \
 src/w_buffer.h util/list.h src/w_connection.h util/alloc.h util/macros.h \
 util/time_util.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer  -I. -Iutil -Ibuild -o build/w_surface.o src/w_surface.c
build/w_buffer.o: src/w_buffer.c src/w_buffer.h util/ints.h util/list.h \
 src/w_connection.h util/alloc.h util/macros.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer  -I. -Iutil -Ibuild -o build/w_buffer.o src/w_buffer.c
build/w_keyboard.o: src/w_keyboard.c src/w_keyboard.h util/ints.h \
 src/w_connection.h util/list.h src/w_surface.h src/w_buffer.h \
 util/alloc.h util/macros.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer  -I. -Iutil -Ibuild -o build/w_keyboard.o src/w_keyboard.c
build/w_desktop_shell.o: src/w_desktop_shell.c src/w_desktop_shell.h \
 build/xdg-shell-protocol.h src/w_connection.h util/list.h \
 src/w_surface.h util/ints.h src/w_buffer.h util/alloc.h util/macros.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer  -I. -Iutil -Ibuild -o build/w_desktop_shell.o src/w_desktop_shell.c
