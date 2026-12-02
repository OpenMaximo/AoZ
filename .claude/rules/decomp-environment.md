# Workers: environment and context

- `fncmp.py` compiles through the `tools/ccd.py` spool, so it runs inside the sandbox; a compile under load takes up to a minute.
- Run every command in the foreground. A command moves to the background after 120 s, so check at most two FUNCTION tags per command. Background jobs, sleeps and monitors outlive the report.
- `wc`, `cat`, `xargs` and `grep` with no file list wait on stdin: pass `< /dev/null`.
- Stay under 100k tokens: read source by `grep -n` plus Read of at most 60 lines, `draft.py | head -60`, `disasm.py | head -90`, never whole files.
- A context summary gets a text-only reply; work resumes with tool calls after it.
