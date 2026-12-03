#!/bin/bash
set -e
docker build -t minesweeper-app .

OUTPUT=$(docker run --rm minesweeper-app 10 2 3 0)
echo "$OUTPUT" | grep -q "46.67%"
echo "Test 1 (Standard Mode) passed!"

OUTPUT=$(docker run --rm minesweeper-app 10 2 3 1)
echo "$OUTPUT" | grep -q "51.20%"
echo "Test 2 (Reshuffle mode) passed!"

OUTPUT=$(docker run --rm minesweeper-app 10 8 5 0)
echo "$OUTPUT" | grep -q "0.00%"
echo "Test 3 (Edge case: too many clicks) passed!"

if docker run --rm minesweeper-app 10 15 2 0; then
    echo "Test 4 failed; expected error for mines > total_cells"
    exit 1
else
    echo "Test 4 (Invalid input handling) passed!"
fi

echo "All C/Docker tests passed successfully!"