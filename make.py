from aods import (
    Context,
    BuildType,
    run,
    default_flags,
)

import sys
import os


def wayland_init_client_protocols(dest: str):
    protocol_files = ["protocols/" + f for f in os.listdir("protocols")]
    codes = []

    for file in protocol_files:
        name = file.split("/")[-1]
        name = name.replace("-", "_")

        header = dest + "/" + name.replace(".xml", "_protocol.h")
        code = dest + "/" + name.replace(".xml", "_protocol.c")

        result = run(["wayland-scanner", "client-header", file, header])
        if result.returncode != 0:
            raise Exception(f"wayland protocol initialization failed for `{file}`!")

        result = run(["wayland-scanner", "private-code", file, code])
        if result.returncode != 0:
            raise Exception(f"wayland protocol initialization failed for `{file}`!")

        codes.append(code)

    return codes


build_type = BuildType.RELEASE if "--release" in sys.argv else BuildType.DEBUG

ctx = Context.default("libw.so")

ctx.add_source(wayland_init_client_protocols(ctx.build_dir))
ctx.add_source(["src/" + f for f in os.listdir("src") if f.endswith(".c")])

ctx.add_dependency(
    [
        "wayland-client",
        "xkbcommon",
    ]
)

ctx.add_include(
    [
        "include",
        "util",
        ctx.build_dir,
    ]
)

ctx.add_flag(default_flags(build_type))

ctx.build()
