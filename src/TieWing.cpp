#include "TieWing.h"

TieWing::TieWing(glm::vec3 pos, glm::vec3 rot, glm::vec3 scl)
    : Object(pos, rot, scl) {
    init();
}

void TieWing::init() {

    // Vertices com normais: posição (3) + normal (3) + texcoord (2) = 8 floats
    float vertices2[] = {
        // Face esquerda (x=0.0, normal aponta para -X)
        0.0f, 0.0f, -0.6f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // A 1
        0.0f, 0.5f, -0.3f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // C 2
        0.0f, 0.0f,  0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // G 3

        0.0f, 0.5f, -0.3f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // C 2
        0.0f, 0.5f,  0.3f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // D 4
        0.0f, 0.0f,  0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // G 3

        0.0f, 0.5f,  0.3f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // D 4
        0.0f, 0.0f,  0.6f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // B 5
        0.0f, 0.0f,  0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // G 3

        0.0f, 0.0f,  0.6f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // B 5
        0.0f, -0.5f, 0.3f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // F 6
        0.0f, 0.0f,  0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // G 3

        0.0f, -0.5f,  0.3f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // F 6
        0.0f, -0.5f, -0.3f, -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // E 7
        0.0f, 0.0f,   0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // G 3

        0.0f, -0.5f, -0.3f, -1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // E 7
        0.0f, 0.0f, -0.6f,  -1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // A 1
        0.0f, 0.0f,   0.0f, -1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // G 3
        
        // Face direita (x=0.1, normal aponta para +X)
        0.1f, 0.0f, -0.6f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // A1 8
        0.1f, 0.5f, -0.3f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // C1 9
        0.1f, 0.0f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // G1 10

        0.1f, 0.5f, -0.3f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // C1 9
        0.1f, 0.5f,  0.3f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // D1 11
        0.1f, 0.0f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // G1 10

        0.1f, 0.5f,  0.3f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // D1 11
        0.1f, 0.0f,  0.6f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // B1 12
        0.1f, 0.0f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // G1 10

        0.1f, 0.0f,  0.6f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // B1 12
        0.1f, -0.5f, 0.3f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // F1 13
        0.1f, 0.0f,  0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // G1 10

        0.1f, -0.5f,  0.3f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // F1 13
        0.1f, -0.5f, -0.3f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // E1 14
        0.1f, 0.0f,   0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // G1 10

        0.1f, -0.5f, -0.3f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, // E1 14
        0.1f, 0.0f,  -0.6f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, // A1 8
        0.1f, 0.0f,   0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 1.0f, // G1 10

        // Bordas (normais externas reais perpendiculares a cada aresta do hexágono)
        // Aresta A(0,-0.6) -> C(0.5,-0.3): normal (0, 0.5145, -0.8575)
        0.0f, 0.0f, -0.6f, 0.0f,  0.5145f, -0.8575f, 1.0f, 1.0f, // A 1
        0.1f, 0.0f, -0.6f, 0.0f,  0.5145f, -0.8575f, 1.0f, 0.0f, // A1 8
        0.1f, 0.5f, -0.3f, 0.0f,  0.5145f, -0.8575f, 0.0f, 0.0f, // C1 9
        0.1f, 0.5f, -0.3f, 0.0f,  0.5145f, -0.8575f, 1.0f, 1.0f, // C1 9
        0.0f, 0.5f, -0.3f, 0.0f,  0.5145f, -0.8575f, 1.0f, 0.0f, // C 2
        0.0f, 0.0f, -0.6f, 0.0f,  0.5145f, -0.8575f, 0.0f, 0.0f, // A 1

        // Aresta C(0.5,-0.3) -> D(0.5,0.3): normal (0, 1.0, 0.0)
        0.0f, 0.5f, -0.3f, 0.0f,  1.0f,  0.0f, 1.0f, 1.0f, // C 2
        0.1f, 0.5f, -0.3f, 0.0f,  1.0f,  0.0f, 1.0f, 0.0f, // C1 9
        0.1f, 0.5f,  0.3f, 0.0f,  1.0f,  0.0f, 0.0f, 0.0f, // D1 11
        0.1f, 0.5f,  0.3f, 0.0f,  1.0f,  0.0f, 1.0f, 1.0f, // D1 11
        0.0f, 0.5f,  0.3f, 0.0f,  1.0f,  0.0f, 1.0f, 0.0f, // D 4
        0.0f, 0.5f, -0.3f, 0.0f,  1.0f,  0.0f, 0.0f, 0.0f, // C 2

        // Aresta D(0.5,0.3) -> B(0,0.6): normal (0, 0.5145, 0.8575)
        0.0f, 0.5f,  0.3f, 0.0f,  0.5145f,  0.8575f, 1.0f, 1.0f, // D 4
        0.1f, 0.5f,  0.3f, 0.0f,  0.5145f,  0.8575f, 1.0f, 0.0f, // D1 11
        0.1f, 0.0f,  0.6f, 0.0f,  0.5145f,  0.8575f, 0.0f, 0.0f, // B1 12
        0.1f, 0.0f,  0.6f, 0.0f,  0.5145f,  0.8575f, 1.0f, 1.0f, // B1 12
        0.0f, 0.0f,  0.6f, 0.0f,  0.5145f,  0.8575f, 1.0f, 0.0f, // B 5
        0.0f, 0.5f,  0.3f, 0.0f,  0.5145f,  0.8575f, 0.0f, 0.0f, // D 4

        // Aresta B(0,0.6) -> F(-0.5,0.3): normal (0, -0.5145, 0.8575)
        0.0f, 0.0f,  0.6f, 0.0f, -0.5145f,  0.8575f, 1.0f, 1.0f, // B 5
        0.1f, 0.0f,  0.6f, 0.0f, -0.5145f,  0.8575f, 1.0f, 0.0f, // B1 12
        0.1f, -0.5f, 0.3f, 0.0f, -0.5145f,  0.8575f, 0.0f, 0.0f, // F1 13
        0.1f, -0.5f, 0.3f, 0.0f, -0.5145f,  0.8575f, 1.0f, 1.0f, // F1 13
        0.0f, -0.5f, 0.3f, 0.0f, -0.5145f,  0.8575f, 1.0f, 0.0f, // F 6
        0.0f, 0.0f,  0.6f, 0.0f, -0.5145f,  0.8575f, 0.0f, 0.0f, // B 5

        // Aresta F(-0.5,0.3) -> E(-0.5,-0.3): normal (0, -1.0, 0.0)
        0.0f, -0.5f,  0.3f, 0.0f, -1.0f,  0.0f, 1.0f, 0.0f, // F 6
        0.1f, -0.5f,  0.3f, 0.0f, -1.0f,  0.0f, 1.0f, 1.0f, // F1 13
        0.1f, -0.5f, -0.3f, 0.0f, -1.0f,  0.0f, 0.0f, 1.0f, // E1 14
        0.1f, -0.5f, -0.3f, 0.0f, -1.0f,  0.0f, 0.0f, 1.0f, // E1 14
        0.0f, -0.5f, -0.3f, 0.0f, -1.0f,  0.0f, 0.0f, 1.0f, // E 7
        0.0f, -0.5f,  0.3f, 0.0f, -1.0f,  0.0f, 1.0f, 0.0f, // F 6

        // Aresta E(-0.5,-0.3) -> A(0,-0.6): normal (0, -0.5145, -0.8575)
        0.0f, -0.5f, -0.3f, 0.0f, -0.5145f, -0.8575f, 1.0f, 1.0f, // E 7
        0.1f, -0.5f, -0.3f, 0.0f, -0.5145f, -0.8575f, 1.0f, 0.0f, // E1 14
        0.1f,  0.0f, -0.6f, 0.0f, -0.5145f, -0.8575f, 0.0f, 0.0f, // A1 8
        0.1f,  0.0f, -0.6f, 0.0f, -0.5145f, -0.8575f, 1.0f, 1.0f, // A1 8
        0.0f,  0.0f, -0.6f, 0.0f, -0.5145f, -0.8575f, 1.0f, 0.0f, // A 1
        0.0f, -0.5f, -0.3f, 0.0f, -0.5145f, -0.8575f, 0.0f, 0.0f  // E 7
    };

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices2), vertices2, GL_STATIC_DRAW);

    // position attribute
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    // normal attribute
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    // tex coords attribute
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

void TieWing::draw(Shader &shader, glm::mat4 model) {

    model = glm::translate(model, position);
    model = glm::scale(model, scale);

    shader.setMat4("model", model);

    glBindVertexArray(VAO);
    //glDrawElements(GL_TRIANGLES, 9, GL_UNSIGNED_INT, 0);
    glDrawArrays(GL_TRIANGLES, 0, 72);
    glBindVertexArray(0);
}
