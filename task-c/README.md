# Task C: Automated Security Testing (SAST in CI)

This folder has a small Flask shop app and a GitHub Actions workflow.
The workflow scans the code with Semgrep (Semgrep, n.d.) on every push and pull request.

## Files

| Path | What it is |
|---|---|
| `.github/workflows/semgrep-sast.yml` | The pipeline. It runs `semgrep scan --config p/owasp-top-ten --error`, a ruleset based on the OWASP Top 10 (OWASP Foundation, 2021). The `--error` flag makes the run fail if there is any finding |
| `app.py`, `init_db.py`, `schema.sql`, `templates/`, `static/` | The Flask app, after the fixes (the current `main`) |
| `README.txt` | The original lab instructions to run the app |
| `docs/task-c-evidence/` | Screenshots, logs and the triage table. Its own `README.md` lists every file |

## How to run the app

Needs Python 3 and Flask.

```bash
python init_db.py
pip install flask
flask run
```

Then open http://127.0.0.1:5000/.

## What the evidence shows

| Run | Result | Meaning |
|---|---|---|
| Run 1 | Green, but no scan | The old Semgrep action crashed and still reported success |
| Run 2 | Red, 47 findings | The current Semgrep scan found problems (evidence 1) |
| Run 3 | Green, 0 findings | After the fixes and the merge into `main` (evidence 2) |

The triage table `docs/task-c-evidence/task-c-triage-table.md` sorts the 47 findings into true positives, false positives and duplicates. It also names the commit that fixed each group.

## Limits

- **Silent failure.** Run 1 was green but did not scan. A green build does not prove that the code is safe.
- **Duplicates.** 20 of the 47 findings come from a Django rule that reports the same Flask queries again. Raw counts overstate the problems.
- **False positives.** Four findings are suppressed with a reason. The tool cannot see that Flask's `<int:product_id>` only allows whole numbers.
- **Not pinned.** The Semgrep version and the rules are not pinned. A later version could give a different result.
- **Code only.** Semgrep reads the source code. It does not run the app, so it cannot find problems that only show when the app runs (general view, not from the files).

## Sources

- Semgrep. (n.d.). *Semgrep*. https://semgrep.dev
- OWASP Foundation. (2021). *OWASP Top 10*. https://owasp.org/www-project-top-ten/
