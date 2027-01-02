# Contributing to Crossmatch

Thanks for helping. Issues and pull requests are welcome in English or Indonesian (bahasa Indonesia juga boleh).

## Set up

Install Blood v0.0.28 and the packages listed in the [README](README.md#install). You do not need any agent CLI or account to build Crossmatch or run its tests. You need the desktop packages only if you work on the window.

Before you open a pull request, run the same commands as CI:

```sh
blood check
blood lint
blood test
blood build
```

`blood lint` may print advice. It only has to exit without an error.

## Pull requests

1. Fork the repository and make a branch from `main`.
2. Keep one change per pull request, and add a test when behavior changes. Tests live next to the module, in `<module>_tests.blood`.
3. For a visible change, open the window with `blood build && ./crossmatch gui` and add a screenshot.
4. Say in the description what you tested by hand.

For a large change, open an issue first so we can agree on the direction. The maintainer reviews every pull request and is the only one who merges to `main`.

Comments and test names are in Indonesian. Text for the user is written in both languages, `t("Simpan", "Save")`. If you do not write Indonesian, use English and say so in the pull request; the maintainer can translate.

## Rules that do not change

- Call only the official CLIs, unmodified. Never read, copy, or store their tokens, and never call their servers directly.
- Never use the modes that skip all permissions, and never turn off a CLI's sandbox.
- Nothing is merged into a user's branch without their approval of the exact commit shown.
- Blood is pre-alpha and changes often. Look up an API with `blood show` or `blood guide` instead of guessing.

## Modules

| File | Job |
|---|---|
| `main.blood` | Commands |
| `adapter.blood`, `crew.blood` | Running the three CLIs; reading models and usage |
| `worktree.blood`, `merge.blood`, `diff.blood` | Git worktrees, approved merges, diffs |
| `queue.blood` | The compiler queue |
| `store.blood`, `team.blood` | Task history in SQLite; running several agents |
| `chat.blood`, `desk.blood` | Shared chats; the worker behind the window |
| `fit.blood`, `atlas.blood` | Fit between chats; the code map |
| `window.blood`, `view.blood`, `look.blood`, `atlas_view.blood`, `emoji.blood`, `draft.blood` | The window |
| `screen.blood` | The terminal view |
| `lang.blood` | English and Indonesian text |
| `project.blood`, `adopt.blood` | Opening projects; moving data from the old name |
| `native/` | Small C parts: window frame and emoji drawing |

## Good places to start

- Emoji in the message box are still drawn by the UI library, without color.
- In diffs, the code font joins characters such as `->` and `==` into one symbol.
- The code map reads imports only for Python, JavaScript, TypeScript, C, and Rust.
- Only Linux x86-64 is tested. Reports from other systems are useful.
