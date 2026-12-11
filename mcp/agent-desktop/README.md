# agent-desktop

https://github.com/vercel-labs/agent-desktop

Ermöglicht es einem Agenten, den Desktop des Nutzers zu steuern.

Das hat natürlich gewisse Implikationen, was die Sicherheit angeht.
Allerdings kann ein Agent den größten Teil sowieso 'heimlich' per Kommandozeile/Scripts steuern, ohne dass der Nutzer es merkt.

## Installation

```bash
npm install -g agent-desktop
agent-desktop status                # platform, permissions, supported surfaces

npx skills add https://github.com/vercel-labs/agent-desktop --skill agent-desktop
```