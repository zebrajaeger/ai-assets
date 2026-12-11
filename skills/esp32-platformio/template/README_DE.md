# ESP32 DevKit V1 – PlatformIO / Arduino

[English documentation](README.md)

Startprojekt für das **klassische DOIT ESP32 DevKit V1** mit Arduino. Die Firmware
zeigt Chip-, Reset- und Speicherinformationen und jede Sekunde Uptime und freien
Heap. Standardmäßig werden weder GPIO-Ausgänge noch WLAN aktiviert. Nach Prüfung
der Board-Verdrahtung kann `-DENABLE_STATUS_LED=1` in den `build_flags` einer
Umgebung die Board-LED `LED_BUILTIN` aktivieren, sofern definiert. Bei Clones
kann sie fehlen oder anders angeschlossen sein.

## Voraussetzungen

- PlatformIO Core (`pio --version`) oder VS Code mit PlatformIO IDE.
- ESP32 DevKit V1 mit USB-Datenkabel, gegebenenfalls CP210x-/CH340-Treiber.
- Ein ANSI-fähiges Terminal für die Farben.

Die Konfiguration verwendet `platformio/espressif32 @ 9.0.0`,
`board = esp32doit-devkit-v1` und `framework = arduino`. Die Plattformversion ist
festgelegt; eine Aktualisierung bewusst durchführen und beide Umgebungen bauen.
Dies ist keine Konfiguration für ESP32-C3/S2/S3.

## Projektstruktur

```text
platformio.ini   # Board, Framework, Upload und Monitor
src/main.cpp     # Kleine Status-/LED-Demo
include/         # Projekt-Header
lib/             # Lokale Bibliotheken
test/            # Platz für spätere Tests
README.md        # Englischer Einstieg für GitHub
README_DE.md
```

`.gitkeep` beim Hinzufügen echter Inhalte im jeweiligen Verzeichnis entfernen.
Build-Artefakte unter `.pio/`, IDE-Dateien und lokale Geheimnisse werden ignoriert.
Es gibt noch keine automatisierten Tests.

## Git und optionales OpenSpec

Beim Erzeugen mit dem Skill wird ein neues eigenständiges Git-Repository mit
Hauptbranch `main` initialisiert. Bestehende Repositories bleiben erhalten;
Branch-Änderungen und verschachtelte Repositories erfordern eine Rückfrage.
Es werden weder Commit noch Remote oder Push automatisch angelegt.

Ist die OpenSpec-CLI bereits auf PATH installiert, initialisiert der Skill
OpenSpec im Projektverzeichnis für alle drei Zielagenten:

```sh
openspec init --tools opencode,claude,codex
```

Fehlt die CLI, wird die Initialisierung mit Hinweis übersprungen, nicht
automatisch installiert. Bestehende OpenSpec-Konfiguration wird nicht ungefragt
überschrieben. Der Agent ergänzt hier das tatsächliche Initialisierungsergebnis;
die Vorlage allein bedeutet nicht, dass OpenSpec bereits initialisiert wurde.

Beim manuellen Kopieren ein neues eigenständiges Repository mit `git init -b main`
initialisieren und den obigen Befehl optional nach Prüfung der CLI-Verfügbarkeit
ausführen. Ein bestehendes übergeordnetes Repository nicht neu initialisieren
oder umbenennen.

## Bauen, Upload und Monitor

Alle Befehle im Projektverzeichnis ausführen:

```sh
pio project config --json-output
pio run -e esp32dev
pio device list
pio run -e esp32dev -t upload
pio device monitor -e esp32dev
```

Der erste Build kann Toolchain und Arduino-Framework herunterladen.
`esp32dev` ist die Standardumgebung und verwendet Debug-Symbole sowie
`CORE_DEBUG_LEVEL=4`. Für einen optimierten Release-Build mit Info-Logging:

```sh
pio run -e esp32dev-release
pio run -e esp32dev-release -t upload
pio device monitor -e esp32dev-release
```

Upload und Monitor immer für dieselbe Umgebung verwenden. Einen laufenden Monitor
vor einem Upload schließen; mit `Ctrl+C` beenden. Bei mehreren Geräten nach
`pio device list` gezielt `upload_port` und `monitor_port` in `platformio.ini`
setzen. Bevorzugt den Port einmalig angeben, ohne gemeinsame Konfiguration zu ändern:

```sh
pio run -e esp32dev -t upload --upload-port <PORT>
pio device monitor -e esp32dev --port <PORT>
```

`<PORT>` durch den identifizierten Geräteport ersetzen, ohne die Winkelklammern.
Keine maschinenspezifischen Ports ungeprüft ins Git übernehmen. Das Öffnen des
Monitors kann das Board über DTR/RTS zurücksetzen; diese Leitungen nicht ohne
boardbezogenen Grund fest einstellen. Periodische Statusmeldungen sind auch dann
nützlich, wenn die Startmeldung verpasst wurde.

## Upload-Geschwindigkeit

