#! /bin/bash

set -xe

mkdir -p /usr/local/include/w
cp include/*.h /usr/local/include/w/
cp build/*_protocol.h /usr/local/include/w/
cp util/*.h /usr/local/include/w/

install -Dm755 build/libw.so /usr/local/lib/libw.so
