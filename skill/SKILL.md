---
name: fleam
description: Find what fills a disk and free it with the `fleam` command. Use when a disk is full or nearly full (ENOSPC, "no space left on device"), when asked what takes up space or what is safe to delete, or before a job that needs many gigabytes.
---

# fleam

`fleam PATH --json` answers in milliseconds from a saved scan. The first scan takes seconds, on a large disk over a minute. Use it instead of `du` or `find`.

## Free space

1. **Look.** Run `fleam ~ --json`. When `disk` is far below `origin.volume.used`, the rest is outside `~`, so ask about `/` too. Done when you can say where the space is (`spots`, `apps_disk`, and `files` for the largest ones outside `junk`) and what comes back (`clean_frees`, and `junk` by kind, where `clean_frees` leaves out projects that somebody works in).
2. **Drill** into anything large you cannot explain: `fleam ls DIR --json`. `fleam grew ~ --max-age 0 --json` names the files and directories that grew since an earlier scan. That scan can be from any day, and `since_seconds` says how long ago it was. The answer is the error `no-baseline` when no saved scan is more than ten minutes old. The first time it saves one, so ask again later.
3. **Plan.** Run `fleam clean ~ --json`. Without `--yes` it deletes nothing. Rows with `"state": "ready"` would go. For every other `state`, `why` says why fleam leaves that row alone. `plan` is the ID of this plan. Each path with its own `--kind` and `--idle` keeps its own plan, so you can look at several before you delete. Projects changed in the last 14 days, or in as many as the setting `idle_days` says, have no row; `fleam junk ~ --json` lists them with their `idle_days`.
4. **Delete** with the same command plus `--yes --plan ID`, once the user has agreed to that plan. fleam then takes only what that plan listed, and leaves alone whatever changed since. With `"done": false` in the answer nothing was deleted: another plan took the place of yours, or nothing in it was ready. Show the user the new one, and do what `next` says. `plan` is `null` when nothing is ready or the disk is too full to save a plan. In the second case `--yes` alone deletes what is ready. For only some of its rows, add `--only ROW_PATH` for each. The others stay in the plan. A row that is `in-use` can go later, with a new plan. Report `frees` from this answer as what was deleted, and `origin.volume.avail` as what is free now. Do not subtract one `avail` from another, because other programs write in the meantime. Inside WSL, read "Windows and WSL" first.

If the plan frees too little, offer these to the user by name and size. Each can hold something they want:

- Kinds with `"safe": false`, such as `trash`, `model-cache` or `app-cache`. `--kind KIND` takes only that kind, in place of the safe ones. Repeat it for several. `back` in each row says what brings it back and what would be lost.
- Projects changed in the last 14 days. `--idle 0` includes them, and the project then needs a reinstall or a rebuild. `idle_days` in each row says for how long nobody changed its project, so the highest can go first.
- `fleam worktrees ~ --json`. It says what would be lost with each git worktree and deletes none. `worktree_frees` in the overview counts all of them, also those with work in them, and part of it can be in `junk` already. `remove` holds the command that removes one, and is there only when no work would be lost (`state` is `clean` or `unpushed`). Run it once the user has agreed. For every other `state`, give the user the `verdict` and let them decide. `uncommitted` counts files, `only_here` counts commits that are nowhere else, and `null` means that git did not say. `stale` names repositories that still list worktrees that are gone, each with the `prune` command that clears the list, or `null` when that would lose a worktree that was moved or commits that no branch has.
- Programs and games: `fleam apps DIR --idle 180 --json` lists what nobody opened for 180 days, on Linux only games of Steam. `unknown` counts what it leaves out because the system has no record of when it was opened. Without `--idle` those are in the list too, with `null` as `opened_days`. `remove` holds the command or address that uninstalls it. Never delete the folder of a program instead.
- Copies: `fleam copies DIR --json` compares every byte of files that take 10 MiB or more (`min_file`). Each group starts with the oldest file, and `wasted` is what the others take. Files with hard links are left out, and so are hidden folders, caches and the folders of programs, unless you give that folder as `DIR`.
- Large old files: `fleam files ~ --older 90 --skip-junk --json`. `--newer DAYS` lists those that changed lately, and `--ext mov` those of one type. `fleam types ~ --json` adds up large files by their ending (`ext`).
- Large things with a `fix`. `spots` and `files` say in `about` what a well-known folder or file is, such as the AI model that a file belongs to, and in `fix` how to make it smaller. The user runs it, because most need a setting or a restart.

