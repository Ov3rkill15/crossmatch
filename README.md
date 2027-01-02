# Crossmatch

[![CI](../../actions/workflows/ci.yml/badge.svg)](../../actions/workflows/ci.yml)
[Baca dalam bahasa Indonesia](README.id.md)

Crossmatch runs Claude Code, Codex, and Antigravity CLI side by side in one desktop app. Each chat works in its own git worktree. While the agents work, Crossmatch merges every chat's unfinished changes in the background, checks the result with the compiler or a command you choose, and tells an agent when its change does not fit with another chat. It is written in [Blood](https://github.com/anomalyco/blood).

![Codex renames a function while Claude Code adds a call to the old name. Each change compiles, Crossmatch reports that the combination does not, and Claude Code adapts](docs/demo.gif)

Compiler calls from all agents go through one queue. With three copies of a project running `blood check`, `blood test`, and `blood build` at the same time (without real agents), the queue lowered peak RAM from about 4.0 GiB to 1.5 GiB. The price is time: 87 seconds instead of 61. Measured with `bench/antrean.sh` on one computer, three rounds.

Crossmatch is young, and Blood is pre-alpha. The interface is in English and Indonesian; switch in the title bar or with Ctrl+K.

## Install

### From a release

For Ubuntu 24.04 or a similar x86-64 Linux, WSL2 included. Download the archive from the [latest release](../../releases/latest), then:

```sh
sudo apt install git curl unzip libxcb1 libxcb-randr0 libwayland-client0 libxkbcommon0 libharfbuzz0b \
  libfontconfig1 libfreetype6 mesa-vulkan-drivers
tar -xzf crossmatch-0.1.0-linux-x86_64.tar.gz
cd crossmatch-0.1.0-linux-x86_64 && ./install.sh
```

