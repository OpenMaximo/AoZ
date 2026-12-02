# Workers: ownership

The coordinator verifies, builds and commits. A worker subagent edits only the files its job names and leaves results the coordinator can check.

- A job names the files a worker owns (`src/game/<File>.cpp` and its `.h`); a fix that needs any other file goes into the report.
- No commits, no `ninja`, no edits under `tools/`, `config/` or `include/`. Tool bugs and permission denials go into the report, not worked around.
- Scratch goes in `src/scratch/<job-id>/`. A brute-force script writes only copies there, never under `src/game`, and finishes before the report.
- Write files with a file tool or a quoted heredoc (`cat > F <<'EOF'`); a bare `cat > F` waits on the terminal and hangs.
- Score a copy with `fncmp.py -q --as src/game/<File>.cpp COPY 0xADDR`: register allocation follows source and object path lengths, so without `--as` a copy can MATCH code the link rejects.
- At the end, `.venv/bin/python tools/claimed.py < /dev/null` prints nothing.
