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

The code is in `src/`, grouped by job. Blood looks through every folder of the package, and all files share the namespace `crossmatch`, so a module can move to another folder without changing its code.

| Path | Job |
|---|---|
| `src/main.blood` | Commands |
| `src/agent/` | The three CLIs |
| `adapter`, `stream`, `crew` | Running them; reading their live output; models and usage |
| `team`, `queue` | Running several at once; the compiler queue |
| `persona`, `trust` | Roles per agent; holding back commands that a project brings |
| `src/git/` | `worktree`, `merge`, `diff`: worktrees, approved merges, diffs |
| `src/chat/` | Chats |
| `chat`, `store` | Shared chats and memory; task history in SQLite |
| `desk` | The worker behind the window |
| `share`, `notify` | Sending a page to the agents; desktop notifications |
| `src/project/` | The opened project |
| `project`, `adopt` | Opening projects; moving data from the old name |
| `setup`, `fit` | Preparing working folders; fit between chats |
| `atlas`, `preview` | The code map; the web preview |
| `src/window/` | What you see |
| `window`, `view`, `look` | State and actions; layout; colors and shared parts |
| `atlas_view`, `draft`, `caret`, `emoji` | The map; the message box and its caret; emoji |
| `frame`, `scale` | The window frame and icon; the Windows display scale |
| `screen`, `lang` | The terminal view; English and Indonesian text |
| `native/` | Small C parts: window frame and emoji drawing |

## Good places to start

- Emoji in the message box are still drawn by the UI library, without color.
- In diffs, the code font joins characters such as `->` and `==` into one symbol.
- The code map reads imports only for Python, JavaScript, TypeScript, C, and Rust.
- Only Linux x86-64 is tested. Reports from other systems are useful.
