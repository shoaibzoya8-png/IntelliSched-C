#!/bin/bash
# Run from the project folder: make test
fail=0
check() {   # name, input, expected text
    out=$(printf "$2" | timeout 60 ./intellisched 2>&1); code=$?
    if [ $code -eq 0 ] && grep -qE -- "$3" <<<"$out"; then echo "PASS  $1"
    else echo "FAIL  $1 (exit $code)"; fail=1; fi
}
P='1\n3\n0\n5\n2\n1\n3\n1\n2\n8\n3\n'
check "FCFS/SJF averages"     "${P}3\n0\n"                 "SJF +3\.33 +8\.67 +3\.33"
check "Round Robin averages"  "${P}3\n0\n"                 "Round Robin +6\.00 +11\.33 +1\.00"
check "AI runs its choice"    "${P}4\n0\n"                 "KNN chose: .*Running it now"
check "No processes yet"      "3\n0\n"                     "Enter processes first"
check "Text as menu choice"   "abc\n0\n"                   "Invalid input"
check "Huge burst rejected"   "1\n1\n0\n2000000000\n5\n1\n0\n" "Invalid input"
check "Zero quantum rejected" "2\n0\n3\n0\n"               "Invalid input"
check "End of input"          "1\n"                        "Input closed"
check "Page faults"           "6\n5\n1\n2\n3\n4\n5\n3\n0\n" "Optimal: 5 faults"
check "Banker safe state"     "7\n2\n1\n1\n0\n1\n1\n0\n0\n" "SAFE STATE"
check "Deadlock found"        "8\n2\n2\n1 0\n0 1\n0 1\n1 0\n0 0\n0\n" "P1 is DEADLOCKED"
check "Real processes run"     "${P}9\n0\n"                 "Measured average waiting"
check "Real mode with RR chart" "2\n1\n${P}9\n0\n"          "Measured average waiting"
check "Real mode too long"     "1\n1\n0\n1000\n1\n9\n0\n"      "Schedule too long"
exit $fail
