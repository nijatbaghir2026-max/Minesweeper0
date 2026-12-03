#!/bin/bash
set -e

docker build -t minesweeper-app .

python3 server.py &
SERVER_PID=$!
trap "kill $SERVER_PID 2>/dev/null || true" EXIT

sleep 2

curl -s http://localhost:8000/ | grep -q "Minesweeper Odds Calculator"
echo "Web Test 1 (Home page HTML) passed!"

curl -s "http://localhost:8000/calculate?total_cells=10&mines=2&clicks=3&reshuffle=0" | grep -q "46.67%"
echo "Web Test 2 (Calculation endpoint) passed!"

STATUS_CODE=$(curl -s -o /dev/null -w "%{http_code}" "http://localhost:8000/calculate?total_cells=10&mines=20&clicks=3&reshuffle=0")
if [ "$STATUS_CODE" -eq 400 ]; then
    echo "Web Test 3 (Error status 400 handling) passed!"
else
    echo "Web Test 3 failed: expected 400, got $STATUS_CODE"
    exit 1
fi

echo "All Web tests passed successfully!"