The script installs to `~/.local` and, if needed, downloads [wgpu-native](https://github.com/gfx-rs/wgpu-native) to `/usr/local/lib` with sudo. You need Blood itself only for Blood projects.

### From source

You need Linux x86-64 (tested on Ubuntu 24.04 under WSL2) with `git`, `clang` 18 or newer, and `flock` (part of util-linux). Crossmatch is pinned to Blood **v0.0.28**, because Blood changes often.

```sh
sudo apt install clang git curl libxcb1-dev
curl -fsSL https://blood-lang.org/install.sh | sh -s -- --version 0.0.28
export PATH="$PATH:$HOME/.blood/bin"
```

Put Blood at the end of `PATH` as above, in `~/.profile` too. If it comes first, the login shell that some of the CLIs use skips the queue. Crossmatch warns you when that happens.

Then, in this repository:

```sh
blood test
blood build
install -Dm755 crossmatch ~/.local/bin/crossmatch
```

### Desktop app

`crossmatch gui` opens its own window, not a browser page. On Windows the window is shown through WSLg, which comes with WSL2. The other commands work without the display libraries. When you build from source, install Clang 19, the display libraries, and [wgpu-native](https://github.com/gfx-rs/wgpu-native) v29, then build again:

```sh
sudo apt install unzip clang-19 lld-19 libwayland-dev wayland-protocols libxcb1-dev libxcb-randr0-dev \
  libxkbcommon-dev libxkbcommon-x11-dev libfreetype-dev libharfbuzz-dev libfontconfig-dev libvulkan-dev \
  libdbus-1-dev mesa-vulkan-drivers
curl -fsSLO https://github.com/gfx-rs/wgpu-native/releases/download/v29.0.1.1/wgpu-linux-x86_64-release.zip
echo "95a4d90c071005a98d03eab348beaa6b07e16eb00d1dcdb9f8348f75eb97ec5a  wgpu-linux-x86_64-release.zip" | sha256sum -c
sudo unzip wgpu-linux-x86_64-release.zip 'include/*' 'lib/*.so' -d /usr/local
sudo ldconfig
BLOOD_CC=clang-19 blood build
install -Dm755 crossmatch ~/.local/bin/crossmatch
mkdir -p ~/.local/share/crossmatch/font && cp font/*.ttf ~/.local/share/crossmatch/font/
```

To open it from the Windows desktop, run `windows/pintasan.ps1` in PowerShell. The shortcut opens your last project without a terminal.

Colour emoji are drawn from the Windows emoji font when Crossmatch runs under WSL. On other systems, point `CROSSMATCH_EMOJI` to a scalable colour font; without one, emoji are shown as plain text.

### Agent CLIs

Install and sign in to the CLIs you want to use (`claude`, `codex`, `agy`). Crossmatch only runs their commands. It does not read or store tokens.

## Use

Run it inside a git repository that has at least one commit:

```sh
crossmatch gui
crossmatch run 600 codex login "Add a login feature" claude login-tests "Write tests for login"
crossmatch tui
crossmatch merge login
```

| Command | What it does |
|---|---|
| `ask AGENT SECONDS PROMPT` | Asks one agent in read-only mode |
| `run SECONDS AGENT TASK PROMPT ...` | Runs one or more tasks, at most three at a time |
| `gui` | Opens the window: give tasks, follow their status, reports, and changes, stop agents, then review and merge. Closing the window stops the agents started from it |
| `tui` | Lists tasks and their diffs, and lets you pick one to merge |
| `diff TASK` | Shows the changes of a task |
| `merge TASK` | Shows the changes, asks for approval, then merges them into the current branch |
| `remove TASK` | Deletes the worktree and branch of a merged task; git refuses if it is not merged |
| `log` | Shows the last 20 tasks |

`AGENT` is `claude`, `codex`, or `agy`. `SECONDS` is the time limit, from 1 to 3600. When it runs out, or when you press Ctrl-C, Crossmatch stops the agent and its child processes. Every task starts from the last commit, so an agent does not see another agent's work until it is merged.

## The window

- **Chat.** Mention agents with `@claude`, `@codex`, or `@agy`. Several agents in one message take turns and read the earlier answers. A plain chat needs no project; agents there only answer.
- **Shared memory.** Notes per project that every agent reads. Agents can suggest notes, and you decide.
- **Models and usage.** The model list and remaining quota come from each official CLI. For Antigravity they are read only after you use that agent or press **Check again**.
- **Fit between chats.** Runs by itself while agents work, for the six latest chats, without touching your branch or working folder. Chats that clash are marked with the error message. Blood projects use `blood check`. For any other language, set a command in the **Fit** tab, such as `cargo check` or `python3 -m pytest -q`; without one, only edits to the same lines are found. The command first has to pass on your main branch, and it is stopped after 5 minutes. An agent reads the message in its next `blood check` output, or at the start of its next turn in other projects.
- **Working folders ready to use.** A new chat folder has only the files in git. When you open a project, Crossmatch offers to copy its ignored `.env` files and to install dependencies once per chat, for example with `npm ci`. Nothing runs until you choose. Change it later in the **Fit** tab.
- **Live steps and notifications.** See what Claude Code and Codex are doing while they work, and get a desktop notification when a turn ends while the window is not in use. Antigravity's steps are not shown yet.
- **Web preview.** See the page an agent is building, captured again whenever its files change. It uses headless Edge or Chrome with an empty profile. Windows with WSL only for now.
- **Share a page.** Open a page in a browser with its own profile and send a picture of it to the agents with one press. They only see that picture, and can only answer in that turn. Windows with WSL only for now.
- **Persona per agent.** Give Claude Code, Codex, and Antigravity different roles in each project from the Agent panel. Each persona is sent only to its own agent, while the conversation and memory stay shared. Write `@all` to call all three at once; they take turns.
- **Code map.** Files and how they relate, the memory notes that mention them, and where chats clash. In Blood projects the relations come from the compiler; for Python, JavaScript, TypeScript, C, and Rust they come from import lines. Other files appear without links.

## Safety

- Agents may edit files without asking, but only through the CLIs' built-in modes: `acceptEdits` in Claude Code, `workspace-write` in Codex, and `accept-edits` with `--sandbox` in Antigravity. Modes that skip all permissions are not used.
- Worktrees keep work apart, but they are not a sandbox.
- A merge happens only after you type the task name in the terminal, or press the approve button in the window after a review, and only for the commit that was shown. Changes over 2,000 lines cannot be approved in the window, because they are not shown in full.
- Agents that work on a task may run `blood check` and `blood test` without asking. `blood test` runs code written by the agent, and Claude Code does not run in a sandbox, so use Crossmatch only in repositories you trust. Claude Code may also run the check command you set in the **Fit** tab, exactly as written. Other commands still follow each CLI's own permissions.
- The fit command you set runs by itself whenever a chat changes. If it runs tests or build scripts, it runs code written by the agents, without a sandbox. The command is stored in `~/.local/share/crossmatch`, never read from the repository, so a cloned project cannot bring its own.
- A project can carry hooks, MCP servers, and skills that Claude Code and Antigravity run without asking when they are started this way. Crossmatch shows those files when you open the project. Until you allow them, Claude Code runs without them and Antigravity's turns are refused. If a file changes, you are asked again. Codex ignores them by itself in projects you have not trusted in Codex.
- The setup command for working folders runs without a sandbox, and installing packages can run their scripts. A copied `.env` can be read by the agents. Your choice is stored in `~/.local/share/crossmatch`, never read from the repository.
- For a project on a Windows drive, new chats keep their working folder on the Linux disk, in `~/.local/share/crossmatch/folder-kerja`, because WSL reads Windows drives slowly. `.crossmatch/worktrees` in the project then holds links to them. Do not delete that data folder while a chat has unmerged work.
- The queue only covers `blood` calls that agents make through `PATH`. A compiler you start yourself, or one called by its full path, does not wait in the queue.

To report a vulnerability, see [SECURITY.md](SECURITY.md).

## Contributing

Pull requests and issues are welcome, in English or Indonesian. [CONTRIBUTING.md](CONTRIBUTING.md) explains the setup, the modules, and a few good places to start.

## Coming from Aorta

Crossmatch used to be called Aorta. Close the old Aorta window, then open the project with Crossmatch. The `.aorta` folder, `aorta/...` branches, and data in `~/.local/share/aorta` move to the new name, including history, memory, and worktrees.

## License

[MIT](LICENSE). The bundled fonts use the [SIL Open Font License](font/README.md).
