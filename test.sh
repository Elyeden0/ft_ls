#!/bin/bash

GREEN="\033[1;32m"
RED="\033[1;31m"
YELLOW="\033[1;33m"
CYAN="\033[1;36m"
RESET="\033[0m"

PASS=0
FAIL=0
SKIP=0
FT_LS="./ft_ls"
TMPDIR=$(mktemp -d /tmp/ft_ls_test.XXXXXX)

pass() { ((PASS++)); printf "${GREEN}[PASS]${RESET} %s\n" "$1"; }
fail() { ((FAIL++)); printf "${RED}[FAIL]${RESET} %s\n" "$1"; }
skip() { ((SKIP++)); printf "${YELLOW}[SKIP]${RESET} %s\n" "$1"; }

run_diff() {
	local desc="$1"
	shift
	local out_ft=$(LC_ALL=C $FT_LS "$@" 2>&1)
	local out_ls=$(LC_ALL=C /usr/bin/ls "$@" 2>&1)
	if [ "$out_ft" = "$out_ls" ]; then
		pass "$desc"
	else
		fail "$desc"
		diff <(echo "$out_ft") <(echo "$out_ls") | head -10
		echo ""
	fi
}

run_exit_code() {
	local desc="$1"
	shift
	local rc_ft rc_ls
	LC_ALL=C $FT_LS "$@" >/dev/null 2>/dev/null; rc_ft=$?
	LC_ALL=C /usr/bin/ls "$@" >/dev/null 2>/dev/null; rc_ls=$?
	if [ $rc_ft -eq $rc_ls ]; then
		pass "$desc (exit=$rc_ft)"
	elif [ $rc_ft -ne 0 ] && [ $rc_ls -ne 0 ]; then
		pass "$desc (both nonzero: ft=$rc_ft ls=$rc_ls)"
	else
		fail "$desc (exit codes: ft=$rc_ft ls=$rc_ls)"
	fi
}

setup_test_env() {
	mkdir -p "$TMPDIR/basic"
	touch "$TMPDIR/basic/alpha" "$TMPDIR/basic/beta" "$TMPDIR/basic/gamma"
	mkdir -p "$TMPDIR/basic/subdir"
	touch "$TMPDIR/basic/.hidden" "$TMPDIR/basic/.hidden2"

	mkdir -p "$TMPDIR/perms"
	touch "$TMPDIR/perms/normal"
	touch "$TMPDIR/perms/exec" && chmod 755 "$TMPDIR/perms/exec"
	touch "$TMPDIR/perms/readonly" && chmod 444 "$TMPDIR/perms/readonly"
	touch "$TMPDIR/perms/noread" && chmod 000 "$TMPDIR/perms/noread"
	mkdir "$TMPDIR/perms/stickydir" && chmod 1755 "$TMPDIR/perms/stickydir"
	touch "$TMPDIR/perms/setuid" && chmod 4755 "$TMPDIR/perms/setuid"
	touch "$TMPDIR/perms/setgid" && chmod 2755 "$TMPDIR/perms/setgid"

	mkdir -p "$TMPDIR/empty"

	mkdir -p "$TMPDIR/deep/a/b/c/d"
	touch "$TMPDIR/deep/a/file1" "$TMPDIR/deep/a/b/file2" "$TMPDIR/deep/a/b/c/file3"

	mkdir -p "$TMPDIR/symlinks"
	touch "$TMPDIR/symlinks/real_file"
	ln -s real_file "$TMPDIR/symlinks/link_to_file"
	ln -s /nonexistent "$TMPDIR/symlinks/broken_link"
	ln -s "$TMPDIR/symlinks" "$TMPDIR/symlinks/link_to_dir"

	mkdir -p "$TMPDIR/spaces"
	touch "$TMPDIR/spaces/file with spaces"
	touch "$TMPDIR/spaces/file	with	tabs"
	touch "$TMPDIR/spaces/normal_file"

	mkdir -p "$TMPDIR/names"
	touch "$TMPDIR/names/-"
	touch "$TMPDIR/names/--"
	touch "$TMPDIR/names/-file"
	touch "$TMPDIR/names/.dotfile"
	touch "$TMPDIR/names/UPPER"
	touch "$TMPDIR/names/lower"
	touch "$TMPDIR/names/MiXeD"
	touch "$TMPDIR/names/123numeric"
	touch "$TMPDIR/names/file.with.dots"

	mkdir -p "$TMPDIR/many"
	for i in $(seq 1 100); do
		touch "$TMPDIR/many/file_$(printf '%03d' $i)"
	done

	mkdir -p "$TMPDIR/sizes"
	dd if=/dev/zero of="$TMPDIR/sizes/empty" bs=1 count=0 2>/dev/null
	dd if=/dev/zero of="$TMPDIR/sizes/small" bs=1 count=1 2>/dev/null
	dd if=/dev/zero of="$TMPDIR/sizes/medium" bs=1024 count=100 2>/dev/null
	dd if=/dev/zero of="$TMPDIR/sizes/large" bs=1024 count=10000 2>/dev/null

	mkdir -p "$TMPDIR/times"
	touch -t 202001011200 "$TMPDIR/times/old_file"
	touch -t 202601011200 "$TMPDIR/times/new_file"
	touch "$TMPDIR/times/now_file"

	mkdir -p "$TMPDIR/noperm"
	touch "$TMPDIR/noperm/inside"
	chmod 000 "$TMPDIR/noperm"

	mkdir -p "$TMPDIR/fifo_sock"
	mkfifo "$TMPDIR/fifo_sock/my_fifo" 2>/dev/null

	mkdir -p "$TMPDIR/dotonly"
	touch "$TMPDIR/dotonly/.a" "$TMPDIR/dotonly/.b" "$TMPDIR/dotonly/.c"
}

