build/main: build/xdg-shell-protocol.o build/w_connection.o build/main.o build/w_layer_shell.o build/w_pointer.o build/w_surface.o build/w_buffer.o build/w_keyboard.o build/w_desktop_shell.o
	cc -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer -DLOG_LEVEL=LOG_DEBUG -lwayland-client -lm -lxkbcommon -o build/main build/xdg-shell-protocol.o build/w_connection.o build/main.o build/w_layer_shell.o build/w_pointer.o build/w_surface.o build/w_buffer.o build/w_keyboard.o build/w_desktop_shell.o
build/xdg-shell-protocol.o: build/xdg-shell-protocol.c
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer -DLOG_LEVEL=LOG_DEBUG  -Iinclude -Iutil -Ibuild -o build/xdg-shell-protocol.o build/xdg-shell-protocol.c
build/w_connection.o: src/w_connection.c include/w_connection.h \
 util/list.h util/alloc.h util/ints.h util/macros.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer -DLOG_LEVEL=LOG_DEBUG  -Iinclude -Iutil -Ibuild -o build/w_connection.o src/w_connection.c
build/main.o: src/main.c util/llog.h util/macros.h include/w_connection.h \
 util/list.h include/w_desktop_shell.h build/xdg-shell-protocol.h \
 include/w_connection.h include/w_surface.h util/ints.h \
 include/w_buffer.h include/w_keyboard.h include/w_pointer.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer -DLOG_LEVEL=LOG_DEBUG  -Iinclude -Iutil -Ibuild -o build/main.o src/main.c
build/w_layer_shell.o: src/w_layer_shell.c
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer -DLOG_LEVEL=LOG_DEBUG  -Iinclude -Iutil -Ibuild -o build/w_layer_shell.o src/w_layer_shell.c
build/w_pointer.o: src/w_pointer.c include/w_pointer.h util/ints.h \
 include/w_connection.h util/list.h include/w_surface.h \
 include/w_buffer.h util/alloc.h util/macros.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer -DLOG_LEVEL=LOG_DEBUG  -Iinclude -Iutil -Ibuild -o build/w_pointer.o src/w_pointer.c
build/w_surface.o: src/w_surface.c include/w_surface.h util/ints.h \
 include/w_buffer.h util/list.h include/w_connection.h util/alloc.h \
 util/macros.h util/time_util.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer -DLOG_LEVEL=LOG_DEBUG  -Iinclude -Iutil -Ibuild -o build/w_surface.o src/w_surface.c
build/w_buffer.o: src/w_buffer.c include/w_buffer.h util/ints.h \
 util/list.h include/w_connection.h util/alloc.h util/macros.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer -DLOG_LEVEL=LOG_DEBUG  -Iinclude -Iutil -Ibuild -o build/w_buffer.o src/w_buffer.c
build/w_keyboard.o: src/w_keyboard.c include/w_keyboard.h util/ints.h \
 include/w_connection.h util/list.h include/w_surface.h \
 include/w_buffer.h util/alloc.h util/llog.h util/macros.h \
 include/w_connection.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer -DLOG_LEVEL=LOG_DEBUG  -Iinclude -Iutil -Ibuild -o build/w_keyboard.o src/w_keyboard.c
build/w_desktop_shell.o: src/w_desktop_shell.c include/w_desktop_shell.h \
 build/xdg-shell-protocol.h include/w_connection.h util/list.h \
 include/w_surface.h util/ints.h include/w_buffer.h util/alloc.h \
 util/macros.h
	cc -c -g -O0 -Wall -Wextra -Wpedantic -Wnull-dereference -fsanitize=address,undefined -fno-omit-frame-pointer -DLOG_LEVEL=LOG_DEBUG  -Iinclude -Iutil -Ibuild -o build/w_desktop_shell.o src/w_desktop_shell.c
