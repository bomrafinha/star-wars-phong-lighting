# Relatório de Arquivos de Apoio para IA

## Ambiente Detectado e Modo Aplicado
- **Ambientes:** Paridade completa **VS Code (GitHub Copilot) + Google Antigravity**.
- **Nível de cerimônia:** **Nível 2 — Intermediário** (projeto gráfico C++14/OpenGL multiplataforma Linux + Windows, sem banco de dados e sem risco operacional crítico).
- **Visibilidade do repositório GitHub:** `PUBLIC` (`bomrafinha/star-wars-phong-lighting`, branch padrão `master`).

## Arquivos Criados / Atualizados

| Onde | O que | Para que | Por que |
| :--- | :--- | :--- | :--- |
| `AGENTS.md` | Instruções raiz universais | Fonte única de verdade para Antigravity e agentes compatíveis | Reúne invariantes de vértice/shader, build real, convenções de commit/versionamento e mapa de apoio |
| `GEMINI.md` | Arquivo ponte curto | Redirecionar o Gemini/Antigravity para `AGENTS.md` | Evita duplicação de regras detalhadas |
| `.github/copilot-instructions.md` | Instruções globais do VS Code Copilot | Paridade semântica com `AGENTS.md` | Suporte nativo ao VS Code Copilot |
| `.github/instructions/cpp-opengl.instructions.md` | Regra escopada (`**/*.{cpp,h,vert,frag}`) | Proteger invariantes de normais, `glm::radians`, `deltaTime` e portabilidade | Evita regressão dos bugs corrigidos (`HexagonalPrism`, `Plate`, `TieWing`, `main.cpp`) |
| `.github/instructions/documentation.instructions.md` | Regra escopada (`**/*.md`) | Garantir paridade EN/PT-BR/ES, `style=plastic` e links relativos | Alinhamento com `PADRAO_DOCUMENTACAO.md` |
| `.agents/rules/cpp-opengl.md` | Espelho da instrução C++/OpenGL | Ativação nativa no Antigravity | Paridade VS Code ↔ Antigravity |
| `.agents/rules/documentation.md` | Espelho da instrução de documentação | Ativação nativa no Antigravity | Paridade VS Code ↔ Antigravity |
| `.agents/skills.json` | Referência compartilhada | Apontar para `../.github/skills` | Fonte única de verdade sem duplicar skills |
| `.github/skills/build-and-verify/SKILL.md` | Skill reutilizável | Compilar e validar shaders/texturas/links | Fluxo repetitivo de verificação do projeto |
| `.github/workflows/build.yml` | GitHub Actions CI | Compilar em `ubuntu-latest` e `windows-latest` | Garantir portabilidade real Linux + Windows |
| `.vscode/*.json` e `star-wars-phong-lighting.code-workspace` | Configuração VS Code | Build/Run/Debug e IntelliSense cross-platform | Substitui arquivos legados do Code::Blocks (`.cbp`, `.depend`, `.layout`) |
| `.gitignore` | Regras de exclusão | Ignorar `build/`, binários, caches e guias locais temporários | Evita versionar artefatos gerados |

## O que Foi Intencionalmente Omitido
- **Banco de dados (`db-first` / regras SQL):** o projeto não usa banco de dados.
- **MCP (`.vscode/mcp.json`, `.agents/mcp_config.json`, política MCP):** não há servidor MCP homologado nem necessário para este projeto.
- **Hooks `PreToolUse`/`PostToolUse` e agentes especializados:** projeto pequeno/intermediário sem risco operacional crítico; manter apenas instruções, regras escopadas e 1 skill evita engessamento.

## Pendências / Decisões em Aberto
- Os arquivos-guia locais (`PADRAO_PROJETO_IA.md`, `PADRAO_DOCUMENTACAO.md`, `PROMPT_POSTAGEM_COMUNIDADE.md`) foram mantidos no disco e adicionados ao `.gitignore` para não sujar o repositório. Confirme se deseja removê-los ou mantê-los localmente.
- A captura automática de screenshot (`documentation/images/scene.png`) depende de ambiente gráfico/driver OpenGL 3.3 ou Mesa em software (`xvfb-run`).
