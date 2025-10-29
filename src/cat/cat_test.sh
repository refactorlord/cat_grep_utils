#!/bin/bash

CUSTOM_CAT=./s21_cat
CAT=cat
DIFF=""

success=0
fail=0
count=0

test_files=("test"*.txt)
declare -a tests=(
    "-t test2.txt"
    "-s test1.txt"
    "-n test3.txt"
    "-b test4.txt"
    "-e test5.txt"
    "-v test6.txt"
)

testing() {
  local arg="$1"
  local file="$2"
  if [ -z "$file" ]; then
    file="$arg"
    arg=""
  fi
  
  if [ "$arg" == "" ]
    then
      "$CUSTOM_CAT" "$file" > custom_cat_output.txt
      "$CAT" "$file" > cat_output.txt
    else
      "$CUSTOM_CAT" "$arg" "$file" > custom_cat_output.txt
      "$CAT" "$arg" "$file" > cat_output.txt
  fi

  DIFF="$(diff -s custom_cat_output.txt cat_output.txt)"
  ((count++))
   if [ "$DIFF" == "Files custom_cat_output.txt and cat_output.txt are identical" ]
    then
      (( success++ ))
    printf "Total: %2d | Success: %2d | Failed: %2d | This test: Success | Test: %s %s %s\n" "$count" "$success" "$fail" "$CAT" "$arg" "$file"
    else
      (( fail++ ))
    printf "Total: %2d | Success: %2d | Failed: %2d | This test: Fail | Test: %s %s %s\n" "$count" "$success" "$fail" "$CAT" "$arg" "$file"
    fi
  rm -f custom_cat_output.txt cat_output.txt
}

for file in "${test_files[@]}"; do
  testing "$file"
done

for test in "${tests[@]}"; do
  testing $test
done

echo
echo "SUCCESS: $success"
echo "FAILED: $fail"