To remove files and folders that no tool can make again, such as copies and old videos, use `fleam trash --move PATH... --json` once the user has agreed to them by name. Never use `rm` for those. `why` says what fleam refuses and what to do instead. `fleam trash --restore PATH... --json` puts them back, and `fleam trash --json` lists what is there. That space is free only when the trash is emptied, with `--kind trash` in a plan of its own, which nobody can undo.

When the user would rather choose, open the window: `fleam-window ~`, or `fleam-window.exe C:/`. It deletes nothing before the user confirms a list. `--find "videos >1gb >1y"` opens it on a search.

## Settings

`fleam settings --json` lists what the user has set for the command and the window, and what each setting takes. `fleam settings NAME VALUE` changes one, also in an open window, and `--reset` brings back its default. Change a setting only when the user asks for it.

`fleam update --json` asks GitHub for a newer version and lists what it changes. `state` is `available` when there is one. `--yes` installs it, in place of the command that runs; do that only when the user asks for it. `fleam changes --since VERSION --json` lists what changed after a version, without going online.

`keep` lists folders that fleam never deletes. `fleam settings keep DIR` adds one, and with `--remove` it takes one out. Never take one out, or delete what is in it another way, unless the user names that folder and says so.

## Read the numbers

- All sizes are bytes. Report `frees`, not `disk`, as what a deletion gives back. They differ when files have hard links elsewhere, as pnpm and uv packages do.
- Do not add up `frees` across rows. Two rows can share files. Use the total in the same answer (`frees`, `clean_frees`).
- `origin.source` is `saved`, `refreshed` or `measured`, `origin.age_seconds` is its age, and `origin.drift` is how many bytes more the disk has in use since, or less when it is negative. In the answer to `clean --yes` that is besides what it deleted. After you delete something without fleam, pass `--max-age 0`. `origin.unexplained` is how many bytes came into use that no change in the scanned folder explains. They are outside it, or in a file that grew in place. `--full` finds only the second, and helps when a number looks wrong.
- `unreadable` and `skipped_mounts` in `origin` are left out of the totals. `unseen` is space in use that no readable file accounts for, or 0 for less than a whole drive.
- `origin.root` is the scanned folder, which can be above `path`. `sorts` splits `path` by what it is for, such as `Games` or `Projects`.
- `elsewhere` is what no row of `spots` covers. `here` in `ls` is what sits directly in that directory. `more`, `more_dirs` and `more_files` count what an answer left out, and `--top N` lists more. `small_files` counts the files under 256 KiB, which fleam never names. List such a folder yourself. `entries` counts the folder too.

Exit codes: 0 for an answer, also when `clean` or `trash` skipped rows; 1 when fleam could not answer; 2 for a wrong option. For 1 and 2, `--json` prints `error`, a word such as `not-found`, `denied` or `no-baseline`, and `message`.

## Windows and WSL

Use `fleam.exe C:/ --json` for Windows drives, also from WSL, where `/mnt/c` is about 70 times slower. Scan the whole drive, because a scan of one folder can overstate `frees`.

When `unseen` is large, `fleam.exe --admin C:/ --json` counts those files too. Windows then shows the user a permission question, so ask them first and do not run it when nobody is at the screen. If they decline, the command fails.

WSL and Docker keep their files in a `.vhdx` file on C:, which grows and, unless it is sparse, never shrinks by itself. So C: is the real limit, whatever `avail` says inside WSL, and space freed inside comes back to C: only after somebody compacts that file. The gain is its size in `fleam.exe files C:/ --json` less `origin.volume.used` of `fleam ~ --json`. Compacting needs administrator rights and stops everything in WSL, so give the user this command for a PowerShell with administrator rights: `wsl --shutdown; 'select vdisk file="FILE"', 'attach vdisk readonly', 'compact vdisk', 'detach vdisk' | diskpart`. In `fleam-window.exe`, the disk has stripes over the unused part and "Compact…" copies the same command.
