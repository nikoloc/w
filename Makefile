.PHONY: clean
build/libw.so: build/pointer_warp_v1_protocol.o build/pointer_constraints_unstable_v1_protocol.o build/ext_session_lock_v1_protocol.o build/relative_pointer_unstable_v1_protocol.o build/cursor_shape_v1_protocol.o build/linux_dmabuf_v1_protocol.o build/xdg_shell_protocol.o build/tablet_v2_protocol.o build/w_connection.o build/w_layer_shell.o build/w_pointer.o build/w_surface.o build/w_buffer.o build/w_output.o build/w_keyboard.o build/w_desktop_shell.o
	cc -shared -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -lwayland-client -lm -lxkbcommon -o build/libw.so build/pointer_warp_v1_protocol.o build/pointer_constraints_unstable_v1_protocol.o build/ext_session_lock_v1_protocol.o build/relative_pointer_unstable_v1_protocol.o build/cursor_shape_v1_protocol.o build/linux_dmabuf_v1_protocol.o build/xdg_shell_protocol.o build/tablet_v2_protocol.o build/w_connection.o build/w_layer_shell.o build/w_pointer.o build/w_surface.o build/w_buffer.o build/w_output.o build/w_keyboard.o build/w_desktop_shell.o
build/pointer_warp_v1_protocol.o: build/pointer_warp_v1_protocol.c
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/pointer_warp_v1_protocol.o build/pointer_warp_v1_protocol.c
build/pointer_constraints_unstable_v1_protocol.o: \
 build/pointer_constraints_unstable_v1_protocol.c
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/pointer_constraints_unstable_v1_protocol.o build/pointer_constraints_unstable_v1_protocol.c
build/ext_session_lock_v1_protocol.o: \
 build/ext_session_lock_v1_protocol.c
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/ext_session_lock_v1_protocol.o build/ext_session_lock_v1_protocol.c
build/relative_pointer_unstable_v1_protocol.o: \
 build/relative_pointer_unstable_v1_protocol.c
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/relative_pointer_unstable_v1_protocol.o build/relative_pointer_unstable_v1_protocol.c
build/cursor_shape_v1_protocol.o: build/cursor_shape_v1_protocol.c
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/cursor_shape_v1_protocol.o build/cursor_shape_v1_protocol.c
build/linux_dmabuf_v1_protocol.o: build/linux_dmabuf_v1_protocol.c
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/linux_dmabuf_v1_protocol.o build/linux_dmabuf_v1_protocol.c
build/xdg_shell_protocol.o: build/xdg_shell_protocol.c
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/xdg_shell_protocol.o build/xdg_shell_protocol.c
build/tablet_v2_protocol.o: build/tablet_v2_protocol.c
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/tablet_v2_protocol.o build/tablet_v2_protocol.c
build/w_connection.o: src/w_connection.c include/w_connection.h \
 build/cursor_shape_v1_protocol.h \
 build/pointer_constraints_unstable_v1_protocol.h \
 build/relative_pointer_unstable_v1_protocol.h util/macros.h \
 include/w_output.h include/w_connection.h
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/w_connection.o src/w_connection.c
build/w_layer_shell.o: src/w_layer_shell.c
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/w_layer_shell.o src/w_layer_shell.c
build/w_pointer.o: src/w_pointer.c include/w_pointer.h \
 build/cursor_shape_v1_protocol.h \
 build/pointer_constraints_unstable_v1_protocol.h \
 build/relative_pointer_unstable_v1_protocol.h include/w_connection.h \
 include/w_surface.h include/w_buffer.h util/macros.h
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/w_pointer.o src/w_pointer.c
build/w_surface.o: src/w_surface.c include/w_surface.h include/w_buffer.h \
 include/w_connection.h build/cursor_shape_v1_protocol.h \
 build/pointer_constraints_unstable_v1_protocol.h \
 build/relative_pointer_unstable_v1_protocol.h util/macros.h \
 util/time_util.h
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/w_surface.o src/w_surface.c
build/w_buffer.o: src/w_buffer.c include/w_buffer.h \
 include/w_connection.h build/cursor_shape_v1_protocol.h \
 build/pointer_constraints_unstable_v1_protocol.h \
 build/relative_pointer_unstable_v1_protocol.h util/macros.h \
 include/w_connection.h
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/w_buffer.o src/w_buffer.c
build/w_output.o: src/w_output.c include/w_output.h \
 include/w_connection.h build/cursor_shape_v1_protocol.h \
 build/pointer_constraints_unstable_v1_protocol.h \
 build/relative_pointer_unstable_v1_protocol.h util/macros.h
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/w_output.o src/w_output.c
build/w_keyboard.o: src/w_keyboard.c include/w_keyboard.h \
 include/w_connection.h build/cursor_shape_v1_protocol.h \
 build/pointer_constraints_unstable_v1_protocol.h \
 build/relative_pointer_unstable_v1_protocol.h include/w_surface.h \
 include/w_buffer.h util/macros.h include/w_connection.h
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/w_keyboard.o src/w_keyboard.c
build/w_desktop_shell.o: src/w_desktop_shell.c include/w_desktop_shell.h \
 include/w_connection.h build/cursor_shape_v1_protocol.h \
 build/pointer_constraints_unstable_v1_protocol.h \
 build/relative_pointer_unstable_v1_protocol.h include/w_surface.h \
 include/w_buffer.h build/xdg_shell_protocol.h util/macros.h
	cc -c -O2 -march=native -flto -Wall -Wextra -Wpedantic -fstack-protector-strong -D_FORTIFY_SOURCE=2 -Wformat -Wformat-security -fPIC -Iinclude -Iutil -Ibuild -o build/w_desktop_shell.o src/w_desktop_shell.c
clean: build Makefile
	rm -rf build Makefile