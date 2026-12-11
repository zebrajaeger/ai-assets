# IMAP

Zugriff auf IMAP-Server, um E-Mails zu lesen und zu verarbeiten.

Es gibt einen READ-ONLY-Modus, der nur das Lesen von E-Mails erlaubt.
In diesem Modus werden keine Änderungen am Server vorgenommen.

- https://github.com/nikolausm/imap-mcp-server
- https://www.npmjs.com/package/imap-mcp-server

## Konfiguration

```bash
npx -p imap-mcp-server imap-setup
```

Öffnet den Browser auf http://localhost:3000

Die Konfiguration wird unter `~/.imap-mcp-server` verschlüsselt gespeichert.

## Beispiel

```text
Suche alle Rechnungen in allen Emails in 2025 und erzeuge daraus ein csv, welches ich mit excel öffnen kann
```