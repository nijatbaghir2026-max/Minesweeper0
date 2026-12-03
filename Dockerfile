FROM gcc:latest
WORKDIR /app
COPY minesweeper_odds.c .
RUN gcc minesweeper_odds.c -o minesweeper_odds -lm
ENTRYPOINT ["./minesweeper_odds"]