#!/bin/bash
# Generates random bytes and prints them in C++ array initializer format.

BYTES=$(od -An -tx1 -N16 /dev/urandom | tr -d ' \n')

result="{"
for i in $(seq 0 2 30); do
  result+="0x${BYTES:$i:2}"
  if [ "$i" -lt 30 ]; then
    result+=", "
  fi
done
result+="}"

echo "$result"
