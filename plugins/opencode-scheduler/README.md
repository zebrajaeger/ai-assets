# opencode-scheduler

**Zeitgesteuerte Aufgaben für OpenCode** 

- https://www.npmjs.com/package/@zebrajaeger/opencode-scheduler
- https://github.com/zebrajaeger/opencode-scheduler/blob/HEAD/README.de.md

## Motivation

Bei **langlaufenden Tasks** (SmokeTests im DocConverter) hat mich genervt, 
dass ich immer wieder **manuell nach dem Status fragen** musste.

Ich wollte einfach alle 5 Minuten den Status sehen, ohne dass ich mich darum kümmern muss.

OpenCode zeigte sich verständnisvoll bei meinem Wunsch, konnte ihn aber nicht erfüllen. 
Deshalb entstand während der Smoketests dieses Plugin...

## Installation

Die Basic-Installation ist einfach, beschränkt aber sicherheitshalber 
- die maximale Laufzeit auf 1 Stunde und 
- den Mindestabstand zwischen zwei Tasks auf 30 Sekunden.

```sh
```json
{
  "plugins": ["@zebrajaeger/opencode-scheduler"]
}
```

Wer die Standardwerte ändern möchte, kann das mit Optionen tun:
```json
{
  "plugins": [
    {
      "package": "@zebrajaeger/opencode-scheduler",
      "options": {
        "defaultMaxLifetimeSeconds": 3600,
        "minimumSpacingSeconds": 30
      }
    }
  ]
}
```

## Usage

### Hallo
```text
Sag mir in einer Minute "Hallo"
```

### Status
```text
Starte sie Smoketests und sag mir alle 5 Minuten den Status
```