#!/bin/bash
# ==============================================================================
# test_codexion.sh — stress test harness for the codexion project
#
# Runs a.out through a matrix of coder counts / timings / schedulers,
# detects hangs (via timeout), validates LOG CONTENT (not just exit code),
# optionally runs each case under Helgrind, and writes a full report
# (pass/fail + raw output) to a results file.
#
# ---- log content validation, per run --------------------------------------
#   1. DONGLE PAIRS   — every coder's two "has taken a dongle -X" ids must
#                        exactly match its assigned {left, right} pair:
#                          right = coder_id
#                          left  = coder_id - 1   (or nbr_coders if coder_id == 1)
#   2. COMPILE COUNT  — if the run did NOT burn out, every coder must have
#                        printed "is compiling" exactly nbr_of_compiles times.
#   3. BURNOUT MARGIN — whenever a "burned out" line appears, its timestamp
#                        must land between burnout_param and burnout_param+10ms.
#   4. OUTCOME MODE   — each test can additionally assert:
#                          must_not_burnout : run must finish with NO burnout
#                          must_burnout     : run must burn out (checked via #3)
#                          any              : just validate whatever happened
#
# ---- exact-time-to-burnout stress tests (100-199 coders) ------------------
# Per your rule:
#   mult   = 3 if coders is odd, 2 if coders is even
#   result = (compile + coldown) * mult
#   sum    = compile + debug + refactor
#   exact  = result if result > sum, else sum
#
# For a spread of coder counts in [100,199] (odd & even, both schedulers),
# this script auto-generates ONE test per config, with nbr_of_compiles=1:
#   - burnout = exact + 10  -> must complete with NO burnout
#     (exact+10 is the max allowed; the run must finish cleanly within it)ms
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
DONGLE_FAIL_COUNT=0
COMPILE_FAIL_COUNT=0
MARGIN_FAIL_COUNT=0
OUTCOME_FAIL_COUNT=0
TEST_NUM=0

# ---------- helpers ------------------------------------------------------------

log() {
    echo -e "$1"
    echo -e "$1" | sed -r 's/\x1B\[[0-9;]*[mK]//g' >> "$REPORT_FILE"
}

divider() {
    log "--------------------------------------------------------------------------------"
}

# exact_burnout_time <coders> <compile> <debug> <refactor> <coldown>
# Implements: mult = odd(coders)?3:2 ; result=(compile+coldown)*mult ;
#             sum = compile+debug+refactor ; exact = max(result, sum)
exact_burnout_time() {
    local coders=$1 compile=$2 debug=$3 refactor=$4 coldown=$5
    local mult result sum
    if [ $((coders % 2)) -ne 0 ]; then mult=3; else mult=2; fi
    result=$(( (compile + coldown) * mult ))
    sum=$(( compile + debug + refactor ))
    if [ "$result" -gt "$sum" ]; then
        echo "$result"
    else
        echo "$sum"
    fi
}

# validate_log <logfile> <coders> <compiles> <burnout_param> <mode>
# mode: any | must_not_burnout | must_burnout
# Prints one line per problem found, plus a final LOGCHECK_PASS / LOGCHECK_FAIL marker.
validate_log() {
    local logfile="$1" coders="$2" compiles="$3" burnout="$4" mode="${5:-any}"

    awk -v coders="$coders" -v compiles="$compiles" -v burnout="$burnout" -v mode="$mode" '
    BEGIN { ok = 1; burned = 0 }

    /has taken a dongle/ {
        coder = $2
        did = $7
        gsub("-", "", did)
        cnt[coder]++
        pend[coder, cnt[coder] % 2 == 1 ? "a" : "b"] = did + 0
        if (cnt[coder] % 2 == 0) {
            d1 = pend[coder, "a"]
            d2 = pend[coder, "b"]
            exp_right = coder + 0
            exp_left  = (coder == 1) ? coders + 0 : coder - 1
            match_ok = ((d1 == exp_left && d2 == exp_right) || (d1 == exp_right && d2 == exp_left))
            if (!match_ok) {
                print "  DONGLE_MISMATCH coder=" coder " got={" d1 "," d2 "} expected={" exp_left "," exp_right "}"
                ok = 0
                dongle_bad = 1
            }
        }
    }

    /is compiling/ {
        compile_cnt[$2]++
    }

    /burned out/ {
        burned = 1
        burn_time = $1 + 0
    }

    END {
        if (mode == "must_not_burnout") {
            if (burned == 1) {
                print "  EARLY_BURNOUT_FAIL burned out at t=" burn_time " but this run must NOT burn out (burnout_param=" burnout ")"
                ok = 0
                outcome_bad = 1
            } else {
                for (c = 1; c <= coders; c++) {
                    got = compile_cnt[c] + 0
                    if (got != compiles + 0) {
                        print "  COMPILE_COUNT_FAIL coder=" c " got=" got " expected=" compiles
                        ok = 0
                        compile_bad = 1
                    }
                }
            }
        } else if (mode == "must_burnout") {
            if (burned == 0) {
                print "  MISSING_BURNOUT_FAIL run completed without burning out, but burnout_param=" burnout " should have triggered it"
                ok = 0
                outcome_bad = 1
            } else {
                margin = burn_time - burnout
                if (margin < 0 || margin > 10) {
                    print "  BURNOUT_MARGIN_FAIL burn_time=" burn_time " burnout_param=" burnout " margin=" margin "ms (must be 0-10ms)"
                    ok = 0
                    margin_bad = 1
                } else {
                    print "  burnout margin: " margin "ms (ok, within 0-10ms window)"
                }
            }
        } else {
            # mode == any
            if (burned == 1) {
                margin = burn_time - burnout
                if (margin < 0 || margin > 10) {
                    print "  BURNOUT_MARGIN_FAIL burn_time=" burn_time " burnout_param=" burnout " margin=" margin "ms (must be 0-10ms)"
                    ok = 0
                    margin_bad = 1
                } else {
                    print "  burnout margin: " margin "ms (ok, within 0-10ms window)"
                }
            } else {
                for (c = 1; c <= coders; c++) {
                    got = compile_cnt[c] + 0
                    if (got != compiles + 0) {
                        print "  COMPILE_COUNT_FAIL coder=" c " got=" got " expected=" compiles
                        ok = 0
                        compile_bad = 1
                    }
                }
            }
        }

        if (ok == 1)
            print "LOGCHECK_PASS"
        else
            print "LOGCHECK_FAIL dongle=" (dongle_bad?1:0) " compile=" (compile_bad?1:0) " margin=" (margin_bad?1:0) " outcome=" (outcome_bad?1:0)
    }
    ' "$logfile"
}

