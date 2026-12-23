#!/bin/bash
set -e

BUILD_DIR="$(dirname "$0")/../build/tests"

"$BUILD_DIR"/circular_buffer_test
"$BUILD_DIR"/lib_test
