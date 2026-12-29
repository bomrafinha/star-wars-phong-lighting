---
description: "Regras para código C++14 e shaders GLSL 330 core com iluminação Phong"
applyTo: "**/*.{cpp,h,vert,frag}"
---

# C++ / OpenGL & GLSL Rules

## Obrigatório
- Usar o layout de vértice padrão de **8 floats** (`pos(3) + normal(3) + uv(2)`) com stride `8 * sizeof(float)` em toda geometria iluminada.
- Calcular normais externas reais e normalizadas (considerando inclinação em prismas/troncos e produto vetorial em faces planas).
- No vertex shader (`shaders/phong.vert`), usar `mat3(transpose(inverse(model))) * aNormal`.
- Converter graus com `glm::radians(angle)` antes de passar para `glm::rotate`.
- Usar `deltaTime` para velocidades de câmera, luz e intensidade (independente de FPS).
- Atualizar o aspect ratio com `glfwGetFramebufferSize` e proteger contra `fbHeight == 0`.
- Manter portabilidade Linux/Windows (sem headers exclusivos de um SO sem `#ifdef`).

## Proibido
- Multiplicar `glm::mat4(1.0f) * s` (corrompe a componente `w` e a matriz normal).
- Usar caminhos absolutos para shaders ou texturas.
- Criar VBO/EBO com índices não utilizados em `glDrawArrays`.
- Usar `location 1` para coordenadas de textura em geometrias iluminadas.

## Validação
- Compilar sem erros (e revisar warnings) com `make` (Linux), `mingw32-make` (Windows) ou `cmake --build build`.