cleanup() {
	chmod -R 777 "$TMPDIR" 2>/dev/null
	rm -rf "$TMPDIR"
}

trap cleanup EXIT
setup_test_env

echo "============================================"
echo "         ft_ls Extreme Test Suite"
echo "============================================"
echo ""
printf "${CYAN}Select mode:${RESET}\n"
echo "  1) Mandatory (-l -R -a -r -t)"
echo "  2) Bonus (-A -d -1 -S -G)"
echo ""
printf "Choice: "
read MODE

if [ "$MODE" != "1" ] && [ "$MODE" != "2" ]; then
	echo "Invalid choice"
	exit 1
fi

if [ "$MODE" = "1" ]; then
	echo ""
	printf "${CYAN}Building mandatory...${RESET}\n"
	make re 2>&1 | tail -1
else
	echo ""
	printf "${CYAN}Building bonus...${RESET}\n"
	make rebonus 2>&1 | tail -1
fi
echo ""

echo "============================================"
echo "           MANDATORY TESTS"
echo "============================================"
echo ""

echo "--- BASIC LISTING ---"
run_diff "no args" "$TMPDIR/basic"
run_diff "-a" -a "$TMPDIR/basic"
run_diff "-l" -l "$TMPDIR/basic"
run_diff "-la" -la "$TMPDIR/basic"
run_diff "-r" -r "$TMPDIR/basic"
run_diff "-t" -t "$TMPDIR/basic"
run_diff "-lr" -lr "$TMPDIR/basic"
run_diff "-lt" -lt "$TMPDIR/basic"
run_diff "-lart" -lart "$TMPDIR/basic"
echo ""

echo "--- EMPTY DIRECTORY ---"
run_diff "empty dir" "$TMPDIR/empty"
run_diff "empty dir -l" -l "$TMPDIR/empty"
run_diff "empty dir -la" -la "$TMPDIR/empty"
run_diff "empty dir -R" -R "$TMPDIR/empty"
echo ""

echo "--- HIDDEN FILES ONLY DIR ---"
run_diff "dotonly dir" "$TMPDIR/dotonly"
run_diff "dotonly -a" -a "$TMPDIR/dotonly"
run_diff "dotonly -la" -la "$TMPDIR/dotonly"
echo ""

echo "--- PERMISSIONS & SPECIAL BITS ---"
run_diff "perms -l" -l "$TMPDIR/perms"
run_diff "perms -la" -la "$TMPDIR/perms"
run_diff "setuid -l" -l "$TMPDIR/perms/setuid"
run_diff "setgid -l" -l "$TMPDIR/perms/setgid"
run_diff "stickydir -l" -l "$TMPDIR/perms/stickydir"
echo ""

