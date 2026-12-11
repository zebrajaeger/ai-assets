---
name: esp32-platformio
description: Create an ESP32 DOIT DevKit V1 PlatformIO project using Arduino, with an English README.md, German documentation, Git main, optional OpenSpec for OpenCode/Claude/Codex, fast upload, colored timestamped serial monitoring, and exception decoding. Use when asked to scaffold an ESP32 DevKit V1 Arduino/PlatformIO project; not for ESP32-C3, S3, or ESP-IDF projects.
---

# Create an ESP32 PlatformIO project

## Inputs and boundaries

Determine the destination directory from the request. Ask if it is missing or
ambiguous. Use the defaults below unless the user specifies otherwise. Confirm
the board if the request mentions a different ESP32 variant; do not silently use
the classic ESP32 configuration for a C3, S2, or S3.

Inspect the destination before writing. Preserve existing code and configuration;
ask before replacing conflicting files. Creating this project does not authorize
uploading firmware, opening a persistent monitor, installing software globally,
committing, or pushing. Do not copy private configuration or credentials.

## Defaults

- Board: `esp32doit-devkit-v1` (classic DOIT ESP32 DevKit V1, 4 MB flash).
- Framework: Arduino; platform: `platformio/espressif32 @ 9.0.0`.
- Default environment: `esp32dev`, debug build with symbols and debug logging.
- Alternative: `esp32dev-release`, optimized release with info logging.
- Documentation: English `README.md` as the GitHub entry point, plus German
  `README_DE.md`, linked to each other. Do not generate a duplicate README_EN.md.
- Version control: initialize new standalone projects with Git on `main`.
- OpenSpec: if its CLI is installed, initialize the project for `opencode`,
  `claude`, and `codex`; otherwise report that initialization was skipped.
- Upload: `921600` baud as a fast starting point, not a hardware-independent
  maximum. Fall back to `460800`, then `115200` on transmission errors.
- Monitor: `115200` baud, UTF-8, `esp32_exception_decoder`, `time`, and `direct`.
  Firmware emits ANSI colors. Do not add the obsolete `colorize` filter.
- No hardcoded serial port, Wi-Fi credentials, external libraries, custom
  partition table, GPIO output, or automatic erase operation. Status LED output
  is opt-in with `-DENABLE_STATUS_LED=1`, after confirming the board wiring.

The platform version is pinned for repeatable setup, not promised to be the
latest forever. Only change it deliberately, and build both environments after
changing it. Preserve board-manifest CPU, flash, and partition defaults unless
the application requires an override.

## Workflow

1. Read the files in `template/` relative to this skill directory. Copy the entire
   template, including `.gitignore` and `.gitkeep` files, to the destination.
   Do not copy this skill's `SKILL.md` or installation README into the project.
2. Adapt the project title and describe any requested features in both
   `README.md` (English) and `README_DE.md` (German). Keep the documented environment names,
   baud rates, commands, and source code aligned with `platformio.ini`.
3. Keep the starter firmware small: initialize serial at the configured baud,
   identify the project and board, report chip/reset/heap information, and print
   periodic uptime/free-heap status using an overflow-safe `millis()` interval.
   Leave `ENABLE_STATUS_LED` disabled by default; `LED_BUILTIN` alone is not
   enough to authorize GPIO output. Clones may lack an LED or wire it differently.
4. Add requested application behavior without assuming peripherals, wiring,
   secrets, or third-party dependencies. Ask when hardware details are necessary.
5. Initialize Git and optional OpenSpec as described below, in the destination
   only, not in this asset repository or the directory containing the skill.
6. Check whether PlatformIO Core is available (`pio --version`, or
   `python -m platformio --version`). If absent, report the prerequisite rather
   than installing it without authorization. Builds can download toolchains and
   framework packages; follow the host's network and tool-approval rules.
7. From the project directory, validate configuration with
   `pio project config --json-output`, then build with `pio run -e esp32dev` and
   `pio run -e esp32dev-release`. Do not claim a build passed if it was not run.
8. Check relative Markdown links, placeholder files, ignored build artifacts,
   and unexpected private content. When working in Git, review the diff and
   `git diff --check`. Verify the new repository's branch with
   `git symbolic-ref --short HEAD` and report any preserved existing branch.
