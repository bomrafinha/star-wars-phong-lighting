---
description: "Regras de documentação trilíngue e organização de markdown"
applyTo: "**/*.md"
---

# Documentation Rules

## Obrigatório
- Manter paridade entre `README.md` (EN), `README.pt-BR.md` (PT-BR) e `README.es.md` (ES).
- Usar exclusivamente badges `style=plastic` (nunca misturar `flat`, `flat-square` ou `for-the-badge`).
- Usar links relativos com `/` (nunca caminhos absolutos locais como `file:///` ou `C:\`).
- Salvar sempre em UTF-8 sem BOM e fim de linha `LF`.
- Validar comandos, caminhos e controles contra o código-fonte real (`src/main.cpp`, `Makefile`, `CMakeLists.txt`).

## Proibido
- Inventar comandos, flags, métricas ou funcionalidades inexistentes.
- Adicionar badges dinâmicas incompatíveis com repositórios privados caso a visibilidade mude para privada.
