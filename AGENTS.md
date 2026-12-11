# Repository guidelines

## Purpose and layout

This repository stores reusable skills, commands, agent definitions, prompts, and
templates for OpenCode, Codex, and Claude Code. It is an asset collection, not an
application or an automatically installed agent configuration.

- `mcp/`: MCP servers and related tool integrations.
- `plugins/`: agent plugins and extensions.
- `commands/`: reusable commands and workflows.
- `skills/`: reusable skills.
- `agents/`: specialized agent definitions.
- `prompts/`: reusable prompts and task descriptions.
- `templates/`: starting points for new assets.
- `README.md`: English entry point displayed on GitHub.
- `README_DE.md`: equivalent German documentation; keep both READMEs in sync.
- `LICENSE`: MIT license for this repository.

## Adding or changing assets

- Organize by category, then by tool or asset. Keep instructions and configuration
  for all supported agents together in that tool's directory. Do not introduce
  root-level `opencode/`, `codex/`, `claude/`, or `shared/` hierarchies.
- Use a tool-local `README.md` for purpose, setup, and agent-specific instructions.
  Clearly state which agents are supported; do not imply untested compatibility.
- Keep agent-specific configuration snippets beside the README, for example
  `mcp/example-tool/opencode.json` and `mcp/example-tool/claude.json`.
  Add configuration only for supported integrations, not as empty placeholders.
  These filenames label repository assets; installation paths and native formats
  still depend on the target agent. Codex configuration may require TOML rather
  than JSON. Document whether each file is a snippet or a complete configuration.
- Use lowercase kebab-case for new asset files and directories. Preserve required
  filenames such as `SKILL.md` and `AGENTS.md`.
- Store each skill in its own directory with a `SKILL.md` entry point, for example
  `skills/example-skill/SKILL.md`. Keep supporting resources beside it.
- Store each command in its own directory, for example
  `commands/example-command/example-command.md`, with any agent-specific variants
  and usage instructions alongside it.
- Write commands, prompts, and agent definitions as Markdown unless the target
  tool requires another format. Follow that tool's current conventions.
- State the intended agent, purpose, prerequisites, inputs, and expected result
  where relevant. Document required tools, permissions, and setup explicitly.
- Treat these directories as source organization, not native discovery paths.
  Document installation and invocation for the target agent when adding an asset;
  do not assume that copying a file works identically across all three agents.
- Keep `.gitkeep` in otherwise empty directories. Remove it when adding real
  content to that directory; restore it if the directory becomes empty again.
- Update both READMEs when changing the layout or repository-wide usage guidance.
- Never commit credentials, tokens, private keys, personal configuration, or
  machine-specific absolute paths. Use clearly marked placeholders in examples.
- Preserve third-party attribution and check license compatibility before adding
  external assets.

## Validation

There is no build or test suite yet. Before finishing a change:

- Check Markdown formatting, relative links, and referenced file paths.
- Check that instructions match the intended agent and distinguish tested behavior
  from assumptions. Report any validation that could not be performed.
- Review `git diff --check`, the diff, and `git status --short` for unintended files
  or sensitive content.

Do not install assets into user-level agent configuration or execute bundled
commands merely to document them unless the user explicitly requests it.
