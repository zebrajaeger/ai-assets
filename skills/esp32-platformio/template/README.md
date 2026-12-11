# ESP32 DevKit V1 – PlatformIO / Arduino

[Deutsche Dokumentation](README_DE.md)

Starter project for the **classic DOIT ESP32 DevKit V1** using Arduino. The
firmware reports chip, reset, and memory information, then uptime and free heap
every second. No GPIO outputs or Wi-Fi are enabled by default. After checking
board wiring, optionally add `-DENABLE_STATUS_LED=1` to an environment's
`build_flags` to toggle `LED_BUILTIN`, if defined. Clones may lack or rewire it.

## Prerequisites

- PlatformIO Core (`pio --version`) or VS Code with PlatformIO IDE.
- ESP32 DevKit V1 with a USB data cable and CP210x/CH340 driver if required.
- An ANSI-capable terminal for colors.

Configuration uses `platformio/espressif32 @ 9.0.0`,
`board = esp32doit-devkit-v1`, and `framework = arduino`. The platform version is
pinned; update it deliberately and build both environments afterward. This is
not an ESP32-C3/S2/S3 configuration.

## Project structure

```text
platformio.ini   # Board, framework, upload, and monitor
src/main.cpp     # Small status/LED demo
include/         # Project headers
lib/             # Local libraries
test/            # Space for future tests
README.md        # English entry point shown on GitHub
README_DE.md
```

Remove `.gitkeep` when adding actual content to its directory. Build artifacts
under `.pio/`, IDE files, and local secrets are ignored. There are no automated
tests yet.

## Git and optional OpenSpec

When this project is generated with the skill, a new standalone Git repository
is initialized on `main`. Existing repositories are preserved; changing their
branch or creating a nested repository requires confirmation. No commit, remote,
or push is created automatically.

If the OpenSpec CLI is already installed on PATH, the skill initializes OpenSpec
for all three target agents from the project directory:

```sh
openspec init --tools opencode,claude,codex
```

If the CLI is absent, initialization is skipped and reported, not installed
automatically. Existing OpenSpec configuration is not overwritten without
confirmation. The agent records the actual initialization result here; this
template alone does not mean OpenSpec has been initialized.

When copying the template manually, initialize a new standalone repository with
`git init -b main` and optionally run the command above after checking CLI
availability. Do not reinitialize or rename an existing parent repository.

## Build, upload, and monitor

Run all commands from the project directory:

```sh
pio project config --json-output
pio run -e esp32dev
pio device list
pio run -e esp32dev -t upload
pio device monitor -e esp32dev
```

The first build may download the toolchain and Arduino framework. `esp32dev` is
the default environment, with debug symbols and `CORE_DEBUG_LEVEL=4`. For an
optimized release build with info logging:

```sh
pio run -e esp32dev-release
pio run -e esp32dev-release -t upload
pio device monitor -e esp32dev-release
```

Always upload and monitor the same environment. Close a running monitor before
uploading; exit it with `Ctrl+C`. If multiple devices are connected, run
`pio device list`, then explicitly set `upload_port` and `monitor_port` in
`platformio.ini`. Prefer one-off port selection without changing shared config:

```sh
pio run -e esp32dev -t upload --upload-port <PORT>
pio device monitor -e esp32dev --port <PORT>
```

Replace `<PORT>` with the identified device port; do not type the brackets.
Do not blindly commit machine-specific ports. Opening a monitor can reset the
board through DTR/RTS; do not force these lines without a board-specific reason.
Periodic status messages remain useful even if the startup message was missed.

## Upload speed

`upload_speed = 921600` is a fast starting point, **not a guaranteed hardware
maximum**. The USB-UART chip, driver, cable, and power supply determine reliable
speed. Reduce it to `460800`, then `115200` on errors. The board definition itself
defaults to 460800 baud. There is no automatic speed fallback; changing upload
speed does not change `Serial.begin()` or the monitor's 115200 baud.

If connection fails, check the USB data cable, driver, and port. Some boards need
the BOOT button held during connection. Upload replaces firmware; do not perform
a full flash erase without a deliberate decision.

## Colors, timestamps, and stacktraces

- `monitor_speed = 115200` matches `Serial.begin(115200)`.
- `direct` preserves the firmware's ANSI color sequences.
- `time` adds host receive timestamps, not a device real-time clock.
- `esp32_exception_decoder` translates matching crash addresses to function
  names and, where symbols are available, source files and line numbers.

The decoder needs the `.pio/build/<environment>/firmware.elf` matching the flashed
firmware. Retain that ELF for crash analysis, do not replace the build first, and
prefer `esp32dev`. The decoder is not a live debugger; JTAG debugging requires
additional hardware. Do not enable the obsolete `colorize` filter or
`monitor_raw`: raw mode bypasses the required text filters.

Optionally capture serial output:

```sh
pio device monitor -e esp32dev -f esp32_exception_decoder -f time -f direct -f log2file
```

Explicit `-f` arguments replace the configured filter list, so all filters are
included here. Logs may contain sensitive data and should not enter Git. Debug
logging increases output and firmware size; release logging is reduced. Periodic
status output remains active in both environments.

## Verification and optional decoder test

A successful build proves neither upload nor panic decoding. Record configuration
checks, debug/release build results, filter checks, and actual hardware observations
separately. Do not copy test results from another project. Check that BIN and ELF
artifacts exist for both environments; retain the exact ELF used for an upload.

For an explicitly authorized hardware check, disconnect external loads, select
the port, upload, and observe startup after reset plus at least ten status lines.
Also open the monitor after startup to check that periodic status remains useful.
Verify readable INFO text, colors, color reset, host timestamps, and device uptime.

A real decoder check needs separate approval: create an isolated temporary debug
project with the same platform, board, and filters. Only its firmware should wait
a few seconds and call `abort()` at a known source line. Flash and monitor that
temporary project using its matching ELF, and verify a genuine panic resolves to
its expected source/function/line. Decoded boot addresses alone are insufficient.
Then restore the retained normal firmware and verify at least ten status lines.
Never add a crash command or crash-on-boot behavior to this project's normal code.
Keep raw panic captures with their exact ELF outside committed build artifacts.
An offline check using an address from a known ELF is useful, but is not a real
panic or hardware test.

Optional `log2file` output is stored under `logs/`, which is ignored as a directory,
regardless of the generated filenames.

## Extensions and security

Declare libraries through `lib_deps` when needed and pin versions deliberately.
Keep board defaults for flash, partitions, and CPU unless the application needs
changes. Do not embed Wi-Fi credentials in source code; `include/secrets.h` is
reserved as an ignored local path but is not used by the demo. Without connected
hardware, only builds can be checked, not uploads, device colors, or actual crash
decoding.
