# The fleam manual

fleam shows what fills a disk, tells you which directories a tool can rebuild, and deletes those when you say so. It is written in [Blood](https://blood-lang.org) and comes as two programs:

- `fleam` is a command that prints text for people and one JSON document for scripts and agents.
- `fleam-window` shows the same numbers as a map of the disk, with your photos and videos on it, beside a list of what can go. It is drawn with Rune, Blood's UI toolkit.

![The window: a map of a home folder, with games, videos and projects as rectangles, beside the list of what can go](window.png)

Neither program needs a runtime or an installer. Both work without administrator rights. On Windows they can use those rights to see more of the drive.

```console
$ fleam ~                    # what fills it, what can go, the largest files
$ fleam ls ~/projects        # one directory, largest first
$ fleam files ~ --older 90   # large files nobody changed for 90 days
$ fleam files ~ --ext mp4    # large files of one type
$ fleam types ~              # large files by type, the type with the most bytes first
$ fleam junk ~               # directories of 1 MiB and more that something can rebuild
$ fleam apps C:/ --idle 180  # programs and games nobody opened for 180 days
$ fleam copies ~             # files of 10 MiB and more that hold the same bytes
$ fleam worktrees ~          # git worktrees, and what would be lost with each
$ fleam grew ~               # files and directories that grew since an earlier scan
$ fleam clean ~              # the plan: what would go, and what it frees
$ fleam clean ~ --yes        # deletes what the last plan lists
$ fleam trash                # what is in the trash, or in the Recycle Bin
$ fleam trash --move FILE    # moves files and folders there
$ fleam trash --restore FILE # puts them back
$ fleam settings             # the settings of both programs
$ fleam update               # whether there is a newer version, and what it changes
$ fleam changes              # what each version changed
```

Add `--json` to any of them. `fleam --help` lists the commands, and `fleam clean --help` the options of one of them.

The exit code is 0 when fleam answered, 1 when it could not and 2 for a wrong option. With `--json`, a failure is an answer of its own on standard output, such as `{"error":"not-found","message":"no such directory: /old"}`. `error` is `not-found`, `not-a-directory`, `not-text` for a path that is not UTF-8, `denied`, `declined` or `no-admin-scan` for a scan as administrator that did not happen, `no-baseline` when `fleam grew` has no earlier scan, `no-update` when `fleam update` did not get a new version, `not-valid` for a value that does not fit, `system` or `usage`.

fleam knows some large folders and files by name, such as `pagefile.sys`, WSL disks and Steam games. It says what each one is and, where there is a safe way, how to make it smaller.

## The window

The bar at the top is the whole disk, split by what the space is for. Below it, the map is on the left and a panel is on the right. A narrow window puts the panel under the map. Drag the edge between them, or press "More columns" for a wide panel with dates and item counts.

| Tab | What it shows |
| --- | --- |
| Clean up | how much is safe to free, and below it the large things that only you can judge, such as old files, duplicates and what is new this week |
| Browse | every folder as a tree, the large files, and the bytes each file type takes |
| Apps | installed programs and games, and when you last opened them; on Linux this tab is called Games and lists those of Steam |

`M`, or the button beside the search, puts the map below the list, across the whole window. The list then has a line for each thing, with what it is, a bar for its share of the folder around it, its size and its date. The bars start further to the right with each folder you open. The place beside the list says what helps to decide about the thing you picked or point at: whether it is safe to delete, how it comes back, and the largest things in it. While nothing is picked it lists the file types in the folder, and a click on one lists its files. Drag the edge above the map to give either of them more room, or double-click it for the usual height. Press `M` again to put the map back. A narrow window keeps its one layout.

The amounts under "Pick for me" on the first tab select only as much as you need. They take the safest things first, and nothing that you would have to download again. A clock on an amount says that part of it is in use lately. Point at any amount that takes more than the safe files, and fleam says how much more.

The map and the lists follow each other. Rest the pointer on a row and its place on the map lights up. Click a rectangle and the tree opens down to it. Point at a type and every file of that type stands out. A folder has the color of the kind that takes most of its space. The icons above the map, or `L`, color it by age instead, or by what grew since an earlier scan.

A search, a filter of a list, and a click on a kind or an age above the map all dim what does not match. A kind or an age also filters the list in Files. "Only these" (`S`) then makes the map from the matches alone, so that small ones become large enough to see. Sizes there say how much of a folder that is, such as "1.2 GB of 45 GB". The same button, or Escape, brings the whole map back.

Inside a folder, the names above the map give the sizes in that folder. The bar stays the whole disk.

`V`, or the icon above the map, shows the same map in layers. Each folder from the one you are in down to the thing you picked gets a sheet of its own, and the sheets stand above each other. The box that leads on is lit, and a line runs through these boxes from sheet to sheet. When nothing is picked, the line follows the largest box, or with a filter on, the one that holds the most of what matches. At most five sheets fit, fewer in a low window, and a deep path then says how many folders it leaves out. Click a box to pick it, double-click it to go in, and drag to turn the sheets. The wheel goes a folder down or up, Up and Down move along the line, Left and Right move to the next box on the sheet, and Escape lays the map flat again. A narrow window has only the flat map.

During the first scan of a place the map shows what fleam has found so far, with every folder down to the third level. It uses the same category colors as the final map, and you can open folders in it and go back up while sizes still grow. Nothing can be selected or deleted until the scan ends, and Escape stops the scan. On Windows, a scan with administrator rights shows a count instead, because the file table gives the paths only at its end.

Photos, videos and PDF files appear as pictures, on the map and in the lists. A folder with 1,100 photos fills in about a second, because fleam reads the small picture that a camera stores in each photo. On Windows the pictures come from the system, for every file that Explorer has a preview for. On Linux fleam decodes JPEG and PNG files and the previews in raw files itself, and takes the rest from the thumbnails that the desktop has made.

Ollama and Hugging Face give the files of AI models a hash for a name. fleam shows the name of the model instead, and for one of Ollama `fleam files` adds the command that removes it.

The lists hold files of 256 KiB and more. Smaller files count in the size of their folder. Files count as duplicates when they are at least 10 MiB and hold the same. `fleam copies` compares every byte. The window compares the start, the middle and the end first, and the rest when you open the list of duplicates, before it offers to select any. Files with a second name (a hard link) are left out, and so are hidden folders such as `.git`, because what programs keep there is not a spare copy.

### Search

Ctrl+K searches the names of all folders and of files of 256 KiB and more. The parts of a search work together:

| Part | What it finds |
| --- | --- |
| `game bin` | names that hold one of the words, in folders whose path holds the other |
| `photos`, `videos`, `music`, `documents`, `archives`, `installers`, `models` | files of that kind, and names that hold the word; with a size or an age only those files |
| `>1gb`, `<200mb` | larger or smaller than this |
| `>1y`, `<7d` | not changed for a year, or changed in the last 7 days |
| `~/projects/app` | the folder or file with this path |

The buttons under the search write the common sizes and ages into the field.

The same field starts actions, such as finding duplicates, emptying the trash or scanning again. Type a part of the name, such as `dup`.

### Deleting

Nothing is selected when the window opens. Check what should go, or press the button at the bottom right for all caches that tools make again. To keep something in a folder that is selected, clear its box. The rest stays selected, except files under 256 KiB beside it, which have no box of their own. "Review" lists what leaves, how much of it is free at once and how much goes to the trash. Nothing is deleted for good before you confirm that list.

fleam deletes for good only what a tool can rebuild. Everything else goes to the trash, or to the Recycle Bin on Windows, and takes space until you empty it. Ctrl+Z puts the last things back, then the ones before them. An item in the trash has a "Restore" button, and the trash itself has one that empties it. When something is too large for the Recycle Bin, Windows asks whether to delete it for good. If you agree, fleam counts it as deleted, and Ctrl+Z cannot bring it back.

A deletion runs in the background. You can browse, select, scan again or look at another folder meanwhile, and what you delete next waits its turn. The line at the bottom says how much of the space came free already, and its bar counts the files.

"Stop" beside that line, or Escape, stops the deletion and everything that waits for it. What is gone by then stays gone. fleam says how much came free and lists what stayed. A folder that lost nothing yet gets its name back. One that was half deleted keeps a name that ends in `.fleam-deleting`, and the next review offers to delete the rest. Moving several things to the trash stops in the same way, between two of them, and Ctrl+Z puts back those that moved. Three things run to their end: moving a single thing to the trash, putting things back, and emptying the Recycle Bin, which Windows does in one step.

If you close the window during a deletion, fleam stops the deletion first.

The Delete key moves the highlighted thing to the trash without a review. When you have already selected something, it adds the highlighted thing to that and opens the review. When that could break an app, or takes the data of one with it, the key opens the review and says what the risk is.

Installed programs, and the folders that hold them, show a lock instead of a box. To remove a program, fleam opens its own uninstaller, or Steam for a game from there. Epic Games offers no way to remove a game from outside, so fleam opens its library. When an uninstaller does not open, fleam offers to move the folder of the program to the trash.

fleam refuses to delete the system, your home folder and folders that many programs share, and says why.

### Keys

| Key | What it does |
| --- | --- |
| Arrows | move through the list, or over the map |
| PageUp, PageDown, Home, End | move through the list faster |
| Left, Right | close or open a folder in the tree |
| Enter, Backspace | go into the folder, go up |
| Alt+Left, Alt+Right | go back, go forward, as the thumb buttons of a mouse do |
| F6 | go from the list to the map, or back |
| Space | select, or keep |
| Shift+Up, Shift+Down | select one after another |
| Ctrl+A | select everything that a search or a filter lists, or the newer copies in the list of duplicates |
| `R`, then Ctrl+Enter | review, then delete what the review lists |
| Delete | move to the trash now, or add it to what is selected and review that |
| Ctrl+Z | put back |
| Ctrl+K or `/` | search, or do anything by name |
| Ctrl+O | look at another disk or folder |
| `1`, `2`, `3` | clean up, browse, apps |
| `L` | color the map by kind or by age |
| `V` | show the map flat or in layers |
| `M` | put the map below the list, or beside it |
| `S`, or Ctrl+S in the search | show only what matches, or everything again |
| `E`, `C` | show in the file manager (Explorer on Windows), copy the path |
| `O` | open a picture, a video or a PDF file |
| F5 | scan again |
| Ctrl+Plus, Ctrl+Minus, Ctrl+0 | make everything larger, smaller, or 100% again |
| Ctrl+Comma | open the settings |
| Escape | close what is open; with nothing open, stop a deletion; after that, go back a step |
| `?` | explain the map, deleting and searching, and list the keys |

Tab reaches every button, and stops once at the map and once at the list. Inside those the arrows move, Enter opens and Space selects. In the search, the arrows go through what it found while the field keeps the other keys. After an arrow key, Space selects. Tab goes into the list, where the whole table applies. The right mouse button, or Shift+F10, opens a menu with the same actions.

The window has three themes: light, dark, and Blood, which is near black and gray with red. In Blood, dots and lines tell the kinds of files apart, and a box of plain red is what you selected. Pick one in the settings, or with Ctrl+K and its name.

The window opens with the layout, the size and the colors by kind or age you left it with. `--theme` picks a theme for one time. `--below` puts the map below the list. `--show`, `--lens`, `--layers`, `--find` and `--pick` start it elsewhere.

## Settings

Both programs share their settings. In the window, press Ctrl+Comma or the button beside the help button. In a terminal, run `fleam settings`. A change counts at once, also in a window that is already open.

```console
$ fleam settings                       # all settings, and what each one takes
$ fleam settings theme blood           # change one
$ fleam settings keep ~/photos         # protect a folder
$ fleam settings keep ~/photos --remove
$ fleam settings theme --reset         # back to the default
```

| Name | Default | What it does |
| --- | --- | --- |
| `theme` | `dark` | `system`, `light`, `dark` or `blood`. `system` follows Windows, or the GNOME setting on Linux |
| `text_size` | `100` | the size of everything in the window, from 80 to 160 percent |
| `motion` | `full` | `reduced` shows changes without animation |
| `previews` | `on` | `off` shows no pictures from photos, videos and PDFs |
| `start` | `home`, on Windows `disk` | what the window opens: `home`, `disk`, `last` for the folder it showed last, or the path of a folder |
| `review` | `risky` | when the Delete key opens the review: for `risky` items, or `always` |
| `emptied` | `up` | when a deletion leaves nothing in the folder shown, the window goes `up` to where there is something, or `stay` |
| `idle_days` | `14` | how many days a project must be unchanged before its build files are safe to delete |
| `updates` | `ask` | whether the window looks for a new version once a day: it can `ask` before it installs one, `install` it alone, or look for none with `off` |
| `keep` | none | protected folders |

fleam never deletes, moves or empties a protected folder, anything in it, or a folder around it. In the window, the menu of the right mouse button protects a folder too.

The window has one more switch, which shows fleam in the Start menu of Windows, or in the app menu of Linux, and takes it out again. If you move the program, open it once from its new place, and the entry leads there.

The settings are in `~/.config/fleam/settings.json`, or in `fleam` in `XDG_CONFIG_HOME` when that is set, or in `%APPDATA%\fleam` on Windows. The file holds only what differs from the defaults. Set `FLEAM_CONFIG` to keep it in another folder. While fleam cannot read the file, neither program deletes anything.

## Updates

Each program replaces its own file with the new version.

The window asks GitHub once a day for the newest version, two seconds after it opens. When there is one, a button in the header opens what it changes. From there you install it, or skip that version. The window keeps working meanwhile, and "Restart now" opens the new version on the same place. "What's new" in Help lists the changes of every version and has a button that asks again. The setting `updates` turns the daily question off, or has new versions installed without a question.

```console
$ fleam update                  # whether there is a newer version, and what it changes
$ fleam update --yes            # installs it
$ fleam changes --since 0.2.0   # what changed after a version
```

No other command goes online, and the window only for this and for the servers that you [look into](#look-into-a-server). When the window has found a new version, `fleam` without a command mentions it in a terminal, but never with `--json`.

In the answer to `fleam update --json`, `state` is `available`, `updated` or `current`, and `versions` lists what each newer version changed, with a `kind` of `new`, `faster`, `safer`, `fixed` or `note` for each change.

fleam downloads with the `curl` of your system, which Windows 10 has since version 1803, over HTTPS only, and sends nothing but the name `fleam`. What it learns about a version is in `release.signed`, a file of the release that begins with an Ed25519 signature. fleam has the public key for it and goes by nothing with another signature. It compares the size and the SHA-256 sum of the program with those in that file, and starts the new program once to see that it runs on your system. Only then does it take the place of the old one, in one step on Linux. If anything fails before, the old program stays as it is. On Windows, the old program is `.old-fleam.exe` or `.old-fleam-window.exe` beside the new one until fleam starts again. So a damaged download is not installed, and neither is one from someone who can change the releases on GitHub but does not have the private key. A file that you download yourself has no such check, and Windows does not know the signature. Versions before 0.4.0 compare only the size and the sum, which they read from `release.json`.

fleam does not ask for administrator rights to replace itself. If it cannot write to its folder, it says so, and you download the file yourself.

## Speed

fleam saves every scan. The next question about that directory, or about anything below it, reads the saved scan. After ten minutes, or once the disk's used space has moved by 1 GiB, fleam checks the disk again and measures only the directories that changed.

| | Linux home directory, 7.3 million entries | Windows drive C:, 2.0 million entries | `~/.local`, 409,000 entries |
| --- | ---: | ---: | ---: |
| fleam, asked again | 129 ms | 134 ms | 10 ms |
| fleam, refresh | 1.63 s | 0.41 s | 61 ms |
| fleam, first scan | 4.80 s | 7.68 s | 0.17 s |
| fleam, first scan with administrator rights |  | 1.56 s |  |
| WizTree, with administrator rights |  | 4.20 s |  |
| disktree, asked again | 4.15 s |  | 0.38 s |
| diskus | 5.16 s | 35 s | 0.29 s |
| gdu | 5.67 s | 14 s | 0.30 s |
| bdu | 8.90 s |  | 0.24 s |
| dust | 14 s | 37 s | 0.42 s |
| dua | 18 s | 8.92 s | 1.05 s |
| du | 28 s |  | 1.27 s |
| pdu | 38 s |  | 1.81 s |
| disktree, first scan | 42 s |  | 3.15 s |
| disktree, refresh | 44 s |  | 3.45 s |

The first scan has to visit every file, so it is only as fast as the system lists them. The first scans above found the lists of files in memory. When those have to come from the disk, or other programs keep the computer busy, a first scan takes several times as long. After a second, the command shows on the terminal how much it has measured. A repeat question reads only the saved scan.

One 8-core Ryzen PC ran all of these, Linux under WSL 2, with the file tables already in memory. The home directory and C: columns are the best of several runs for fleam, the best of three for WizTree and the better of two for the others, except that disktree refreshed once. The last column is the mean of at least eight. The other tools are WizTree 4.31 and the command line of disktree 1.6.0, diskus 0.9.0, gdu 6.0.0, bdu 0.1.3, dust 1.2.8, dua 3.2.0 and pdu 0.24.1. An empty cell means the tool was not run there. dust used 2.8 GB of memory for the home directory and fleam 0.2 GB. WinDirStat was not run.

With administrator rights, fleam and WizTree read the NTFS file table instead of listing folders. fleam took 1.56, 1.57 and 1.57 s for C:, with the table read from the SSD each time, and WizTree 4.20, 4.39 and 4.41 s by its own timer. fleam found 2,158,089 files and folders, and WizTree had found 2,151,376 on an earlier day. Right after a normal scan fleam took 4.0 and 5.0 s, because Windows first writes out what it holds for the drive. WizTree was not timed in that situation.

## What the numbers mean

Sizes count in steps of 1024, so 1 GB is 1,073,741,824 bytes, as in Windows Explorer. The JSON has plain bytes.

`disk` is the space a directory occupies, the number `du` prints. `frees` is what comes back if you delete that one entry. `frees` is smaller when files in it have hard links elsewhere, which is how pnpm and uv store packages. When fleam adds up several directories, a file they share counts once, and only if all of its names go.

On filesystems such as Btrfs and XFS, copies and snapshots can share their blocks. fleam counts those in every file that has them, so there a deletion can give back less than `frees` says.

`source` in the JSON says how fleam got its answer:

| `source` | what fleam did |
| --- | --- |
| `saved` | read the last scan |
| `refreshed` | checked every directory and measured the ones that changed |
| `measured` | measured every file |

`--max-age 0` asks for a refresh and `--full` for a full scan. A refresh can miss three things. One is a new hard link to an old file, which then counts twice until such files add up to 16 MiB. On Windows that happens only with files under 256 KiB. Another, on Linux and when [the change journal of Windows](#windows) does not reach back to the last scan, is a file that took less than 256 KiB at the last scan and grew in place after nobody had written to it for ten minutes. The third is a hard link made or deleted outside the scanned folder, which changes `frees`. `--full` gets all three right. When a whole disk filled up by 1 GiB more than a refresh can explain, fleam measures every file by itself, and `fleam grew` does so for a folder too. With a change journal that reaches back to the last scan, only `fleam grew` does. The journal names every file that changed, so the rest is where you may not look, such as in the restore points of Windows. Otherwise `unexplained` in the JSON says how many bytes came into use that fleam cannot place. They are outside the scanned folder, where you may not look, or in a file that only `--full` sees.

fleam reads a saved scan only when a checksum of the whole file is right. If a crash cut the file short or another program wrote to it, fleam scans again.

fleam stays on one filesystem and lists the mount points it skipped. It does not open them, so a network drive that does not answer cannot hold it up. The window lists the disks among them at the end of "Clean up", and a click opens one. On Btrfs, a scan of `/` includes `/home` and every other subvolume that is mounted inside, each once. Subvolumes that are not mounted, such as snapshots, are skipped.

Saved scans live in `~/.cache/fleam`, or in `fleam` in `XDG_CACHE_HOME` when that is set, or in `%LOCALAPPDATA%\fleam` on Windows. A scan of a million files and folders takes about 18 MB there. For each folder that you ask about, fleam keeps the last scan and an older one to measure growth from, and removes them when the folder is gone or when they are 90 days old. Set `FLEAM_CACHE` to keep saved scans elsewhere.

## What clean deletes

fleam finds rebuildable directories by the rules in [`cli/src/rules.blood`](../cli/src/rules.blood). Each rule names what brings the directory back. A matching name is not enough. `node_modules` needs a `package.json` beside it, and a git checkout around it or a lockfile beside it, so the packages of an installed program do not count. The caches of Python need such a project around them too. The caches of browsers, and of apps that are made with one, are known by two names in a row, such as `Cache/Cache_Data`. Nor does what was built in a git clone in a hidden folder or in `AppData`, because plugins of editors and other programs live there and run it. Linked worktrees in such places do count, because agents work in them. A folder in your home folder that is in no project counts too when Cargo builds in it, as `CARGO_TARGET_DIR` can make it do. Its idle days are those since the last build. In a hidden folder other than `~/.cache` it does not count, because it can be part of an installed program or of a container image.

fleam also finds caches that a variable such as `XDG_CACHE_HOME`, `CARGO_HOME`, `UV_CACHE_DIR` or `HF_HOME` moved, as long as fleam itself runs with that variable. [`cli/src/moved.blood`](../cli/src/moved.blood) lists them all, with the names that each tool makes. A folder in which anything else lies is left out. So are your home folder and links.

Except for the trash and what is left of an earlier deletion, fleam leaves out directories under 1 MiB.

`fleam clean` takes only the kinds marked safe, and only from projects where no file changed for 14 days (the setting `idle_days`), what was built or installed there included. fleam looks at the whole git checkout for that, also when you ask about a part of it. Browsers, models, packages that projects and tools run from, the trash and other caches that may hold something you want go only when you name them with `--kind`.

`fleam clean` saves the plan that it prints, and `--yes` deletes only what the last plan for that folder lists, however old the plan is. Each combination of `--kind` and `--idle` has a plan of its own. What is gone leaves the plan, and a plan with nothing to delete counts as none. If there is no plan for the options, `--yes` only makes one. `plan` in the JSON is the ID of the plan. With `--yes --plan ID`, fleam deletes nothing when another program has made a different plan since, and shows the new one. Add `--only PATH`, once or several times, to delete only those rows of the plan. The others stay in it. When the disk that the folder is on is so full that no plan can be saved, `--yes` deletes what a plan would list.

Right before it deletes, fleam checks each directory again. It leaves a directory alone and prints the reason in these cases:

- The directory is no longer the one that was scanned, or something inside it came or went since.
- Its project is in use again: a file in it changed within the last 14 days, or within the days that `--idle` or the setting `idle_days` gives.
- It is in a protected folder, or holds one.
- A mount point sits inside it.
- It holds a repository of git, Mercurial, Jujutsu or Subversion, or git tracks files in it, or fleam cannot read which files git tracks. The trash and caches in which a tool keeps checkouts itself, such as `~/.cargo/git`, are not checked. fleam reads this from git's own files and runs no git command in your projects.
- Its git worktree is locked.
- A command in `~/.local/bin`, `~/bin`, `/usr/local/bin` or another folder of your home directory on the `PATH`, a systemd unit, a cron job, a desktop launcher or an autostart entry names it or its project. The caches of Python are not checked for this, because nothing runs from them.
- Another worktree of the same repository has a link to it, as when several share one `node_modules`.
- A running program works in the project, or runs a script from the directory, or has a file in it open or mapped, or was started in it as a Python virtual environment. The shell or agent that started fleam does not count.
- A container on this system was given the project or a folder in it, or your program in a container works there.
- It belongs to the image that this container was started from, so deleting it would free nothing.
- You could delete only a part of it, because somebody else owns the rest or a folder in it does not open.

In the JSON, `state` has a word for what became of each row, and `why` has the reason in words:

| `state` | What it means |
| --- | --- |
| `ready` | the plan would delete it |
| `deleted` | it is gone, and `frees` came back |
| `gone` | something else had deleted it before |
| `changed` | it is not as the scan or the plan saw it, so it needs a new plan |
| `in-use` | a program uses it |
| `active` | its project changed lately |
| `kept` | something in it would not come back or would stop working |
| `denied` | you or the system cannot delete it |
| `partly` | a part of it could not go, and `why` says where that is |

fleam never follows a symlink or a junction out of a directory it deletes. It first renames the directory to a name that ends in `.fleam-deleting`, so no tool ever finds half a cache. It works on several directories at a time, and each gets that name only when its turn comes. Then it looks once more, and gives the directory its name back if anything in it was added, removed or edited since the plan. Windows can refuse that name while a program has something in the directory open; then nothing is deleted, fleam prints the name it has now, and the next plan lists it under that name. The check goes by modification times, so it does not see a file that was replaced in place by one with an older time, as `cp -p` can do. If fleam or the computer stops in between, the next plan lists what is left of it, and the directories whose turn did not come are whole. When something in the directory cannot go after all, fleam deletes the rest, prints where the remains are, and counts only the bytes that came back.

fleam measures folders whose path is longer than 4,096 bytes but cannot clean inside them.

fleam cannot see the programs of other users, and most containers run as another user. Of those it knows only which folders they were given, and a folder with many projects in it does not count as each of them. fleam cannot see what Docker Desktop has open either, because its containers run in a system of their own.

On Windows there is no list of open files to read without administrator rights, so the plan cannot name what is in use. Windows refuses the rename while a program has something inside open, and the directory stays whole. fleam then asks Windows which program that is. It names the program when a file of 256 KiB or more is what is open.

## The trash

`fleam trash` lists the largest things in the trash of the disk that your home folder is on, with the path that each one had. Give it a path on another disk to list the trash there. The trash takes space until you empty it, in the window or with `fleam clean --kind trash`.

`fleam trash --move` takes any number of files and folders. It needs no plan, because `fleam trash --restore` puts them back. fleam refuses what it would refuse in the window: the system, protected folders, folders that many programs share, installed programs and games, and what a tool keeps its own records of, such as the compilers of rustup. `why` then says what to do instead. It also refuses files under 256 KiB, which its scans do not name.

`--restore` takes the path where a thing was or the one that it has in the trash. When several things had the same path, fleam restores none of them and names each, so that you can pick one. It never replaces what is at the old path now.

Every path gets a row in the JSON, with the same `state` words as [`fleam clean`](#what-clean-deletes) and two more: `moved` is in the trash and `restored` is back. When Windows deleted something because the Recycle Bin has no room for it, the row says `deleted`.

## Git worktrees

`fleam worktrees` asks git what would be lost with each linked worktree. In the window, "Git worktrees" on the first tab leads to the same list. Those that nothing would be lost with come first, and then those where only files that git ignores would be. `state` in the JSON has a word for each answer:

| `state` | What it means |
| --- | --- |
| `clean` | nothing would be lost, because another branch, a tag or a remote branch has every commit |
| `unpushed` | only its own branch has some of the commits, and that branch stays in the repository |
| `ignored-files` | all that would be lost are files that git ignores, such as `.env.local`, and fleam knows no tool that makes them and no equal copy in the main checkout |
| `locked` | nothing would be lost, but somebody locked it with `git worktree lock` |
| `uncommitted` | it holds changed or new files that are not committed |
| `no-branch` | it holds commits that no branch has, or its `git reflog` names some that somebody left behind without a branch |
| `unknown` | fleam could not find out, such as after a move or in the middle of a rebase, and `verdict` says why |
| `repository-gone` | the repository that it belongs to is gone or was moved, so git cannot say anything about it |

A repository can name programs for git to run, such as hooks, filters and a file monitor. fleam switches them off, lets git use no network, and gives each question 15 seconds. When only a filter could tell whether a file changed, the answer is `unknown`. Remote branches are as they were at the last fetch.

For the first two states fleam prints the command that removes the worktree, and leaves it to you to run it. The window moves a worktree to the trash like any other folder, and the review says what would be lost, also for a folder that has worktrees inside. Git then still lists it, and a row at the end of the page copies the `git worktree prune` command that clears the list. Run that only when you do not want the worktree back. fleam leaves the command out while the list has a worktree that was moved, or commits that no branch has, because git would then forget those too. `git worktree repair PATH` in the repository tells git where it is now. After `prune`, what you put back from the trash is a folder of files that git no longer knows.

## Windows

`fleam.exe` reads names and sizes from directory listings and learns what changed from the NTFS change journal. Both work for a normal user.

The journal holds the last changes of the whole drive, usually 32 MB of them, and a busy day can fill that. When it no longer reaches back to the last scan, a refresh asks NTFS for the dates of every folder and every file from 256 KiB up, and lists only the folders that changed. Other drives, such as a USB disk with exFAT, have no journal, and their folders do not say when something in them changed. There a refresh measures every file.

A normal user cannot open some folders, such as restore points. fleam prints how much space is in use in files you may not read, and the window calls it "Not scanned". With administrator rights fleam reads the drive's own file table, which lists every file. Run `fleam.exe --admin C:/`, or press "Scan as administrator" in the window. Windows asks for permission once. Only the scan runs with those rights. The program you use stays a normal one and reads the saved scan, also for later questions. You can then also ask about a folder that only an administrator may open, such as `fleam.exe ls "C:/System Volume Information"`. On one C: drive the scan accounted for 732.3 of the 734.3 GB in use, and on a 600 MB test drive for all of it.

Windows Defender checks a new unsigned program the first time it starts, which can take several seconds. Later starts take 0.1 s.

Ask about a whole drive (`fleam C:/`) when `frees` must be exact. A scan of one folder cannot see hard links that point into it from the rest of the drive, so its `frees` may be too high.

Run `fleam.exe` for Windows drives even if you work in WSL. Reading `/mnt/c` from Linux is about 70 times slower.

The commands that `fleam.exe` prints have their quotes for PowerShell.

### Look into WSL

`fleam-window.exe` lists the distributions of WSL below the drives. Open one, or enter a path such as `//wsl.localhost/Ubuntu/home`. While you are there, `~` and paths that start with `/` mean the ones in that distribution. The map, the lists, the review, the trash and Undo work as they do on a drive. Deleted files that can come back go to the trash of that Linux home, not to the Recycle Bin. Games and programs in WSL have no tab, and a shell in the distribution runs the commands that fleam offers there.

A distribution keeps its files in one large file on a drive of Windows, `ext4.vhdx`. That file grows and does not shrink when you delete files in the distribution. The map shows it as "Ubuntu disk (WSL)", with stripes over the part that Ubuntu no longer uses. Open it to look into Ubuntu. "Compact…" gives you the command that returns the unused part to Windows. The command needs a PowerShell with administrator rights and stops everything in WSL, so fleam does not run it. fleam asks only distributions that run how much they use, and remembers the answer for later. A sparse disk shrinks by itself and has no such button. In a distribution, the window counts as free only what the drive of Windows still has room for.

Windows reads the files of a distribution slowly. So the window carries the Linux command inside it, saves it as `~/.cache/fleam/window-VERSION-HASH` in the distribution, and starts it there for each scan and each deletion. A newer window replaces that file. Nothing of fleam runs in WSL in between, so WSL can shut down when it is idle. The saved scans stay in the distribution, and the command there uses the same ones. What you protect in the window counts for that command and for `fleam.exe`. On ARM64 the window gets the command as it does for [a server](#look-into-a-server).

## Look into a server

The window also shows the disk of a Linux server that you reach over SSH. Enter its address where you choose a folder, such as `ssh://example.org`, `ssh://ana@example.org:2222/srv` or `ssh://box/~`, where `box` can be a name from your SSH settings and `~` is the home folder there. The last five servers stay in the list of places.

fleam starts the `ssh` program of your system, on Windows the OpenSSH client that comes with it, and uses your settings, your keys and your known hosts. It cannot ask for a password or a passphrase, so SSH needs a key that works without one or is in `ssh-agent`. A server that your computer does not know yet is refused: connect once with `ssh` in a terminal and check its key there.

The map, the lists, the review, the trash and Undo work as they do on your disk, with the rights of the user that you log in as. Deleted files that can come back go to the trash of that user on the server. The window shows no pictures of files on a server and cannot open them, and there is no tab for games. Run the commands that fleam offers there in a shell on the server.

A folder that you protect there, with the menu of the right mouse button, is saved in the settings of fleam on the server, `~/.config/fleam/settings.json`. So it stays protected whatever address you use, in every window and for the command there. When that file cannot be written, the window says so, and protects the folder only from this computer and under this address until it can. When it cannot be read, fleam deletes nothing there.

As in WSL, a fleam on the server does the work, and sends back only what it found. The window saves it as `~/.cache/fleam/window-VERSION-HASH` there, starts it for each scan and each deletion, and replaces it when the window is newer. Nothing of fleam keeps running on the server. It needs Linux on x86-64 with AVX2, or on ARM64. The window for Windows has the x86-64 command inside. For ARM64, and in the window for Linux when there is no `fleam` of the same version beside it, the window downloads the command from the release on GitHub the first time, checks it [like an update](#updates), and keeps it.

When the connection ends during a deletion, the window says that the items can be gone already. Scan again to see what is still there.

## Use it from an agent

[`skill/SKILL.md`](../skill/SKILL.md) tells an agent when to call fleam and how to read the answer. Copy the `skill` directory into your agent's skills as `fleam`. An agent that cannot open a window can still look at the map: `fleam-window ~ --headless-render map.png`.

## Build

fleam builds with Blood 0.0.28. `workspace.blood` names that version, and `package.lock` pins the packages that Blood downloads for the first build.

```console
$ blood build fleam.main -o bin/fleam                      # Linux command
$ blood build fleamwindow.main -o bin/fleam-window         # Linux window
$ blood build fleam.main --target x86_64-unknown-linux-musl -o bin/fleam-linux-x64
$ LINUX=bin/fleam-linux-x64 tools/windows/build.sh         # both Windows programs, from Linux
```

The releases are built with `--lto thin`. That needs LLD and makes repeat questions about 10% faster, but after a small change the window takes about a minute to build. Use `--dev` while you try a change: the window then builds in about 12 seconds. The static Linux build runs on any distribution. To make it, set `BLOOD_MUSL_SYSROOT` to a directory with musl's headers and libraries. The Linux window needs wgpu-native, FreeType, HarfBuzz and the X11 and Wayland client libraries. When the linker finds only `libwgpu_native.a`, wgpu-native becomes a part of the program, as in the releases. `tools/windows/build.sh` lists what it needs. `LINUX` names the static Linux command that the Windows window starts in WSL. Without it, the window cannot open distributions. The Windows programs link only to libraries that come with Windows 10 and 11. Blood compiles x86-64 programs for processors with AVX2, which Intel has sold since 2013.

`pkg/ui` is Blood's own `ui` package under Blood's MIT license, without its tests and its code for phones, browsers and terminals. It has these changes:

- On Windows, X11 and Wayland, the thumb buttons of a mouse act as Alt+Left and Alt+Right.
- A new text size leaves the window as large as it is.
- On Windows, the dialogs to open and save a file belong to the window.
- Enter and Space press the control that Tab reached, also where the program uses these keys for something else. After a click, the next key is not for the clicked control.
- Every control that Tab can reach shows a ring when it does, all of it also at the edge of a list. Tab passes by what only hears the pointer, and by the controls inside another one. `Runner.ringed` tells the program which control has the ring.
- A window has room for 2,048 pictures instead of 1,024.
- Triangles have smooth edges on Linux, as on Windows.

Nobody has run fleam on macOS.
