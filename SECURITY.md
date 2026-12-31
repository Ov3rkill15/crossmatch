# Security

Crossmatch starts coding agents that can change files, so please report security problems privately.

Open the repository's **Security** tab and choose **Report a vulnerability**. Do not put the details in a public issue. If that button is missing, open an issue that says only that you have a security report, and the maintainer will arrange a private channel.

Useful details: the Crossmatch commit, the Blood version, which CLI was involved, and the steps to reproduce it. Never include tokens or other credentials.

Only the latest commit on `main` gets fixes.

Examples of what counts: a merge without approval, an agent that gets more permission than the [README](README.md#safety) describes, writes outside the worktree caused by Crossmatch, or a leak of credentials.
