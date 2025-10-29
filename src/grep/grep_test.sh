#!/bin/bash

SUCCESS=0
FAIL=0
COUNTER=0
DIFF_RES=""

declare -a tests=(
"a test1.txt"
"-e include parser.c"
"-i Include s21_grep.c"
"-v define s21_grep.c"
"-c er test1.txt"
"-l a test2.txt"
"-n Monsieur test3.txt"
"-h n test4.txt test5.txt"
"-f test7.txt test6.txt"
"-o apple test6.txt"
)


testing() {
    t=$(echo $@ | sed "s/VAR/$_option/")
    ./s21_grep $t > test_s21_grep.log
    grep $t > test_sys_grep.log
    DIFF_RES="$(diff -s test_s21_grep.log test_sys_grep.log)"
    ((COUNTER++))
    if [ "$DIFF_RES" == "Files test_s21_grep.log and test_sys_grep.log are identical" ]; then
        ((SUCCESS++))
        echo "ALL: $COUNTER FAIL: $FAIL SUCCESS: $SUCCESS this test: [success] test: grep $@"
    else
        ((FAIL++))
        echo "ALL: $COUNTER FAIL: $FAIL SUCCESS: $SUCCESS this test: [failed] test: grep $@"
    fi
    rm -rf test_s21_grep.log test_sys_grep.log
}

for i in "${tests[@]}"; do
    _option="-"
    testing $i
done


echo "FAIL: $FAIL"
echo "SUCCESS: $SUCCESS"
echo "ALL: $COUNTER"
