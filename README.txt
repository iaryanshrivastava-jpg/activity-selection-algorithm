=============================================================
  ACTIVITY SELECTION — GREEDY ALGORITHM
  Group Project | 5 Members | C Backend + HTML Frontend
=============================================================

FOLDER CONTENTS:
  activity_selection.c  — C backend (greedy algorithm)
  server.py             — Python server (compiles & runs C)
  index.html            — Browser frontend (UI)
  README.txt            — This file

-------------------------------------------------------------
HOW TO RUN (3 steps)
-------------------------------------------------------------

STEP 1 — Make sure you have these installed:
  - GCC (C compiler)
      Windows : Install MinGW  → https://www.mingw-w64.org
      Mac     : xcode-select --install
      Linux   : sudo apt install gcc
  - Python 3 (usually pre-installed)
      Check   : python --version  OR  python3 --version

STEP 2 — Put all 3 files in the same folder:
  activity_selection.c
  server.py
  index.html

STEP 3 — Open a terminal in that folder and run:
  python server.py
    OR
  python3 server.py

  You will see:
    [*] Compiling activity_selection.c ...
    [✔] Compiled successfully → ./scheduler
    ====================================================
      Activity Selection Server — Running!
      Open in browser: http://localhost:8000
    ====================================================

STEP 4 — Open your browser and go to:
  http://localhost:8000

-------------------------------------------------------------
HOW IT WORKS
-------------------------------------------------------------

  Browser (index.html)
      |
      |  POST /run  [JSON array of activities]
      v
  Python server (server.py)
      |
      |  Passes JSON to stdin of compiled C binary
      v
  C Program (activity_selection.c → ./scheduler)
      |
      |  Runs greedy algorithm, prints JSON to stdout
      v
  Python server
      |
      |  Returns C output as HTTP response
      v
  Browser renders results (timeline, table, step trace)

-------------------------------------------------------------
MEMBER CODE DIVISION
-------------------------------------------------------------

  Member 1 — Data Structure & JSON Input Parser
             (Activity struct, parseActivities())

  Member 2 — Sorting by Finish Time
             (sortByFinishTime() — bubble sort)

  Member 3 — Greedy Algorithm Core
             (greedySelect() — O(n) selection)

  Member 4 — JSON Output Builder
             (buildJSON(), jsonEscape())

  Member 5 — Main Function & Server I/O
             (main(), stdin reader, flow control)

-------------------------------------------------------------
TO STOP THE SERVER
-------------------------------------------------------------
  Press Ctrl+C in the terminal.

=============================================================
