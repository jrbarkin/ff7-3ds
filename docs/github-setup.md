# GitHub repository setup

What the owner sets when creating `jrbarkin/ff7-3ds`. Nothing here is done automatically.

## Before the first push

1. Run `python3 tools/publication_scan.py --history`, `python3 tools/doc_check.py` and
   `python3 tools/ci_selftests.py`; all must pass.
2. Create the repository empty (no README, license or `.gitignore`; the repository has them). Visibility public.
3. Push `main`, then check that the `ci` workflow is green before announcing anything.

## About box

- **Description**: `Native Nintendo 3DS port of Final Fantasy VII, built on the reconstructed PC source (ff7-pc-decomp). Not an emulator. Bring your own Steam copy.`
- **Website**: leave empty (or the releases page).
- **Topics**: `nintendo-3ds`, `3ds-homebrew`, `homebrew`, `final-fantasy-vii`, `ff7`, `decompilation`, `port`,
  `devkitpro`, `libctru`, `citro3d`, `gpl-3`.

## Social preview

Settings, General, Social preview: none for now (leave GitHub's default).

## Features

- **Issues**: on (the templates in `.github/ISSUE_TEMPLATE` turn blank issues off).
- **Wiki**: off (the documentation is in `docs/`).
- **Projects**: off.
- **Discussions**: optional. Turn them on if questions about setup start to crowd the issue tracker, and add a
  link to `.github/ISSUE_TEMPLATE/config.yml`.
- **Sponsorships**: nothing configured (no `FUNDING.yml`).

## Branch protection (`main`)

Settings, Branches, add a rule for `main`:

- Require a pull request before merging (optional while the project has one maintainer).
- Require status checks to pass before merging: `build (devkitARM container)` and `checks (no game data)` (the
  `ci` workflow's two jobs), and require the branch to be up to date.
- Block force pushes and deletion.

## Actions

- Settings, Actions, General: allow GitHub Actions and read-only default `GITHUB_TOKEN` permissions (the workflows
  ask for what they need; only the release job asks for `contents: write`).
- The workflows pin every action by commit SHA; `.github/dependabot.yml` opens weekly pull requests to update them.

## Security

- Settings, Code security: enable private vulnerability reporting (SECURITY.md sends reporters there), the
  dependency graph and Dependabot alerts.

## Releases

Follow [releasing.md](releasing.md). The first release in this repository's history is `v0.1.0-alpha.5`.
