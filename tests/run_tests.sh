#!/usr/bin/env bash
set -e

LIBS_DIR="../libs"
TESTS_DIR="."
CC="gcc"
CFLAGS="-Wall -Wextra -Wno-unused-variable -Wno-unused-function"

PASS=0
FAIL=0

run_test() {
    local name=$1
    local src=$2
    local libs=$3
    local bin="/tmp/ilc_test_${name}"

    local includes=""
    for lib in $libs; do
        includes="$includes -I${LIBS_DIR}/${lib}"
    done

    echo "===== $name ====="
    if $CC $CFLAGS $includes -o "$bin" "$src" -lm 2>&1; then
        if "$bin"; then
            echo "----- $name: PASS -----"
            PASS=$((PASS + 1))
        else
            echo "----- $name: FAIL -----"
            FAIL=$((FAIL + 1))
        fi
    else
        echo "----- $name: COMPILE ERROR -----"
        FAIL=$((FAIL + 1))
    fi
    echo ""
}

run_test "ilcArray"  "${TESTS_DIR}/test_ilcArray.c"  "ilcTest ilcTypes ilcArray"
run_test "ilcString" "${TESTS_DIR}/test_ilcString.c" "ilcTest ilcTypes ilcString"
run_test "ilcArena"  "${TESTS_DIR}/test_ilcArena.c"  "ilcTest ilcTypes ilcArena"
run_test "ilcMath"   "${TESTS_DIR}/test_ilcMath.c"   "ilcTest ilcTypes ilcMath"
run_test "ilcDir"    "${TESTS_DIR}/test_ilcDir.c"    "ilcTest ilcTypes ilcDir"
run_test "ilcFile"   "${TESTS_DIR}/test_ilcFile.c"   "ilcTest ilcTypes ilcFile"
run_test "ilcToml"   "${TESTS_DIR}/test_ilcToml.c"   "ilcTest ilcTypes ilcToml"
run_test "ilcTypes"  "${TESTS_DIR}/test_ilcTypes.c"  "ilcTest ilcTypes"
run_test "ilcStack"  "${TESTS_DIR}/test_ilcStack.c"  "ilcTest ilcTypes ilcStack"
run_test "ilcQueue"  "${TESTS_DIR}/test_ilcQueue.c"  "ilcTest ilcTypes ilcQueue"
run_test "ilcList"   "${TESTS_DIR}/test_ilcList.c"   "ilcTest ilcTypes ilcList"
run_test "ilcTerminalInput" "${TESTS_DIR}/test_ilcTerminalInput.c" "ilcTest ilcTerminalInput"

echo "=============================="
echo "Total: $((PASS + FAIL)) | Pass: $PASS | Fail: $FAIL"
echo "=============================="

exit $((FAIL > 0 ? 1 : 0))
