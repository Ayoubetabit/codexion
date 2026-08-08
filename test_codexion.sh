#!/bin/bash
# ==============================================================================
# test_codexion.sh — stress test harness for the codexion project
#
# Runs a.out through a matrix of coder counts / timings / schedulers,
# detects hangs (via timeout), optionally runs each case under Helgrind,
# and writes a full report (pass/fail + raw output) to a results file.
#
# Usage:
#   ./test_codexion.sh                     # normal runs only
#   ./test_codexion.sh --helgrind          # also run every case under Helgrind
#   ./test_codexion.sh --bin ./a.out       # point at a specific binary
#   ./test_codexion.sh --timeout 15        # per-test timeout in seconds (default 10)
#   ./test_codexion.sh --helgrind-timeout 60
#   ./test_codexion.sh --keep-logs         # keep every individual run's raw log file
# ==============================================================================

set -u

# ---------- config / args ----------------------------------------------------

BIN="./codexion"
RUN_HELGRIND=0
TIMEOUT=10
HELGRIND_TIMEOUT=60
KEEP_LOGS=0

while [ $# -gt 0 ]; do
    case "$1" in
        --helgrind) RUN_HELGRIND=1 ;;
        --bin) BIN="$2"; shift ;;
        --timeout) TIMEOUT="$2"; shift ;;
        --helgrind-timeout) HELGRIND_TIMEOUT="$2"; shift ;;
        --keep-logs) KEEP_LOGS=1 ;;
        -h|--help)
            grep '^#' "$0" | sed 's/^# \{0,1\}//'
            exit 0
            ;;
        *)
            echo "Unknown option: $1"
            exit 1
            ;;
    esac
    shift
done

if [ ! -x "$BIN" ]; then
    echo "Error: binary '$BIN' not found or not executable. Build it first, or pass --bin path/to/a.out"
    exit 1
fi

TIMESTAMP="$(date +%Y%m%d_%H%M%S)"
RESULTS_DIR="test_results_${TIMESTAMP}"
REPORT_FILE="${RESULTS_DIR}/report.txt"
mkdir -p "$RESULTS_DIR"

# colors (fall back gracefully if not a tty)
if [ -t 1 ]; then
    C_RED='\033[31m'; C_GREEN='\033[32m'; C_YELLOW='\033[33m'
    C_CYAN='\033[36m'; C_BOLD='\033[1m'; C_RESET='\033[0m'
else
    C_RED=''; C_GREEN=''; C_YELLOW=''; C_CYAN=''; C_BOLD=''; C_RESET=''
fi

PASS_COUNT=0
FAIL_COUNT=0
HANG_COUNT=0
CRASH_COUNT=0
HELGRIND_FAIL_COUNT=0
TEST_NUM=0

# ---------- helpers ------------------------------------------------------------

log() {
    # print to screen AND append to the report file (stripping color codes for the file)
    echo -e "$1"
    echo -e "$1" | sed -r 's/\x1B\[[0-9;]*[mK]//g' >> "$REPORT_FILE"
}

divider() {
    log "--------------------------------------------------------------------------------"
}

