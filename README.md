# AI Agent Assets

Reusable MCP integrations, plugins, commands, skills, agent definitions, prompts,
and templates for **OpenCode**, **Codex**, and **Claude Code**.

[Deutsche Dokumentation](README_DE.md)

## Organization

Categories live directly at the project root. Each tool or asset has its own
directory within a category. Instructions and configuration for all supported
agents live together there rather than in separate agent hierarchies.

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

- **mcp:** MCP servers and related tool integrations.
- **plugins:** Plugins and extensions for one or more agents.
- **commands:** Reusable commands and workflows.
- **skills:** One directory per skill, with `SKILL.md` as its entry point.
- **agents:** Specialized roles and agent definitions.
- **prompts:** Reusable text snippets and task descriptions.
- **templates:** Starting points for new assets.

Empty directories contain a `.gitkeep` so Git tracks them.

## Tool directory layout

Example of a tool supporting multiple agents:

```text
mcp/example-tool/
├── README.md       # Shared description, installation per agent
├── opencode.json   # OpenCode configuration
├── claude.json     # Claude Code configuration
└── codex.toml      # Codex configuration, if TOML is required
```

Only add configurations that are actually supported. These filenames identify
the target agent within this repository; they are not automatically that agent's
native configuration filenames. Document in the tool README whether a file is a
configuration snippet or a complete configuration, and where or how to apply it.
Keep agent-specific instructions in separate sections of that same README.

Commands live in paths such as `commands/a-close/a-close.md`, and skills in
`skills/example-skill/SKILL.md`. Keep additional variants, instructions, scripts,
and resources alongside the respective asset.

## Usage

### Available skill

[ESP32 PlatformIO](skills/esp32-platformio/README.md) creates an Arduino project
for DOIT ESP32 DevKit V1 with bilingual READMEs, fast upload, colored monitoring
with timestamps, and exception decoding. The skill guide documents installation
and invocation for OpenCode, Codex, and Claude Code.

### General workflow

1. Select a tool or asset in the appropriate category.
2. Review its instructions, prerequisites, permissions, and support for the
   desired agent.
3. Follow the installation instructions documented with the tool and apply the
   relevant configuration snippet selectively.

These directories are a source collection, **not automatically discovered
configuration paths**. Do not blindly replace existing agent configurations with
snippets. Verify formats and installation paths against the agent's current
documentation. Not every asset supports all three agents.

## Contributing

Follow [AGENTS.md](AGENTS.md). Use `kebab-case` for new asset names; preserve
existing names. Document purpose, supported agents, prerequisites, installation,
and expected result alongside the tool. Never commit credentials or private
configuration.

Remove a directory's `.gitkeep` once the directory contains actual content. Keep
both READMEs in sync when changing the structure or general usage guidance.
Before finishing, run `git diff --check` and review changed files and relative
links. There is currently no automated test suite.

## License

This repository is licensed under the [MIT License](LICENSE).
