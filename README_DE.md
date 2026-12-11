# AI-Agenten-Assets

Wiederverwendbare MCP-Integrationen, Plugins, Commands, Skills,
Agentendefinitionen, Prompts und Vorlagen für **OpenCode**, **Codex** und
**Claude Code**.

[English documentation](README.md)

## Organisation

Die Kategorien liegen direkt im Projekt-Root. Innerhalb einer Kategorie hat jedes
Tool bzw. Asset seinen eigenen Ordner. Dort liegen die Anleitungen und
Konfigurationen für alle unterstützten Agenten zusammen, statt auf getrennte
Agentenstrukturen verteilt zu sein.

```text
.
├── AGENTS.md
├── LICENSE
├── README_DE.md
├── README.md
├── mcp/
│   ├── agent-desktop/
│   ├── gitnexus/
│   ├── imap-mcp-server/
│   ├── notifications/
│   ├── playwright/
│   └── REA/
├── plugins/
│   ├── context-mode/
│   ├── opencode-scheduler/
│   └── opencode-streamdeck-plugin/
├── commands/
│   ├── a-close/
│   └── z-close/
├── skills/
│   └── esp32-platformio/
├── agents/
├── prompts/
└── templates/
```

- **mcp:** MCP-Server und zugehörige Tool-Integrationen.
- **plugins:** Plugins und Erweiterungen für einzelne oder mehrere Agenten.
- **commands:** Wiederverwendbare Befehle und Arbeitsabläufe.
- **skills:** Je Skill ein Verzeichnis mit `SKILL.md` als Einstiegspunkt.
- **agents:** Spezialisierte Rollen und Agentendefinitionen.
- **prompts:** Wiederverwendbare Textbausteine und Aufgabenbeschreibungen.
- **templates:** Ausgangspunkte für neue Assets.

Leere Verzeichnisse enthalten eine `.gitkeep`, damit Git sie versioniert.

## Aufbau eines Tool-Ordners

Beispiel für ein Tool, das mehrere Agenten unterstützt:

```text
mcp/example-tool/
├── README.md       # Gemeinsame Beschreibung, Installation je Agent
├── opencode.json   # Konfiguration für OpenCode
├── claude.json     # Konfiguration für Claude Code
└── codex.toml      # Konfiguration für Codex, falls TOML benötigt wird
```

Nur tatsächlich unterstützte Konfigurationen hinzufügen. Die Dateinamen dienen
hier zur Zuordnung zum Agenten; sie sind nicht automatisch dessen native
Konfigurationsdateinamen. In der Tool-README dokumentieren, ob eine Datei ein
Konfigurationsfragment oder eine vollständige Konfiguration enthält und wo bzw.
wie sie eingebunden wird. Agentenspezifische Anleitungen stehen in eigenen
Abschnitten derselben README.

Commands liegen beispielsweise in `commands/a-close/a-close.md`, Skills in
`skills/example-skill/SKILL.md`. Zusätzliche Varianten, Anleitungen, Skripte und
Ressourcen bleiben beim jeweiligen Asset.

## Verwendung

### Verfügbarer Skill

[ESP32 PlatformIO](skills/esp32-platformio/README.md) erstellt ein Arduino-Projekt
für DOIT ESP32 DevKit V1 mit zweisprachigen READMEs, schnellem Upload, farbigem
Monitor mit Zeitstempeln und Exception-Decoder. Installation und Aufruf für
OpenCode, Codex und Claude Code stehen in der Skill-Anleitung.

### Allgemeiner Ablauf

1. Tool oder Asset in der passenden Kategorie auswählen.
2. Anleitung, Voraussetzungen, Berechtigungen und Unterstützung für den
   gewünschten Agenten prüfen.
3. Die beim Tool dokumentierte Installation befolgen und das passende
   Konfigurationsfragment gezielt übernehmen.

Die Verzeichnisse sind eine Quellsammlung, **keine automatisch erkannten
Konfigurationspfade**. Bestehende Agentenkonfigurationen nicht ungeprüft durch
Fragmente ersetzen. Formate und Installationspfade anhand der aktuellen
Dokumentation des jeweiligen Agenten prüfen. Nicht jedes Asset unterstützt alle
drei Agenten.

## Beiträge

Die Regeln in [AGENTS.md](AGENTS.md) beachten. Neue Asset-Namen verwenden
`kebab-case`; bestehende Namen bleiben erhalten. Zweck, unterstützte Agenten,
Voraussetzungen, Installation und erwartetes Ergebnis beim Tool dokumentieren.
Keine Zugangsdaten oder privaten Konfigurationen einchecken.

Eine `.gitkeep` entfernen, sobald ihr Verzeichnis echte Inhalte enthält.
Änderungen an Struktur und allgemeiner Verwendung in beiden READMEs nachziehen.
Vor Abschluss `git diff --check` ausführen und geänderte Dateien sowie relative
Links prüfen. Es gibt derzeit keine automatisierte Testsuite.

## Lizenz

Dieses Repository steht unter der [MIT-Lizenz](LICENSE).
