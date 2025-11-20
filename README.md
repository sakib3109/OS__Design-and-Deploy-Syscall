# Operating Systems — Lab 2

## Overview
This repository contains the materials and source code for Lab 2 of the Operating Systems course. The lab focuses on (describe the lab objective briefly, e.g., process creation/management, inter-process communication, scheduling experiments, etc.). Follow the instructions below to build, run, and submit your work.

## Prerequisites
-  Linux / WSL with:
  - GCC (gcc/g++)
  - make (optional but recommended)
  - A text editor or IDE (VS Code, etc.)
- Basic knowledge of C/C++ and the command line.
- Lab instructions/handout provided by the instructor.

## Repository layout
- src/            — source code for the lab exercises
- bin/            — compiled binaries (ignored by VCS)
- docs/           — lab handout, notes, diagrams
- scripts/        — helper scripts for building or testing
- Makefile        — build helper (if present)
- README.md       — this file

(Adjust the list to match actual files in your working set.)

## Setup
1. Open a terminal in the project folder:
   - Windows: PowerShell or Command Prompt
   - Linux/WSL/macOS: bash/zsh
2. If using make:
   - Run: make
   - Binaries will be produced in bin/ or as specified in the Makefile
3. Manual compile (example C program):
   - cd src
   - gcc -o ../bin/myprog myprog.c

## Build & Run examples
- Build all:
  - make
- Build a single program:
  - gcc -o bin/program src/program.c
- Run:
  - ./bin/program [args]
- Example:
  - ./bin/scheduler input.txt

Include command-line examples specific to your lab programs and expected output snippets here.

## Lab tasks & deliverables
1. Implement the functions specified in the lab handout (list the main tasks: e.g., implement fork/exec demo, implement scheduling simulator, IPC via pipes).
2. Provide test cases and sample inputs in the tests/ or docs/ folder.
3. Deliverables:
   - Source code in src/
   - A short report (docs/report.pdf or docs/report.md) describing:
     - Approach
     - Test results and sample outputs
     - Observations and conclusions
   - A Makefile (if not already present)

## Submission instructions
- Package files:
  - Create a zip or tar.gz named: <studentID>_Lab2.zip (or follow instructor's naming rules)
  - Include src/, docs/, Makefile, and any scripts
- Submit via the course LMS or as instructed by the TA.
- Late/format rules: follow the course/TA policy.

## Grading checklist
- Code compiles and runs: 30%
- Correctness of implementations: 40%
- Report clarity and test coverage: 20%
- Code quality and comments: 10%

Adjust percentages according to instructor rubric.

## Troubleshooting
- Permission errors: ensure execute permissions for binaries (`chmod +x bin/*` on Unix).
- Missing header or library errors: verify development tools are installed (build-essential on Debian/Ubuntu).
- If a program crashes, run under gdb or add print/debug logs.

## References
- Course lab handout (docs/)
- Man pages: `man fork`, `man exec`, `man pthread_create` (for Unix)
- Recommended reading: Tanenbaum — Modern Operating Systems (select chapters)

## Contact / Notes
- For issues, ask your TA or open an issue in the repo (if used).
- Document any deviations from the lab handout in docs/README-changes.md.

