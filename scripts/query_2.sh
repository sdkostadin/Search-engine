#!/bin/bash
set -e

curl -X POST http://localhost:8080/search \
    -H "Content-Type: application/json" \
    -d @examples/query_2.json
echo ""
