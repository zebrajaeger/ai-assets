# GitNexus

**GitNexus** ist ein Open-Source-Tool für **Code-Analyse mit Fokus auf KI-Agents**.
 
Es verwandelt ein komplettes Repository in einen **Knowledge Graph (Wissensgraph)**, sodass Tools oder LLMs den Code nicht mehr nur als Text sehen, sondern als zusammenhängendes System.

- Github https://github.com/abhigyanpatwari/GitNexus
- Homepage https://github.com/abhigyanpatwari/GitNexus#readme
- Npmjs https://www.npmjs.com/package/gitnexus

## Installation

```bash
npm install -g gitnexus
```

## Verwendung im Projekt

### Einmalig initialisieren
```bash
gitnexus init
```

### Repository analysieren / knowledge graph erstellen
```bash
gitnexus analyze
```

## Mehr Beschreibung / Erklärung

- **Indexiert ein Codebase vollständig**
    - Dateien, Funktionen, Klassen
    - Imports, Dependencies, Call Chains

- Baut daraus einen **Graphen**
    - zeigt Beziehungen wie „wer ruft wen auf“
    - erkennt funktionale Cluster und Execution Flows ([DeepWiki](https://deepwiki.com/abhigyanpatwari/GitNexus?utm_source=chatgpt.com "abhigyanpatwari/GitNexus | DeepWiki"))

- Stellt diese Infos bereit über:
    - CLI
    - Web UI („chatte mit deinem Repo“)
    - MCP (Model Context Protocol) für AI-Tools ([GitHub](https://github.com/abhigyanpatwari/GitNexus?utm_source=chatgpt.com "GitHub - abhigyanpatwari/GitNexus: GitNexus: The Zero-Server Code ..."))


---
### 🧠 Warum das interessant ist

Normale AI-Coding-Tools sehen Code oft nur als Text → Kontext fehlt.

GitNexus löst genau dieses Problem („context fragmentation“):
- erkennt Abhängigkeiten
- versteht Architektur
- kann Auswirkungen von Änderungen analysieren ([DeepWiki](https://deepwiki.com/abhigyanpatwari/GitNexus?utm_source=chatgpt.com "abhigyanpatwari/GitNexus | DeepWiki"))
  Beispiel:
> Statt nur `validate()` zu ändern, weiß das Tool, dass 47 Funktionen davon abhängen. ([Big Hat Group Inc.](https://www.bighatgroup.com/blog/gitnexus-zero-server-code-intelligence-ai-development/?utm_source=chatgpt.com "GitNexus: The Zero-Server Code Intelligence Engine Reshaping AI ..."))

---
### ⚙️ Typische Features
- **Impact Analysis**: Was passiert, wenn ich Code ändere?
- **Debugging über Call Chains**
- **Refactoring mit Abhängigkeitswissen**
- **Automatische Architektur-Dokumentation**
- **Suche über Code + Semantik (Embeddings)** ([GitHub](https://github.com/abhigyanpatwari/GitNexus/tree/main/gitnexus?utm_source=chatgpt.com "GitNexus/gitnexus at main · abhigyanpatwari/GitNexus · GitHub"))

---

### 🏗️ Technisch
- läuft **lokal / client-side** („zero-server“) ([GitHub](https://github.com/abhigyanpatwari/GitNexus/tree/main/gitnexus?utm_source=chatgpt.com "GitNexus/gitnexus at main · abhigyanpatwari/GitNexus · GitHub"))
- speichert Graph lokal (`.gitnexus/`)
- nutzt AST-Parsing + Graph-Datenbank
- unterstützt viele Sprachen (TS, Python, Java, etc.) ([GitHub](https://github.com/abhigyanpatwari/GitNexus/tree/main/gitnexus?utm_source=chatgpt.com "GitNexus/gitnexus at main · abhigyanpatwari/GitNexus · GitHub"))
