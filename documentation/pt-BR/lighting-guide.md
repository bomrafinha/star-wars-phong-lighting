# Guia de Iluminação Phong

O projeto implementa o **modelo de iluminação Phong** em tempo real nos shaders `shaders/phong.vert` e `shaders/phong.frag`.

## Os 3 Componentes

1. **Ambiente (`ambient`)** — luz base uniforme que evita áreas totalmente pretas.
   - Fórmula: `ambient = light.ambient * texColor`
   - Padrão: `0.2` (faixa `0.0`–`1.0`, teclas `1`/`2`).
2. **Difusa (`diffuse`)** — sombreamento dependente do ângulo entre a normal da superfície e a direção da luz.
   - Fórmula: `diffuse = light.diffuse * max(dot(norm, lightDir), 0.0) * texColor`
   - Padrão: `0.8` (faixa `0.0`–`2.0`, teclas `3`/`4`).
3. **Especular (`specular`)** — reflexo brilhante dependente da posição da câmera e do expoente `material.shininess` (`32.0`).
   - Fórmula: `specular = light.specular * pow(max(dot(viewDir, reflectDir), 0.0), material.shininess) * material.specular`
   - Padrão: `1.0` (faixa `0.0`–`3.0`, teclas `5`/`6`).

## Layout de Vértices e Matriz Normal

Todas as malhas iluminadas (`Cube`, `Sphere`, `Cylinder`, `Hexagon`, `HexagonalPrism`, `Plate`, `TieWing`) fornecem **8 floats por vértice**:

- `location 0`: posição (`x, y, z`) — offset `0`
- `location 1`: normal (`nx, ny, nz`) — offset `3 * sizeof(float)`
- `location 2`: UV (`u, v`) — offset `6 * sizeof(float)`

No vertex shader (`shaders/phong.vert`), as normais são transformadas com a **matriz normal**:

```glsl
Normal = mat3(transpose(inverse(model))) * aNormal;
```

Isso garante que escalas não-uniformes não distorçam a perpendicularidade das normais em relação à superfície.
