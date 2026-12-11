# ESP32 project verification

Use the destination project's environment names. The commands below assume the
template's debug environment `esp32dev`. Hardware operations require explicit
authorization; creating the project alone does not grant it.

## Software-only checks

1. Run `pio project config --json-output`. Check the resolved board, platform pin,
   Arduino framework, debug build, upload 921600, monitor 115200, and all filters.
2. Build `esp32dev` and `esp32dev-release`. Check that each produces
   `.pio/build/<environment>/firmware.bin` and `firmware.elf`. Report warnings and
   failures rather than declaring setup successful from configuration alone.
3. Check all three configured monitor filters exist. If using the PlatformIO
   Python API to initialize them, use its own Python environment and the intended
   project directory; a random system Python may not have PlatformIO installed.
   Do not open a serial port merely to check filter availability.
4. Optional offline check: use the matching toolchain's `nm` to obtain a symbol
   address from that ELF, then verify `addr2line -e <ELF> -fipC <address>` and the
   decoder map it to the expected function/source. Pass the sample through the
   actual configured monitor transformations if checking filter interaction.
   Label this **offline/synthetic**, never a real panic or hardware test. A
   fabricated address without a known matching ELF proves nothing.
5. Verify the generated project's `.gitignore` excludes `.pio/` and `logs/`, but
   does not exclude OpenSpec/agent integration files. Check README links and
   documented commands. Inspect Git branch and actual OpenSpec setup separately
   from firmware validation.

## Authorized normal hardware check

1. Disconnect actuators, power drivers, relays, motors, and other loads. Verify
   the intended board/port using `pio device list`; do not assume the first port.
2. Close other monitors and upload using
   `pio run -e esp32dev -t upload --upload-port <PORT>`.
3. Start `pio device monitor -e esp32dev --port <PORT>`. Check reset/startup with
   the monitor open and a later monitor start. Opening the monitor can itself
   reset the board through DTR/RTS. Avoid changing these lines blindly.
4. Check at least ten roughly one-second status lines, uptime progression,
   readable INFO text, host timestamps, colors, and color reset at line end.
5. Record the observed port and upload speed locally or in the result summary,
   not as another developer's committed default. If transmission fails, explain
   and manually reduce upload speed to 460800, then 115200 if needed. Monitor
   baud stays 115200. Do not claim a fallback was tested unless it actually was.

## Separately authorized real decoder check

This temporarily replaces device firmware and intentionally crashes it. Get
explicit approval, disconnect external loads, and arrange a way to restore the
normal firmware before starting.

1. Retain the normal project's build/ELF. Create a separate temporary PlatformIO
   project with the same pinned platform, board, Arduino framework, debug build,
   and monitor filters. Keep its source and build output separate from normal
   firmware. Do not inject a crash into the normal `src/main.cpp`.
2. In the temporary project's `setup()`, start serial at 115200, wait a few
   seconds, print a diagnostic message, then call `abort()` once. Record its
   source line. Its `loop()` can be empty.
3. Build, upload, and monitor only this temporary project and selected port. Use
   its exact ELF; verify a genuine `Backtrace:` resolves to the temporary source
   function and known line, as symbols allow. Check timestamps and multiline
   decoder output together. Boot messages resolving alone are insufficient.
4. Close the temporary monitor and flash the retained normal firmware again.
   Prefer `pio run -e esp32dev -t nobuild -t upload --upload-port <PORT>` from the
   normal project to avoid replacing its known artifacts. Verify normal startup
   and at least ten status messages without a panic. If restoration fails, report
   the device state explicitly; do not claim the test is fully complete.
5. For replay, preserve the unmodified raw panic capture and its exact ELF
   together, outside committed build artifacts. Serial logs can contain secrets.

## Result reporting

Record software versions, environments built, warnings, Git/OpenSpec results,
hardware operations actually performed, and untested items in both project
READMEs. Do not inherit evidence from an example project or mark OpenSpec tasks
complete based solely on a successful build or filter registration.