# run_one <name> <coders> <burnout> <compile> <debug> <refactor> <compiles> <coldown> <sched>
run_one() {
    local name="$1" coders="$2" burnout="$3" compile="$4" debug="$5" refactor="$6"
    local compiles="$7" coldown="$8" sched="$9"

    TEST_NUM=$((TEST_NUM + 1))
    local safe_name
    safe_name="$(echo "$name" | tr ' /' '__')"
    local logfile="${RESULTS_DIR}/${TEST_NUM}_${safe_name}.log"

    local args="$coders $burnout $compile $debug $refactor $compiles $coldown $sched"

    log "${C_CYAN}[$TEST_NUM] ${name}${C_RESET}"
    log "    args: $args"

    local start_ts end_ts elapsed
    start_ts=$(date +%s%3N 2>/dev/null || date +%s)

    timeout --signal=INT "${TIMEOUT}s" "$BIN" $args > "$logfile" 2>&1
    local rc=$?

    end_ts=$(date +%s%3N 2>/dev/null || date +%s)
    elapsed=$((end_ts - start_ts))

    local burned_out=0
    local exited_clean=0
    grep -q "burned out" "$logfile" && burned_out=1
    grep -q "coder .* EXIT" "$logfile" && exited_clean=1

    if [ $rc -eq 124 ] || [ $rc -eq 137 ]; then
        log "    ${C_RED}${C_BOLD}HUNG${C_RESET} (no return within ${TIMEOUT}s, killed)"
        HANG_COUNT=$((HANG_COUNT + 1))
        log "    tail of output:"
        tail -n 8 "$logfile" | sed 's/^/      /' | tee -a "$REPORT_FILE" > /dev/null
        FAIL_COUNT=$((FAIL_COUNT + 1))
    elif [ $rc -ne 0 ]; then
        log "    ${C_RED}${C_BOLD}CRASH/ERROR${C_RESET} (exit code $rc, ${elapsed}ms)"
        CRASH_COUNT=$((CRASH_COUNT + 1))
        log "    tail of output:"
        tail -n 8 "$logfile" | sed 's/^/      /' | tee -a "$REPORT_FILE" > /dev/null
        FAIL_COUNT=$((FAIL_COUNT + 1))
    else
        if [ "$burned_out" -eq 1 ]; then
            log "    ${C_YELLOW}OK — finished via BURNOUT${C_RESET} (${elapsed}ms)"
        else
            log "    ${C_GREEN}OK — finished normally${C_RESET} (${elapsed}ms)"
        fi
        PASS_COUNT=$((PASS_COUNT + 1))
    fi

    if [ "$KEEP_LOGS" -eq 0 ] && [ $rc -eq 0 ]; then
        rm -f "$logfile"
    fi
}

# run_one_helgrind <name> <coders> <burnout> <compile> <debug> <refactor> <compiles> <coldown> <sched>
run_one_helgrind() {
    local name="$1" coders="$2" burnout="$3" compile="$4" debug="$5" refactor="$6"
    local compiles="$7" coldown="$8" sched="$9"

    if ! command -v valgrind >/dev/null 2>&1; then
        log "    ${C_YELLOW}skipped (valgrind not installed)${C_RESET}"
        return
    fi

    local safe_name
    safe_name="$(echo "$name" | tr ' /' '__')"
    local logfile="${RESULTS_DIR}/helgrind_${TEST_NUM}_${safe_name}.log"
    local args="$coders $burnout $compile $debug $refactor $compiles $coldown $sched"

    log "    ${C_CYAN}[helgrind] ${name}${C_RESET} (timeout ${HELGRIND_TIMEOUT}s)"

    timeout --signal=INT "${HELGRIND_TIMEOUT}s" valgrind --tool=helgrind --error-exitcode=99 \
        "$BIN" $args > "$logfile" 2>&1
    local rc=$?

    local err_count
    err_count=$(grep -oE "ERROR SUMMARY: [0-9]+ errors" "$logfile" | grep -oE "[0-9]+" | head -1)
    err_count="${err_count:-unknown}"

    if [ $rc -eq 124 ] || [ $rc -eq 137 ]; then
        log "    ${C_RED}${C_BOLD}HELGRIND: HUNG${C_RESET} (killed after ${HELGRIND_TIMEOUT}s)"
        HELGRIND_FAIL_COUNT=$((HELGRIND_FAIL_COUNT + 1))
        tail -n 12 "$logfile" | sed 's/^/      /' | tee -a "$REPORT_FILE" > /dev/null
    elif [ "$err_count" != "0" ] && [ "$err_count" != "unknown" ]; then
        log "    ${C_RED}HELGRIND: $err_count error(s) reported${C_RESET} — see $logfile"
        HELGRIND_FAIL_COUNT=$((HELGRIND_FAIL_COUNT + 1))
    elif [ "$err_count" = "unknown" ]; then
        log "    ${C_YELLOW}HELGRIND: could not parse result (exit $rc)${C_RESET} — see $logfile"
        HELGRIND_FAIL_COUNT=$((HELGRIND_FAIL_COUNT + 1))
    else
        log "    ${C_GREEN}HELGRIND: clean (0 errors)${C_RESET}"
        [ "$KEEP_LOGS" -eq 0 ] && rm -f "$logfile"
    fi
}

