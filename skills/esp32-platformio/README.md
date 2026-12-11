# ESP32 PlatformIO Skill

Erstellt ein **Arduino-Projekt für das klassische DOIT ESP32 DevKit V1**. Der
Skill enthält eine direkt verwendbare Vorlage, Debug-/Release-Konfiguration,
farbige serielle Ausgabe mit Zeitstempeln und Exception-Decoder sowie
eine englische `README.md` als GitHub-Einstieg und eine `README_DE.md` für das
erzeugte Projekt.

Standardmäßig werden keine GPIO-Ausgänge geschaltet. Ein LED-Blinken ist nach
Prüfung der Verdrahtung mit `-DENABLE_STATUS_LED=1` optional aktivierbar.

## Installation je Agent

Den **gesamten Ordner** `esp32-platformio` kopieren, nicht nur `SKILL.md`:

| Agent | Im Zielprojekt ablegen unter | Aufruf |
| --- | --- | --- |
| OpenCode | `.opencode/skills/esp32-platformio/` | `@esp32-platformio Lege das Projekt in ./firmware an.` |
| Codex | `.agents/skills/esp32-platformio/` | `$esp32-platformio Lege das Projekt in ./firmware an.` |
| Claude Code | `.claude/skills/esp32-platformio/` | `/esp32-platformio Lege das Projekt in ./firmware an.` |

Alternativ global installieren: OpenCode unter
`~/.config/opencode/skills/esp32-platformio/`, Codex unter
`~/.agents/skills/esp32-platformio/`, Claude Code unter
`~/.claude/skills/esp32-platformio/`. Falls der laufende Agent den Skill nicht
erkennt, Skills neu laden oder eine neue Sitzung starten. Der Repository-Ordner
`skills/` allein installiert den Skill nicht automatisch.

Die gemeinsamen `name`-/`description`-Metadaten verwenden das Agent-Skills-Format.
Die Installation und Ausführung in den drei Agenten ist dokumentiert, aber nicht
in allen Clients praktisch getestet. Zusätzliche `opencode.json` oder
`claude.json` sind für diesen dateibasierten Skill nicht erforderlich.

## Voraussetzungen und Verhalten

- PlatformIO Core oder VS Code mit PlatformIO IDE für Builds.
- Zielfolder angeben; vorhandene Dateien werden nicht ungefragt ersetzt.
- Neue eigenständige Projekte werden mit `git init -b main` initialisiert.
  Bestehende Repositories bleiben erhalten; bei abweichenden Branches oder einem
  übergeordneten Repository fragt der Skill nach.
- Falls die OpenSpec-CLI auf PATH vorhanden ist, wird im erzeugten Projekt
  `openspec init --tools opencode,claude,codex` ausgeführt. Fehlt sie, wird das
  nachvollziehbar übersprungen; keine automatische Installation per npm/npx.
- Builds können Framework und Toolchain herunterladen und benötigen dann
  Netzwerkzugriff sowie die entsprechenden Tool-Freigaben.
- Hardware erst für Upload und Monitor erforderlich. Beides wird nur auf
  ausdrücklichen Wunsch gestartet.
- Kein automatischer Git-Commit oder Push, keine globale Softwareinstallation.
- Nicht für ESP32-C3/S2/S3 oder reine ESP-IDF-Projekte vorgesehen.

## Vorlage

Die Dateien unter [template/](template/) können auch ohne Agent in ein neues
Projekt kopiert werden. Einstieg:
[deutsche Projektanleitung](template/README_DE.md) bzw.
[English project guide](template/README.md).

Manuelles Kopieren allein initialisiert weder Git noch OpenSpec; diese Schritte
führt der Agent beim Verwenden des Skills aus. Die README.md des erzeugten
Projekts ist englisch und wird von GitHub direkt angezeigt. Eine zusätzliche
README_EN.md wird dort nicht benötigt. Auch dieses Asset-Repository verwendet
README.md als englischen Einstieg und README_DE.md für die deutsche Anleitung.

Voreinstellungen: `platformio/espressif32 @ 9.0.0`, Arduino,
`esp32doit-devkit-v1`, Upload mit 921600 Baud (Fallback 460800/115200), Monitor mit
115200 Baud und `esp32_exception_decoder`, `time`, `direct`. Farben kommen aus
ANSI-Sequenzen der Firmware; der entfernte `colorize`-Filter wird nicht benötigt.

## Validierungsstand

[Prüfablauf](references/validation.md): Build, Filterinitialisierung,
Offline-Symbolauflösung und reale Hardwaretests werden getrennt bewertet.
Ein echter Panic-Test erfolgt nur nach eigener Freigabe in einem separaten
temporären Projekt mit anschließender Wiederherstellung der normalen Firmware.

Die Vorlage wurde mit PlatformIO Core 6.2.0 und Espressif32 9.0.0 in beiden
Umgebungen ohne Compilerwarnungen gebaut. Die drei Monitor-Filter wurden ohne
Portzugriff geladen; der Decoder konnte die Debug-ELF initialisieren und `direct`
erhielt ANSI-Sequenzen unverändert. Upload, erreichbare Baudrate und echte
Crash-Decodierung am Board sind nicht hardwaregetestet.

Nach den Ergänzungen wurden beide Umgebungen erneut ohne Compilerwarnungen
gebaut. Ein Offline-Test speiste einen synthetischen Backtrace mit einer aus der
gebauten ELF ermittelten `setup()`-Adresse durch die tatsächlich konfigurierte
Monitor-Filterkette: Funktion und Quellzeile wurden trotz Zeitstempel aufgelöst.
Das ist kein Nachweis eines echten Panics. Die Ignore-Regeln für `.pio/` und
beliebige Dateinamen unter `logs/` wurden ebenfalls geprüft.

Git-Initialisierung auf `main` und OpenSpec-Initialisierung mit CLI 1.16.1 wurden
in einem separaten temporären Projekt geprüft. OpenSpec erzeugte `openspec/`,
OpenCode-Dateien unter `.opencode/`, Claude-Code-Dateien unter `.claude/` und
Codex-Skills unter `.agents/skills/`. Im Asset-Repository wurde OpenSpec nicht
initialisiert.

## Quellen

- [PlatformIO Board-Konfiguration](https://docs.platformio.org/en/latest/boards/espressif32/esp32doit-devkit-v1.html)
- [PlatformIO Serial Monitor und Filter](https://docs.platformio.org/en/latest/core/userguide/device/cmd_monitor.html)
- [Gepinnte Espressif32-Plattform](https://github.com/platformio/platform-espressif32/tree/v9.0.0)
- [OpenCode Skills](https://opencode.ai/docs/skills/)
- [Codex Skills](https://developers.openai.com/codex/skills)
- [Claude Code Skills](https://code.claude.com/docs/en/skills)