`upload_speed = 921600` ist ein schneller Ausgangswert, **kein garantiertes
Hardware-Maximum**. USB-UART-Chip, Treiber, Kabel und Stromversorgung bestimmen
die zuverlässige Geschwindigkeit. Bei Fehlern auf `460800`, dann `115200`
reduzieren. Die Board-Definition selbst verwendet standardmäßig 460800 Baud.
Es gibt keinen automatischen Fallback. Eine Änderung der Upload-Geschwindigkeit
verändert weder `Serial.begin()` noch die 115200 Baud des Monitors.

Bei Verbindungsproblemen USB-Datenkabel, Treiber und Port prüfen. Manche Boards
benötigen die BOOT-Taste während des Verbindungsaufbaus. Upload ersetzt Firmware;
keinen vollständigen Flash-Erase ohne bewusste Entscheidung ausführen.

## Farben, Zeitstempel und Stacktraces

- `monitor_speed = 115200` passt zu `Serial.begin(115200)`.
- `direct` erhält ANSI-Farbsequenzen der Firmware.
- `time` ergänzt Empfangszeitstempel des Rechners, keine Geräte-Echtzeituhr.
- `esp32_exception_decoder` übersetzt passende Crash-Adressen in Funktionsnamen
  und, soweit Symbole vorhanden sind, Quelldateien und Zeilen.

Der Decoder benötigt die zur geflashten Firmware gehörende
`.pio/build/<umgebung>/firmware.elf`. Für Crash-Analysen die ELF-Datei behalten,
denselben Build nicht vorher ersetzen und bevorzugt `esp32dev` verwenden.
Der Decoder ist kein Live-Debugger; JTAG-Debugging erfordert zusätzliche Hardware.
Den veralteten `colorize`-Filter und `monitor_raw` nicht aktivieren: Raw-Modus
umgeht die benötigten Textfilter.

Optional serielle Ausgabe protokollieren:

```sh
pio device monitor -e esp32dev -f esp32_exception_decoder -f time -f direct -f log2file
```

Explizite `-f`-Argumente ersetzen die konfigurierte Filterliste, daher sind hier
alle Filter angegeben. Logs können sensible Daten enthalten und sind nicht für
Git gedacht. Debug-Logging erhöht Ausgabemenge und Firmwaregröße; Release-Logging
ist reduziert. Die regelmäßige Statusausgabe bleibt in beiden Umgebungen aktiv.

## Verifikation und optionaler Decoder-Test

Ein erfolgreicher Build beweist weder Upload noch Panic-Decodierung.
Konfigurationsprüfung, Debug-/Release-Builds, Filterprüfung und tatsächliche
Hardwarebeobachtungen getrennt protokollieren. Keine Testergebnisse aus anderen
Projekten übernehmen. BIN und ELF für beide Umgebungen prüfen und die exakt zum
Upload gehörende ELF behalten.

Für einen ausdrücklich freigegebenen Hardwaretest externe Lasten trennen, Port
auswählen, flashen und Startmeldung nach Reset sowie mindestens zehn Statuszeilen
beobachten. Den Monitor auch erst nach dem Start öffnen, um die fortlaufenden
Statusmeldungen zu prüfen. INFO-Text, Farben, Farbreset, Host-Zeitstempel und
Geräte-Uptime kontrollieren.

Ein echter Decoder-Test erfordert eine eigene Freigabe: Ein isoliertes temporäres
Debug-Projekt mit derselben Plattform, Board und Filterkette anlegen. Nur dessen
Firmware soll nach wenigen Sekunden an einer bekannten Quellzeile `abort()`
aufrufen. Dieses Testprojekt flashen und mit seiner passenden ELF überwachen;
ein echter Panic muss zur erwarteten Quelldatei/Funktion/Zeile aufgelöst werden.
Aufgelöste Boot-Adressen allein reichen nicht. Danach die behaltene normale
Firmware wiederherstellen und mindestens zehn Statuszeilen prüfen. Keinen
Crash-Befehl oder Absturz beim Start in den normalen Projektcode übernehmen.
Rohe Panic-Aufnahmen zusammen mit ihrer exakten ELF außerhalb versionierter
Build-Artefakte aufbewahren. Ein Offline-Test mit einer Adresse aus bekannter ELF
ist nützlich, aber kein echter Panic- oder Hardwaretest.

Die optionale `log2file`-Ausgabe landet unter `logs/`. Das gesamte Verzeichnis ist
unabhängig von den erzeugten Dateinamen ignoriert.

## Erweiterungen und Sicherheit

Bibliotheken bei Bedarf über `lib_deps` deklarieren und Versionen gezielt
festlegen. Board-Defaults für Flash, Partitionen und CPU beibehalten, solange die
Anwendung keine Änderungen braucht. WLAN-Zugangsdaten nicht im Quellcode ablegen;
`include/secrets.h` ist als lokaler, ignorierter Pfad vorgesehen, wird aber von
der Demo nicht verwendet. Ohne angeschlossene Hardware lassen sich nur Builds,
nicht Upload, Farben am Gerät oder echte Crash-Decodierung prüfen.