echo "--- SYMLINKS ---"
run_diff "symlinks basic" "$TMPDIR/symlinks"
run_diff "symlinks -l" -l "$TMPDIR/symlinks"
run_diff "symlinks -la" -la "$TMPDIR/symlinks"
run_diff "broken link -l" -l "$TMPDIR/symlinks/broken_link"
echo ""

echo "--- RECURSIVE ---"
run_diff "-R basic" -R "$TMPDIR/basic"
run_diff "-lR basic" -lR "$TMPDIR/basic"
run_diff "-laR basic" -laR "$TMPDIR/basic"
run_diff "-R deep" -R "$TMPDIR/deep"
run_diff "-lR deep" -lR "$TMPDIR/deep"
run_diff "-R no follow symlink" -R "$TMPDIR/symlinks"
run_diff "-lR no follow symlink" -lR "$TMPDIR/symlinks"
echo ""

echo "--- SPECIAL FILENAMES ---"
run_diff "special names" "$TMPDIR/names"
run_diff "special names -la" -la "$TMPDIR/names"
run_diff "special names -lr" -lr "$TMPDIR/names"
run_diff "spaces in names" "$TMPDIR/spaces"
run_diff "spaces -l" -l "$TMPDIR/spaces"
echo ""

echo "--- MANY FILES ---"
run_diff "100 files" "$TMPDIR/many"
run_diff "100 files -l" -l "$TMPDIR/many"
run_diff "100 files -lr" -lr "$TMPDIR/many"
run_diff "100 files -lt" -lt "$TMPDIR/many"
echo ""

echo "--- FILE SIZES ---"
run_diff "sizes -l" -l "$TMPDIR/sizes"
echo ""

echo "--- TIME SORTING ---"
run_diff "-lt times" -lt "$TMPDIR/times"
run_diff "-ltr times" -ltr "$TMPDIR/times"
echo ""

echo "--- MULTIPLE TARGETS ---"
run_diff "two dirs" "$TMPDIR/basic" "$TMPDIR/empty"
run_diff "two dirs -l" -l "$TMPDIR/basic" "$TMPDIR/empty"
run_diff "file + dir" "$TMPDIR/basic/alpha" "$TMPDIR/basic"
run_diff "file + dir -l" -l "$TMPDIR/basic/alpha" "$TMPDIR/basic"
run_diff "multiple files -l" -l "$TMPDIR/basic/alpha" "$TMPDIR/basic/beta" "$TMPDIR/basic/gamma"
run_diff "files reverse order" "$TMPDIR/basic/gamma" "$TMPDIR/basic/alpha" "$TMPDIR/basic/beta"
run_diff "3 dirs" "$TMPDIR/basic" "$TMPDIR/empty" "$TMPDIR/names"
run_diff "3 dirs -l" -l "$TMPDIR/basic" "$TMPDIR/empty" "$TMPDIR/names"
echo ""

echo "--- ERROR HANDLING ---"
run_exit_code "nonexistent" /nonexistent_path_xyz
run_exit_code "nonexistent + valid" /nonexistent_xyz "$TMPDIR/basic"
echo ""

echo "--- RUN FROM DIFFERENT CWD ---"
run_diff "from parent dir" "$TMPDIR"
run_diff "from parent dir -l" -l "$TMPDIR"
run_diff "from parent dir -la" -la "$TMPDIR"
run_diff "from parent dir -R" -R "$TMPDIR/deep"
echo ""

echo "--- SINGLE FILE TARGET ---"
run_diff "single file" "$TMPDIR/basic/alpha"
run_diff "single file -l" -l "$TMPDIR/basic/alpha"
run_diff "single file -l exec" -l "$TMPDIR/perms/exec"
echo ""

echo "--- DOT DIRECTORY ---"
run_diff "." "$TMPDIR/basic"
run_diff ". -l" -l "$TMPDIR/basic"
run_diff ". -la" -la "$TMPDIR/basic"
echo ""

