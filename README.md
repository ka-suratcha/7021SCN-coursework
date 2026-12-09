# 7021SCN Software Security coursework

This repository holds my portfolio for the 7021SCN Software Security coursework.
Each task has its own folder. Each folder has a `README.md` that lists its files and how to use them.

## Tasks

| Task | Folder | What it holds |
|---|---|---|
| A | [`task-a/`](task-a/) | A C program with a buffer overflow, the exploit, the evidence and the fixed program |
| B | [`task-b/`](task-b/) | A STRIDE threat model of an e-commerce website (Threat Dragon), with 26 threats and secure requirements |
| C | [`task-c/`](task-c/) | A Flask shop app with a GitHub Actions workflow that scans it with Semgrep. The evidence shows a red run (47 findings) and a green run (0 findings) |
| D | [`task-d/`](task-d/) | The original, unfixed web app, with two SQL injection attacks on the login route (authentication bypass and a UNION attack that extracts a password), found with Burp Suite Community Edition |
| E | [`task-e/`](task-e/) | The web app in a container, and a pipeline that makes a CycloneDX SBOM (Software Bill of Materials). The README maps it to NIST SSDF |

## How the folders are laid out

- Each task folder has a `README.md`. Start there.
- Screenshots, logs and exported files are the evidence. They are in `evidence/` (Task A), `docs/task-c-evidence/` (Task C), `docs/task-d-evidence/` (Task D) and `docs/task-e-evidence/` (Task E).
- Task B keeps its files in the task folder, because the files are the work.

## Report

The Word report is also kept at the root of this repository: 7021SCN-Coursework-Report.docx