9. Report the destination, files created, Git branch, OpenSpec initialized/skipped
   status, build results, and remaining hardware checks. Provide the upload and
   monitor commands without executing them unless explicitly requested.

## Git and OpenSpec initialization

Run all initialization commands from the generated project's destination.

1. Check `git --version` and `git rev-parse --show-toplevel`. If the destination
   is not inside a repository, run `git init -b main`. If Git is absent, report
   initialization as blocked; do not install it or claim complete setup.
2. If the destination is already the root of a repository, preserve its history,
   branch, remotes, and working tree. If its branch is not `main`, ask before
   renaming it. If the destination is inside another repository, ask whether to
   use that repository or create a nested one; never rename the parent branch.
   Git worktrees with a `.git` file also count as existing repositories.
3. Check whether `openspec` is on PATH. If absent, skip OpenSpec without installing
   it via npm/npx and clearly report that it was not initialized.
4. If present, read `openspec init --help` to verify the installed CLI supports
   the three tool IDs and `--tools`. For a fresh project run:

   ```sh
   openspec init --tools opencode,claude,codex
   ```

   Use supported non-interactive options such as `--no-animation` and
   `--no-copilot-cloud` when offered by that version. Do not use `--tools all`,
   `--force`, or change global OpenSpec configuration. If existing OpenSpec or
   agent configuration could be replaced, ask before proceeding. If the version
   lacks the required tools, initialization fails, or a prompt needs a user
   decision, report the exact blocker rather than silently accepting defaults
   or automatically upgrading the CLI.
5. Inspect the generated `openspec/` configuration and agent integration files
   for OpenCode, Claude Code, and Codex. Preserve their actual generated paths;
   do not invent configuration files. Report the CLI exit status and verify all
   three integrations were created before claiming success.
6. Document actual Git and OpenSpec setup results in both project READMEs. Do not
   claim OpenSpec exists merely because the template mentions it. Leave generated
   project and agent integration files available for version control, while
   continuing to ignore build output and secrets. Do not stage, commit, create a
   remote, or push without a separate request.

## Hardware and troubleshooting requirements

Document `pio device list` and optional `upload_port` / `monitor_port`. Do not
guess a port when multiple devices are connected. Close serial monitors before
uploading. A clone may need the BOOT button held during connection, a data-capable
USB cable, or an appropriate CP210x/CH340 driver.

Prefer one-off port selection over editing shared configuration:
`pio run -e esp32dev -t upload --upload-port <PORT>` and
`pio device monitor -e esp32dev --port <PORT>`, replacing `<PORT>` with the
identified device. Changing upload speed is manual and independent of monitor
baud; do not silently retry uploads at different speeds. Opening a monitor may
reset the board through DTR/RTS. Do not force DTR/RTS values without a board-specific
reason. Periodic status must remain useful when the startup message was missed.

Exception decoding needs the matching `.pio/build/<environment>/firmware.elf`.
Upload and monitor the same environment; retain its ELF when investigating a
crash. Prefer the debug environment for useful file/line information. Decoding
is not JTAG debugging; live debugging requires compatible external hardware.

Use an ANSI-capable terminal for colors. `time` adds host receive timestamps,
not a device wall clock. Do not enable `monitor_raw`: it bypasses the text
transformations needed here. Log capture with `log2file` is optional and must be
documented as potentially containing sensitive serial output.

## Verification levels

Read `references/validation.md` when validating a generated project. Distinguish:

1. Configuration and successful debug/release builds, with BIN/ELF artifacts.
2. Filter registration/initialization and optional offline symbol resolution
   using addresses from the exact built ELF. Neither proves real panic decoding.
3. Explicitly authorized hardware upload and monitor observations: selected port,
   tested baud, startup after reset, and at least ten periodic status messages.
4. Separately authorized real panic/decoder verification in an isolated temporary
   project, followed by restoration of the normal firmware.

Never add `abort()`, a crash command, or crash-on-boot behavior to the normal
template. Never copy a reference project's claimed hardware results, local ports,
private names, or OpenSpec task completion states into a new project. Record only
checks actually performed. A decoder filter entry or a decoded boot address is
not evidence that a real panic was resolved to the expected source line.
