#!/usr/bin/bash

set -ex

cmake --build build
./build/program
