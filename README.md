# Minesweeper Survival Odds Calculator (Docker, Kubernetes & CI/CD)

## Project Overview
This project implements a probability calculator for the classic **Minesweeper** game written in **C** (`minesweeper_odds.c`), containerized with **Docker**, exposed via a **Python** web interface (`server.py` & `index.html`), orchestrated with **Kubernetes**, and automatically tested using **GitHub Actions**.

### Mathematical Model
Given a board of $N$ total closed cells, $M$ hidden mines, and $K$ consecutive clicks, the program computes the player's **Survival Probability** and **Explosion Risk** under two game modes:
* **Standard Mode (`reshuffle = 0`):** Mines stay in place after each safe click (sampling without replacement):
  $$P(\text{survival}) = \prod_{i=0}^{K-1} \frac{N - M - i}{N - i}$$
  *(If $K > N - M$, survival probability is $0.00\%$).*
* **Reshuffle Mode (`reshuffle = 1`):** Mines are randomly redistributed after every safe click (independent trials):
  $$P(\text{survival}) = \left(1 - \frac{M}{N}\right)^K$$

---

## Repository Structure
* `minesweeper_odds.c` — Core C program calculating survival probabilities and validating CLI arguments.
* `Dockerfile` — Builds a Linux container compiling `minesweeper_odds.c` with `gcc` and `-lm`.
* `index.html` — Web form allowing users to input board parameters and choose the game mode.
* `server.py` — Lightweight Python HTTP server connecting the web form to the Docker container.
* `test.sh` — Automated Bash test suite verifying normal cases, edge cases, and error handling of the C/Docker container.
* `test-web.sh` — Automated end-to-end test suite verifying HTTP responses (`200 OK` and `400 Bad Request`) of the web server.
* `Job.yaml` — Kubernetes `Job` manifest for running a single probability calculation.
* `CronJob.yaml` — Kubernetes `CronJob` manifest for scheduled hourly calculations.
* `.github/workflows/ci.yml` — GitHub Actions workflow running `test.sh` on every push.
* `.github/workflows/ci-website.yml` — GitHub Actions workflow running `test-web.sh` on every push.
* `.gitignore` — Excludes compiled binaries (`*.exe`, `minesweeper_odds`).
* `README.md` — Project documentation and usage guide.

---

## How to Run

### 1. Build and Run with Docker
```bash
docker build -t minesweeper-app .
docker run --rm minesweeper-app <total_cells> <mines> <clicks> <reshuffle: 0|1>
```
**Example:**
```bash
docker run --rm minesweeper-app 10 2 3 0
# Output:
# Survival Probability: 46.67%
# Explosion Probability: 53.33%
```

### 2. Run the Web Interface
Make sure the Docker image `minesweeper-app` is built, then start the Python server:
```bash
python3 server.py
```
Open `http://localhost:8000` in your browser, enter the game parameters, and click **Calculate Survival Odds**.

### 3. Run Automated Tests
```bash
chmod +x test.sh test-web.sh
./test.sh
./test-web.sh
```

### 4. Deploy to Kubernetes
```bash
kubectl apply -f Job.yaml
kubectl apply -f CronJob.yaml
```

---

## Academic Integrity & AI Acknowledgement
In accordance with Constructor University's Code of Academic Integrity:
* The project idea (`minesweeper_odds.c`) and implementation were written individually by the author.
* An AI assistant was used as a learning tutor to explain DevOps concepts (Docker, Kubernetes YAML syntax, GitHub Actions CI workflows, and `stdout`/`stderr` handling) and help debug syntax issues during development.
