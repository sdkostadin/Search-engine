#!/bin/bash
set -e

for file in examples/example_*.json
do
    echo "Loading $file"
    curl -X POST http://localhost:8080/post \
        -H "Content-Type: application/json" \
        -d @$file
    echo ""
done