# run_one <name> <coders> <burnout> <compile> <debug> <refactor> <compiles> <coldown> <sched> [mode]
run_one() {
    local name="$1" coders="$2" burnout="$3" compile="$4" debug="$5" refactor="$6"
    local compiles="$7" coldown="$8" sched="$9" mode="${10:-any}"

    TEST_NUM=$((TEST_NUM + 1))
    local safe_name
    safe_name="$(echo "$name" | tr ' /' '__')"
    local logfile="${RESULTS_DIR}/${TEST_NUM}_${safe_name}.log"

    local args="$coders $burnout $compile $debug $refactor $compiles $coldown $sched"

    log "${C_CYAN}[$TEST_NUM] ${name}${C_RESET}"
    log "    args: $args   mode=$mode"

    local start_ts end_ts elapsed
    start_ts=$(date +%s%3N 2>/dev/null || date +%s)

    timeout --signal=INT "${TIMEOUT}s" "$BIN" $args > "$logfile" 2>&1
    local rc=$?

    end_ts=$(date +%s%3N 2>/dev/null || date +%s)
    elapsed=$((end_ts - start_ts))

    if [ $rc -eq 124 ] || [ $rc -eq 137 ]; then
        log "    ${C_RED}${C_BOLD}HUNG${C_RESET} (no return within ${TIMEOUT}s, killed)"
        HANG_COUNT=$((HANG_COUNT + 1))
        log "    tail of output:"
        tail -n 8 "$logfile" | sed 's/^/      /' | tee -a "$REPORT_FILE" > /dev/null
        FAIL_COUNT=$((FAIL_COUNT + 1))
        return
    elif [ $rc -ne 0 ]; then
        log "    ${C_RED}${C_BOLD}CRASH/ERROR${C_RESET} (exit code $rc, ${elapsed}ms)"
        CRASH_COUNT=$((CRASH_COUNT + 1))
        log "    tail of output:"
        tail -n 8 "$logfile" | sed 's/^/      /' | tee -a "$REPORT_FILE" > /dev/null
        FAIL_COUNT=$((FAIL_COUNT + 1))
        return
    fi

    # process exited cleanly — now validate log CONTENT (dongles, compile counts, outcome)
    local val_out
    val_out="$(validate_log "$logfile" "$coders" "$compiles" "$burnout" "$mode")"

    if echo "$val_out" | grep -q "^LOGCHECK_FAIL"; then
        log "    ${C_RED}${C_BOLD}LOG CHECK FAILED${C_RESET} (process exit ok, ${elapsed}ms, but output is wrong)"
        echo "$val_out" | sed 's/^/    /' | while IFS= read -r line; do log "$line"; done
        echo "$val_out" | grep -q "dongle=1"  && DONGLE_FAIL_COUNT=$((DONGLE_FAIL_COUNT + 1))
        echo "$val_out" | grep -q "compile=1" && COMPILE_FAIL_COUNT=$((COMPILE_FAIL_COUNT + 1))
        echo "$val_out" | grep -q "margin=1"  && MARGIN_FAIL_COUNT=$((MARGIN_FAIL_COUNT + 1))
        echo "$val_out" | grep -q "outcome=1" && OUTCOME_FAIL_COUNT=$((OUTCOME_FAIL_COUNT + 1))
        FAIL_COUNT=$((FAIL_COUNT + 1))
        return
    fi

    local burned_out=0
    grep -q "burned out" "$logfile" && burned_out=1
    if [ "$burned_out" -eq 1 ]; then
        local margin_line
        margin_line="$(echo "$val_out" | grep 'burnout margin')"
        log "    ${C_YELLOW}OK — finished via BURNOUT${C_RESET} (${elapsed}ms) — $margin_line"
    else
        log "    ${C_GREEN}OK — finished normally, dongles & compile counts verified${C_RESET} (${elapsed}ms)"
    fi
    PASS_COUNT=$((PASS_COUNT + 1))

    if [ "$KEEP_LOGS" -eq 0 ]; then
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
log "validation: dongle-pairs, compile-counts, burnout margin (0-10ms), and pass/fail outcome assertions"
divider

# ---------- base test matrix ---------------------------------------------------
# name                              coders burnout compile debug refactor compiles coldown sched  mode

declare -a TESTS=(
    "tiny fifo|2|1000|50|20|20|3|10|fifo|any"
    "tiny edf|2|1000|50|20|20|3|10|edf|any"
    "small fifo|5|2000|60|30|30|3|20|fifo|any"
    "small edf|5|2000|60|30|30|3|20|edf|any"
    "medium edf|20|3000|60|20|20|3|20|edf|any"
    "medium fifo|20|3000|60|20|20|3|20|fifo|any"
    "tight cooldown gt refactor+debug|9|3000|60|60|60|2|500|edf|any"
    "zero-ish timings stress|30|2000|1|1|1|3|1|edf|any"
    "single dongle-pair edge|2|1000|40|10|10|4|5|fifo|any"
    "high coldown low compile|15|4000|20|10|10|3|300|edf|any"
    "asymmetric compile-heavy|15|3000|150|10|10|2|10|edf|any"
    "user exact repro case|3|17|3|3|3|1|5|edf|any"
)

# ---------- 100-199 coder exact-burnout-time stress tests ----------------------
#
# mult = odd(coders)?3:2 ; result=(compile+coldown)*mult ; sum=compile+debug+refactor
# exact = max(result, sum)
#
# For each config: generate ONE must_not_burnout test at burnout=exact+10.
# nbr_of_compiles is fixed at 1, matching the single-cycle basis of the formula.

# coders|compile|debug|refactor|coldown|sched
declare -a STRESS_CONFIGS=(
    "101|60|60|60|60|fifo"
    "120|60|60|60|60|edf"
    "150|40|20|20|30|edf"
    "151|40|20|20|30|fifo"
    "180|80|40|40|50|edf"
    "199|60|60|60|60|edf"
    "133|30|30|30|15|fifo"
    "166|100|20|20|40|edf"
    "144|50|50|50|10|edf"
    "177|25|10|10|60|fifo"
)

for cfg in "${STRESS_CONFIGS[@]}"; do
    IFS='|' read -r coders compile debug refactor coldown sched <<< "$cfg"
    exact=$(exact_burnout_time "$coders" "$compile" "$debug" "$refactor" "$coldown")
    safe_burnout=$((exact + 10))

    TESTS+=("stress ${coders}c ${sched} exact=${exact} — must NOT burnout (burnout=exact+10)|$coders|$safe_burnout|$compile|$debug|$refactor|1|$coldown|$sched|must_not_burnout")
done

# ---------- run all tests -------------------------------------------------------

for entry in "${TESTS[@]}"; do
    IFS='|' read -r name coders burnout compile debug refactor compiles coldown sched mode <<< "$entry"
    run_one "$name" "$coders" "$burnout" "$compile" "$debug" "$refactor" "$compiles" "$coldown" "$sched" "$mode"
    if [ "$RUN_HELGRIND" -eq 1 ]; then
        run_one_helgrind "$name" "$coders" "$burnout" "$compile" "$debug" "$refactor" "$compiles" "$coldown" "$sched"
    fi
    divider
done

# ---------- summary -------------------------------------------------------

log ""
log "${C_BOLD}===== SUMMARY =====${C_RESET}"
log "total tests run     : $TEST_NUM"
log "${C_GREEN}passed               : $PASS_COUNT${C_RESET}"
log "${C_RED}failed               : $FAIL_COUNT${C_RESET}  (hangs: $HANG_COUNT, crashes: $CRASH_COUNT, log-check failures: $((DONGLE_FAIL_COUNT + COMPILE_FAIL_COUNT + MARGIN_FAIL_COUNT + OUTCOME_FAIL_COUNT)))"
log "  - dongle-pair mismatches   : $DONGLE_FAIL_COUNT"
log "  - compile-count mismatches : $COMPILE_FAIL_COUNT"
log "  - burnout margin failures  : $MARGIN_FAIL_COUNT"
log "  - outcome failures (early/missing burnout) : $OUTCOME_FAIL_COUNT"
if [ "$RUN_HELGRIND" -eq 1 ]; then
    if [ "$HELGRIND_FAIL_COUNT" -eq 0 ]; then
        log "${C_GREEN}helgrind             : all clean${C_RESET}"
    else
        log "${C_RED}helgrind             : $HELGRIND_FAIL_COUNT case(s) with errors/hangs${C_RESET}"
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
