# Activity Selection — Greedy Algorithm Visualizer

A web-based visualizer for the **Activity Selection Problem** using the Greedy Algorithm. The algorithm runs as a real **compiled C program** on a local Python server, with results rendered live in the browser.

---

## What It Does

Given a list of activities with start and finish times, the greedy algorithm selects the **maximum number of non-overlapping activities** — a classic problem in Design and Analysis of Algorithms (DAA).

- Add custom activities or load sample data
- The C backend sorts by finish time and greedily selects activities
- Results shown as a table, timeline view, and step-by-step trace

---

## Tech Stack

| Layer | Technology |
|-------|------------|
| Algorithm | C (compiled with GCC) |
| Backend | Python 3 (`http.server`, `subprocess`) |
| Frontend | HTML, CSS, Vanilla JavaScript |
| Communication | JSON over HTTP (REST API) |

---

## Project Structure

```
activity-selection-algorithm/
├── activity_selection.c   # Core algorithm in C (5-member division)
├── server.py              # Python server — compiles C and serves frontend
├── index.html             # Browser UI with timeline visualizer
├── README.md
└── .gitignore
```

---

## How to Run

### Prerequisites
- [GCC](https://gcc.gnu.org/) — C compiler
- [Python 3](https://www.python.org/) — no extra packages needed

### Steps

```bash
# 1. Clone the repository
git clone https://github.com/iaryanshrivastava-jpg/activity-selection-algorithm.git
cd activity-selection-algorithm

# 2. Start the server (auto-compiles the C program)
python server.py

# 3. Open in browser
http://localhost:8000
```

> The server auto-compiles `activity_selection.c` into a binary called `scheduler` on first run.

---

## Algorithm Details

**Problem:** Given `n` activities with start time `s[i]` and finish time `f[i]`, select the maximum subset of non-overlapping activities.

**Greedy Strategy:**
1. Sort all activities by finish time — `O(n log n)`
2. Always pick the activity that finishes earliest
3. Skip any activity that overlaps with the last selected one

**Complexity:**
- Time: `O(n log n)` — dominated by sorting
- Space: `O(n)`

**Correctness (Exchange Argument):**  
Replacing any selected activity with a later-finishing one can only reduce future options — never improve them. The greedy choice is always optimal.

---

## C Code Division (Group Project)

| Member | Responsibility |
|--------|---------------|
| Member 1 | `Activity` struct, JSON parser, stdin reader |
| Member 2 | Bubble sort by finish time |
| Member 3 | Greedy selection logic (`greedySelect`) |
| Member 4 | JSON response builder |
| Member 5 | `main()`, stdin/stdout, server I/O flow |

---

## Architecture

```
Browser → POST /run (JSON)
        → Python server (server.py)
        → stdin → C binary (scheduler)
        → stdout → Python server
        → HTTP response → Browser renders results
```

---

## Screenshots

> Add screenshots of the UI here after running the project.

---

## Author

**Aryan Kumar Shrivastav**  
B.Tech CSE — CV Raman Global University, Bhubaneswar  
[GitHub](https://github.com/iaryanshrivastava-jpg) · [LinkedIn](https://linkedin.com/in/aryan-kumar-shrivastav-a70605317)

---

## License

This project was built as part of a DAA (Design and Analysis of Algorithms) lab assignment.
