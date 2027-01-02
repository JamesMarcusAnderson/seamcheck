#!/bin/sh





BIN="build/seamcheck"
PASS=0
FAIL=0



fail_dump() {
    echo "FAIL $1"
    echo "$out" | sed 's/^/    /'
    FAIL=$((FAIL + 1))
}



run_model() {
    name="$1"; model="$2"; want_exit="$3"
    out=$("$BIN" "tests/models/$model" 2>&1)
    rc=$?
    if [ "$rc" != "$want_exit" ]; then
        fail_dump "$name: exit $rc, want $want_exit"
        return 1
    fi
    return 0
}

run_case() {
    name="$1"; model="$2"; want_exit="$3"; want_pat="$4"
    if ! run_model "$name" "$model" "$want_exit"; then
        return
    fi
    if [ -n "$want_pat" ]; then
        if ! echo "$out" | grep -q "$want_pat"; then
            fail_dump "$name: output lacks '$want_pat'"
            return
        fi
    fi
    echo "PASS $name"
    PASS=$((PASS + 1))
}

run_exact() {



    name="$1"; model="$2"; want_exit="$3"; want_pat="$4"
    if ! run_model "$name" "$model" "$want_exit"; then
        return
    fi
    count=$(echo "$out" | grep -c "^\[[0-9]*\] $want_pat" || true)
    if [ "$count" != "1" ]; then
        fail_dump "$name: want exactly 1 '$want_pat' violation, got $count"
        return
    fi
    echo "PASS $name"
    PASS=$((PASS + 1))
}


run_case "clean" clean.hfw 0 "CLEAN"


run_exact "race" race.hfw 1 "RACE.*CTRL"


run_exact "missed_irq" missed_irq.hfw 1 "IRQ_MISSED.*IRQ_DMA"


run_exact "cdc" cdc.hfw 1 "CDC.*PERSTAT"


run_exact "boot" boot.hfw 1 "BOOT_CHECK.*BOOT1"


run_exact "window" window.hfw 1 "WINDOW.*CTRL"


run_exact "double_irq" double_irq.hfw 1 "IRQ_DOUBLE.*IRQ_TICK"
run_exact "ooo_irq" ooo_irq.hfw 1 "IRQ_ORDER.*IRQ_TICK"


run_case "bad_model" bad.hfw 2 "unknown directive"

echo "seamcheck tests: $PASS passed, $FAIL failed"
[ "$FAIL" = 0 ]

