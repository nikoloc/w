from aods import (
    Context,
    BuildType,
    run,
    pkgconfig_get_variable,
    assert_installed,
    default_flags,
)

import sys

build_type = BuildType.RELEASE if "--release" in sys.argv else BuildType.DEBUG


ctx = Context.default("main")

ctx.add_include(
    [
        "../include",
        "../util",
        "../build",
    ]
)

ctx.add_dependency("xkbcommon")

ctx.add_source(
    [
        "main.c",
    ]
)

ctx.add_flag(default_flags(build_type))

# link to the lib so
ctx.add_flag("-L../build -lw")

ctx.build()
