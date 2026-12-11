# context-mode

It keeps tool output out of your agent's context window and keeps all usage data on your machine.

A coding agent reads files, runs commands and fetches pages, and every result goes into its context window. The Context Mode plugin runs that work in a local sandbox, keeps the full output in a SQLite index on your machine, and gives the agent the part it asks for.

Quelle: https://github.com/mksglu/context-mode

## Installation

Mit `dai_picker` auswählen. Er trägt das npm-Paket `context-mode` aus `opencode.json` in die OpenCode-Config ein. Von Hand:

```bash
opencode plugin add context-mode
```

Läuft mit OpenCode V1 und V2. Braucht Node 24.15 oder neuer, unter Windows zusätzlich Git for Windows (Git Bash).

## See the saving

### Claude
```text
/ctx-stats
```

### Codex
```text
$ctx-stats
```

### Opencode
```text
Call ctx_stats and show me the report.
```

### Stats CLI
```text
context-mode stats
```