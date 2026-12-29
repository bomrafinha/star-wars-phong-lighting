---
name: build-and-verify
description: "Compila o projeto C++14/OpenGL e valida integridade de shaders, assets e links de documentação"
argument-hint: "[release|debug|clean]"
user-invocable: true
disable-model-invocation: false
---

# Build and Verify

## Quando usar
Sempre que alterar código em `src/`, `include/`, `shaders/`, `assets/`, `Makefile` ou `CMakeLists.txt`.

## Procedimento
1. **Compilar (Linux):** `make clean && make` (ou `make debug` para depuração).
   **Compilar (Windows MinGW):** `mingw32-make clean && mingw32-make`.
   **CMake (multiplataforma):** `cmake -B build && cmake --build build`.
2. **Checar shaders e texturas referenciados:** confirmar que todo arquivo em `shaders/` e `assets/textures/` aberto em `src/main.cpp` e `src/Skybox.cpp` existe no disco.
3. **Checar ausência de caminhos absolutos e links quebrados** nos arquivos `.md` e `.vscode/`.
4. **Execução rápida (quando houver servidor gráfico):** rodar `./build/star-wars-phong-lighting` a partir da raiz do projeto e validar controles de câmera (`WASD`/`E`/`C`, botão direito, scroll, `R`) e luz (`I`/`J`/`K`/`L`/`U`/`O`, `1`-`6`, `T`).

## Resultado esperado
Compilação com código de saída `0`, shaders/texturas presentes e zero referências quebradas.