# ---------- header -------------------------------------------------------------

log "${C_BOLD}codexion test suite — $(date)${C_RESET}"
log "binary: $BIN"
log "per-test timeout: ${TIMEOUT}s   helgrind timeout: ${HELGRIND_TIMEOUT}s   helgrind: $([ $RUN_HELGRIND -eq 1 ] && echo on || echo off)"
divider

# ---------- test matrix ---------------------------------------------------
# name                              coders burnout compile debug refactor compiles coldown sched

declare -a TESTS=(
    "tiny fifo|2|1000|50|20|20|3|10|fifo"
    "tiny edf|2|1000|50|20|20|3|10|edf"
    "small fifo|5|2000|60|30|30|3|20|fifo"
    "small edf|5|2000|60|30|30|3|20|edf"
    "medium edf|20|3000|60|20|20|3|20|edf"
    "medium fifo|20|3000|60|20|20|3|20|fifo"
    "large edf|50|4000|60|20|20|2|20|edf"
    "large fifo|50|4000|60|20|20|2|20|fifo"
    "very large edf|100|6000|60|20|20|2|20|edf"
    "tight cooldown gt refactor+debug|9|3000|60|60|60|2|500|edf"
    "zero-ish timings stress|30|2000|1|1|1|3|1|edf"
    "single dongle-pair edge|2|1000|40|10|10|4|5|fifo"
    "long duration many coders|60|8000|50|15|15|3|15|edf"
    "high coldown low compile|15|4000|20|10|10|3|300|edf"
    "asymmetric compile-heavy|15|3000|150|10|10|2|10|edf"
    "burnout should trigger|10|150|100|60|60|3|60|edf"
)

for entry in "${TESTS[@]}"; do
    IFS='|' read -r name coders burnout compile debug refactor compiles coldown sched <<< "$entry"
    run_one "$name" "$coders" "$burnout" "$compile" "$debug" "$refactor" "$compiles" "$coldown" "$sched"
    if [ "$RUN_HELGRIND" -eq 1 ]; then
        run_one_helgrind "$name" "$coders" "$burnout" "$compile" "$debug" "$refactor" "$compiles" "$coldown" "$sched"
    fi
    divider
done

# ---------- summary -------------------------------------------------------

log ""
log "${C_BOLD}===== SUMMARY =====${C_RESET}"
log "total tests run : $TEST_NUM"
log "${C_GREEN}passed           : $PASS_COUNT${C_RESET}"
log "${C_RED}failed           : $FAIL_COUNT${C_RESET}  (hangs: $HANG_COUNT, crashes/errors: $CRASH_COUNT)"
if [ "$RUN_HELGRIND" -eq 1 ]; then
    if [ "$HELGRIND_FAIL_COUNT" -eq 0 ]; then
        log "${C_GREEN}helgrind         : all clean${C_RESET}"
    else
        log "${C_RED}helgrind         : $HELGRIND_FAIL_COUNT case(s) with errors/hangs${C_RESET}"
    fi
fi
log ""
log "full report: $REPORT_FILE"
log "individual failing-run logs kept in: $RESULTS_DIR/"
log "(passing run logs were deleted; rerun with --keep-logs to keep everything)"

if [ "$FAIL_COUNT" -gt 0 ] || [ "$HELGRIND_FAIL_COUNT" -gt 0 ]; then
    exit 1
fi
exit 0
