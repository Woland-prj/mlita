#!/usr/bin/env bash

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(cd "${SCRIPT_DIR}" && pwd)"
BUILD_DIR="${PROJECT_ROOT}/build"
BIN="${BUILD_DIR}/lab2"
TEST_DIR="${SCRIPT_DIR}/tests"

PASS=0
FAIL=0

GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
NC='\033[0m'

cleanup() {
    rm -rf "${TEST_DIR}"
}
trap cleanup EXIT

setup_tests() {
    mkdir -p "${TEST_DIR}/input" "${TEST_DIR}/expected" "${TEST_DIR}/output"

    # 1. Уже свободно
    cat > "${TEST_DIR}/input/test1.txt" <<'EOF'
4 4
#...
....
....
....
EOF
    echo "60" > "${TEST_DIR}/expected/test1.txt"

    # 2. Один стул
    cat > "${TEST_DIR}/input/test2.txt" <<'EOF'
3 3
#@.
...
...
EOF
    echo "61" > "${TEST_DIR}/expected/test2.txt"

    # 3. Два стула
    cat > "${TEST_DIR}/input/test3.txt" <<'EOF'
3 3
#@@
...
...
EOF
    echo "62" > "${TEST_DIR}/expected/test3.txt"

    # 4. Три стула
    cat > "${TEST_DIR}/input/test4.txt" <<'EOF'
3 3
#@@
@..
...
EOF
    echo "63" > "${TEST_DIR}/expected/test4.txt"

    # 5. Блокировка *
    cat > "${TEST_DIR}/input/test5.txt" <<'EOF'
2 2
#*
..
EOF
    echo "No" > "${TEST_DIR}/expected/test5.txt"

    # 6. Нет свободных клеток
    cat > "${TEST_DIR}/input/test6.txt" <<'EOF'
3 3
#@@
@@@
@@@
EOF
    echo "No" > "${TEST_DIR}/expected/test6.txt"

    # 7. Обход препятствия
    cat > "${TEST_DIR}/input/test7.txt" <<'EOF'
4 4
#@..
.*..
....
....
EOF
    echo "No" > "${TEST_DIR}/expected/test7.txt"

    # 8. Минимальный размер 2x2 свободно
    cat > "${TEST_DIR}/input/test8.txt" <<'EOF'
2 2
#.
..
EOF
    echo "60" > "${TEST_DIR}/expected/test8.txt"

    # 9. Минимальный 2x2 один стул
    cat > "${TEST_DIR}/input/test9.txt" <<'EOF'
2 2
#@
..
EOF
    echo "No" > "${TEST_DIR}/expected/test9.txt"

    # 10. Пример из условия 1
    cat > "${TEST_DIR}/input/test10.txt" <<'EOF'
4 4
#...
....
@.@.
...@
EOF
    echo "60" > "${TEST_DIR}/expected/test10.txt"

    # 11. Пример из условия 2
    cat > "${TEST_DIR}/input/test11.txt" <<'EOF'
4 3
#.*
.@.
@**
@.@
EOF
    echo "61" > "${TEST_DIR}/expected/test11.txt"

    # 12. Пример из условия 3
    cat > "${TEST_DIR}/input/test12.txt" <<'EOF'
4 2
#.
.@
@*
@@
EOF
    echo "No" > "${TEST_DIR}/expected/test12.txt"

    # 13. 500x500 полностью пустая
    {
        echo "500 500"
        echo -n "#"
        printf '%.0s.' {1..499}
        echo
        for i in {2..500}; do
            printf '%.0s.' {1..500}
            echo
        done
    } > "${TEST_DIR}/input/test13.txt"

    echo "60" > "${TEST_DIR}/expected/test13.txt"

    # 14. Почти всё *
    {
        echo "500 500"
        echo -n "#"
        printf '%.0s*' {1..499}
        echo
        for i in {2..500}; do
            printf '%.0s*' {1..500}
            echo
        done
    } > "${TEST_DIR}/input/test14.txt"

    echo "No" > "${TEST_DIR}/expected/test14.txt"

    # 15. Почти всё стулья
    {
        echo "500 500"
        echo -n "#"
        printf '%.0s@' {1..499}
        echo
        for i in {2..499}; do
            printf '%.0s@' {1..500}
            echo
        done
        printf '%.0s@' {1..499}
        echo "."
    } > "${TEST_DIR}/input/test15.txt"

    echo "No" > "${TEST_DIR}/expected/test15.txt"

    # 16. Один стул далеко
    {
        echo "500 500"
        echo -n "#"
        printf '%.0s.' {1..499}
        echo
        for i in {2..499}; do
            printf '%.0s.' {1..500}
            echo
        done
        printf '%.0s.' {1..499}
        echo "@"
    } > "${TEST_DIR}/input/test16.txt"

    echo "60" > "${TEST_DIR}/expected/test16.txt"

    # 17. Узкий коридор
    {
        echo "500 500"
        echo -n "#"
        printf '%.0s*' {1..499}
        echo
        for i in {2..500}; do
            echo -n "."
            printf '%.0s*' {1..499}
            echo
        done
    } > "${TEST_DIR}/input/test17.txt"

    echo "No" > "${TEST_DIR}/expected/test17.txt"
}

build_project() {
    echo "Building project..."
    if [ ! -f "${BIN}" ]; then
        cmake -S "${PROJECT_ROOT}" -B "${BUILD_DIR}" -G Ninja > /dev/null 2>&1 || {
            echo -e "${RED}CMake failed${NC}"
            exit 1
        }
        cmake --build "${BUILD_DIR}" > /dev/null 2>&1 || {
            echo -e "${RED}Build failed${NC}"
            exit 1
        }
    fi
    [ -f "${BIN}" ] || {
        echo -e "${RED}Binary not found${NC}"
        exit 1
    }
    echo -e "${GREEN}Build successful${NC}"
}

run_test() {
    local name="$1"
    local desc="$2"
    local input="$3"
    local expected="$4"

    local output="${TEST_DIR}/output/${name}.txt"
    mkdir -p "$(dirname "${output}")"

    printf "Test '%s': %s... " "${name}" "${desc}"

    cp "${input}" INPUT.TXT
    "${BIN}" > /dev/null 2>&1
    cp OUTPUT.TXT "${output}"

    if diff -w "${expected}" "${output}" > /dev/null 2>&1; then
        echo -e "${GREEN}PASS${NC}"
        ((PASS++))
    else
        echo -e "${RED}FAIL${NC}"
        echo -e "${YELLOW}Expected:${NC}"
        cat "${expected}" | sed 's/^/  /'
        echo -e "${YELLOW}Got:${NC}"
        cat "${output}" | sed 's/^/  /'
        ((FAIL++))
    fi
}

run_tests() {
    echo -e "\n${GREEN}Running tests${NC}"

    for f in "${TEST_DIR}/input/"*.txt; do
        name=$(basename "$f" .txt)
        run_test "$name" "$name" \
            "${TEST_DIR}/input/${name}.txt" \
            "${TEST_DIR}/expected/${name}.txt"
    done
}

print_summary() {
    echo -e "\n${GREEN}Summary:${NC} ${PASS} passed, ${RED}${FAIL} failed${NC}"
    [ ${FAIL} -eq 0 ] && {
        echo -e "${GREEN}All tests passed!${NC}"
        exit 0
    } || {
        echo -e "${RED}Some tests failed${NC}"
        exit 1
    }
}

setup_tests
build_project
run_tests
print_summary