echo "--- FIFO ---"
if [ -p "$TMPDIR/fifo_sock/my_fifo" ]; then
	run_diff "fifo -l" -l "$TMPDIR/fifo_sock/my_fifo"
	run_diff "fifo dir -l" -l "$TMPDIR/fifo_sock"
else
	skip "fifo: could not create"
fi
echo ""

echo "--- DEVICE FILES ---"
[ -e /dev/null ] && run_diff "/dev/null -l" -l /dev/null || skip "/dev/null"
[ -e /dev/zero ] && run_diff "/dev/zero -l" -l /dev/zero || skip "/dev/zero"
echo ""

echo "--- SYSTEM DIRECTORIES ---"
run_diff "/etc" /etc
run_diff "/tmp" /tmp
run_diff "-l /etc/hosts" -l /etc/hosts
echo ""

echo "--- COMBINED FLAGS ---"
run_diff "-laRrt deep" -laRrt "$TMPDIR/deep"
run_diff "-lart basic" -lart "$TMPDIR/basic"
echo ""

echo "--- EDGE: -- SEPARATOR ---"
run_diff "-- separator" -- "$TMPDIR/basic"
run_diff "-l -- target" -l -- "$TMPDIR/basic"
echo ""

if [ "$MODE" = "2" ]; then
	echo "============================================"
	echo "             BONUS TESTS"
	echo "============================================"
	echo ""

	echo "--- FLAG -A (almost all) ---"
	run_diff "-A basic" -A "$TMPDIR/basic"
	run_diff "-lA basic" -lA "$TMPDIR/basic"
	run_diff "-A dotonly" -A "$TMPDIR/dotonly"
	run_diff "-lA dotonly" -lA "$TMPDIR/dotonly"
	run_diff "-A empty" -A "$TMPDIR/empty"
	run_diff "-A vs -a" -A "$TMPDIR/basic"
	echo ""

	echo "--- FLAG -d (directory itself) ---"
	run_diff "-d single" -d "$TMPDIR/basic"
	run_diff "-ld single" -ld "$TMPDIR/basic"
	run_diff "-d multiple" -d "$TMPDIR/basic" "$TMPDIR/empty" "$TMPDIR/names"
	run_diff "-ld multiple" -ld "$TMPDIR/basic" "$TMPDIR/empty" "$TMPDIR/names"
	run_diff "-d ." -d .
	run_diff "-ld ." -ld .
	echo ""

	echo "--- FLAG -1 (one per line) ---"
	run_diff "-1 basic" -1 "$TMPDIR/basic"
	run_diff "-1a basic" -1a "$TMPDIR/basic"
	run_diff "-1 many" -1 "$TMPDIR/many"
	echo ""

	echo "--- FLAG -S (sort by size) ---"
	run_diff "-lS sizes" -lS "$TMPDIR/sizes"
	run_diff "-lSr sizes" -lSr "$TMPDIR/sizes"
	run_diff "-lS basic" -lS "$TMPDIR/basic"
	run_diff "-lSa basic" -lSa "$TMPDIR/basic"
	echo ""

	echo "--- FLAG -G (hide group) ---"
	run_diff "-lG basic" -lG "$TMPDIR/basic"
	run_diff "-lGa basic" -lGa "$TMPDIR/basic"
	run_diff "-lG perms" -lG "$TMPDIR/perms"
	run_diff "-lG sizes" -lG "$TMPDIR/sizes"
	echo ""

	echo "--- BONUS COMBOS ---"
	run_diff "-lArtS" -lArtS "$TMPDIR/basic"
	run_diff "-lAGS sizes" -lAGS "$TMPDIR/sizes"
	run_diff "-1R deep" -1R "$TMPDIR/deep"
	run_diff "-dR (d overrides R)" -d "$TMPDIR/basic"
	run_diff "-lAdG basic" -lAdG "$TMPDIR/basic" "$TMPDIR/empty"
	echo ""
fi

echo "============================================"
printf "  ${GREEN}PASS: %d${RESET}" $PASS
printf "  ${RED}FAIL: %d${RESET}" $FAIL
printf "  ${YELLOW}SKIP: %d${RESET}\n" $SKIP
echo "============================================"

make fclean

if [ $FAIL -gt 0 ]; then
	exit 1
fi
exit 0
