# Task E: Compliance and Supply Chain (SBOM)

This folder shows how the web app is built as a container and how a Software Bill of Materials (SBOM) is made for it by a pipeline.

## Files

| Path | What it is |
|---|---|
| `app.py`, `init_db.py`, `schema.sql`, `templates/`, `static/` | The Flask shop app |
| `requirements.txt` | Flask pinned to 3.1.3 |
| `Dockerfile` | `python:3.12-slim`, runs as the non-root user `secureuser`, listens on port 8080 |
| `.dockerignore` | Keeps `.git`, `.github` and local files out of the image |
| `.github/workflows/generate-sbom.yml` | The pipeline that builds the image and makes the SBOM |
| `docs/task-e-evidence/` | The SBOM, the run log and six screenshots |

## How the SBOM is made

1. The workflow runs on every push and pull request to `main`.
2. It builds the image from the `Dockerfile`.
3. Anchore Syft scans the built image and writes `sbom.json` in CycloneDX JSON.
4. `actions/upload-artifact` saves it as the artifact `cyclonedx-sbom`.

The run is green and takes about 30 seconds. The Syft action also uploads its own copy of the file as `temp-target_latest.cyclonedx.json`. This is the default of the action. I use `cyclonedx-sbom`.

## What the SBOM shows

Checked in `docs/task-e-evidence/sbom.json`:

- Format: CycloneDX 1.6, made by Syft 1.42.3 in the pipeline.
- 2,776 components: 2,673 files, 95 libraries, 7 applications and 1 operating system.
- `flask 3.1.3` is listed, as pinned. Its dependencies are listed too: werkzeug 3.1.9, jinja2 3.1.6, markupsafe 3.0.4, itsdangerous 2.2.0, click 8.5.1 and blinker 1.9.0.
- Screenshots `task-e-04`, `task-e-05` and `task-e-06` show the flask, werkzeug and jinja2 blocks in `sbom.json`.

I wrote one line of requirements. The SBOM shows many more components. This is the supply chain risk I inherit.

## How this supports NIST SSDF

The NIST Secure Software Development Framework (SP 800-218) groups secure practices into families (NIST, 2022). The pipeline and the SBOM map to three of them.

| SSDF practice | What it asks for | How this work meets it |
|---|---|---|
| **PS.1** Protect the software | Protect all code from unauthorised access and tampering | The image is built only by `generate-sbom.yml` on a fresh GitHub Actions runner (`on: push`, `runs-on: ubuntu-latest`), not on a local machine. The build is triggered by version-controlled commits, so no one can tamper with it by hand. This is a clean-room build. |
| **PW.4** Produce well-secured software | Keep provenance data for every component of a release | `sbom.json` (CycloneDX) lists all 2,776 components, including nested libraries such as werkzeug and jinja2 behind the one line `flask==3.1.3`. The pipeline records the exact version of each on every build. |
| **RV.1** Respond to vulnerabilities | Find and confirm vulnerabilities on an ongoing basis | The SBOM is written as machine-readable CycloneDX JSON, not a PDF. A tool such as Trivy can read it and check every component against new CVE lists automatically, so monitoring can continue after release. |

## Limits

- The SBOM describes the image that the pipeline builds. The image in GHCR (`my-flask-app:v1`) was built by hand earlier, before `.dockerignore`. It is not the same image.
- Versions are not pinned for the actions (`@v4`, `@v0`) or for Syft. The pipeline used Syft 1.42.3. My manual test in Codespaces used 1.57.2. The results were similar, but this can change over time.
- No vulnerability scan and no signing. An SBOM lists what is inside. It does not say if a component is safe or if the file was changed.
- `.dockerignore` removed `.git` and other files from the image. The image size did not change (199MB), because the base image is most of it.

## Sources

- NIST. (2022). *Secure Software Development Framework (SSDF) version 1.1: Recommendations for mitigating the risk of software vulnerabilities* (SP 800-218). https://doi.org/10.6028/NIST.SP.800-218
