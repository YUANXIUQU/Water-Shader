#include "stb_image.h"
#include "BaseTerrain.h"
#include <vector>
#include <iostream>

BaseTerrain::BaseTerrain() :
    hightmapShader("heightmapVert.txt", "heightmapFrag.txt")
{

    modelMat = glm::translate(glm::mat4(1.0), glm::vec3(0, -10, 0));
    _VAO = 0;
    int w, h, nChannels;
    unsigned char* data = stbi_load("iceland.png", &w, &h, &nChannels, 0);
    if (!data)
    {
        std::cout << "Failed to load heightmap!" << std::endl;
        return;
    }
    std::vector<glm::vec3> positions;
    float yScale = 64.0f / 256.0f, yShift = 16.0f;
    for (unsigned int i = 0; i < h; i++)
    {
        for (unsigned int j = 0; j < w; j++)
        {
            unsigned char* texel = data + (j + w * i) * nChannels;
            // raw height at coordinate
            unsigned char y = texel[0];

            // vertex
            float x = (-h / 2.0f + i * h / (float)h);        // v.x
            float ypos = ((int)y * yScale - yShift); // v.y
            float z = (-w / 2.0f + j * w / (float)w);        // v.z

            positions.push_back(glm::vec3(x, ypos, z));
        }
    }
    stbi_image_free(data);
    glGenVertexArrays(1, &_VAO);
    glBindVertexArray(_VAO);

    //Position
    glGenBuffers(1, &_positionVBO);
    glBindBuffer(GL_ARRAY_BUFFER, _positionVBO);
    glBufferData(GL_ARRAY_BUFFER, positions.size() * sizeof(glm::vec3), positions.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(0);

    //EBO
    std::vector<unsigned int> indices;
    for (unsigned int i = 0; i < h - 1; i++)       // for each row 
    {
        for (unsigned int j = 0; j < w - 1; j++)      // for each column
        {
            unsigned int v0 = i * w + j;
            unsigned int v1 = v0 + 1;
            unsigned int v2 = v0 + w;
            unsigned int v3 = v2 + 1;

            // first triangle
            indices.push_back(v0);
            indices.push_back(v2);
            indices.push_back(v1);

            // second triangle
            indices.push_back(v1);
            indices.push_back(v2);
            indices.push_back(v3);

        }
    }
    glGenBuffers(1, &_EBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

    //Normal
    std::vector<glm::vec3> normals(positions.size(), glm::vec3(0.0f));;
    for (unsigned int i = 0; i < indices.size(); i += 3)
    {
        GLuint index0 = indices[i];
        GLuint index1 = indices[i + 1];
        GLuint index2 = indices[i + 2];
        glm::vec3 v1 = positions[index1] - positions[index0];
        glm::vec3 v2 = positions[index2] - positions[index0];
        glm::vec3 normal = glm::normalize(glm::cross(v2, v1));
        normals[index0] += normal;
        normals[index1] += normal;
        normals[index2] += normal;
    }
    for (unsigned int i = 0; i < normals.size(); i++)
    {
        normals[i] = glm::normalize(normals[i]);
    }
    glGenBuffers(1, &_normalVBO);
    glBindBuffer(GL_ARRAY_BUFFER, _normalVBO);
    glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(glm::vec3), normals.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(1);

    indexcount = static_cast<unsigned int>(indices.size());

    ////////Texture
    std::vector<glm::vec2> texcoords(w * h);
    for (unsigned int i = 0; i < h; i++)
    {
        for (unsigned int j = 0; j < w; j++)
        {
            float tileX = 32.0f;
            float tileY = 32.0f;
            float u = j / float(w - 1) * tileX; // 0 ~ 1
            float v = i / float(h - 1) * tileY; // 0 ~ 1
            texcoords[i * w + j] = glm::vec2(u, v);
        }
    }

    glGenBuffers(1, &_uvVBO);
    glBindBuffer(GL_ARRAY_BUFFER, _uvVBO);
    glBufferData(GL_ARRAY_BUFFER, texcoords.size() * sizeof(glm::vec2), texcoords.data(), GL_STATIC_DRAW);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(2);

    grass.load("grass.jpg");
    snow.load("snow.jpg");
    rock.load("rock.jpg");
}

BaseTerrain::~BaseTerrain()
{

}

void BaseTerrain::Draw(glm::mat4 _view, glm::mat4 _proj, glm::vec4 _plane)
{
    hightmapShader.use();

    glActiveTexture(GL_TEXTURE0);
    hightmapShader.setUniform("grass", 0);
    glBindTexture(GL_TEXTURE_2D, grass.getId());

    glActiveTexture(GL_TEXTURE1);
    hightmapShader.setUniform("rock", 1);
    glBindTexture(GL_TEXTURE_2D, rock.getId());

    glActiveTexture(GL_TEXTURE2);
    hightmapShader.setUniform("snow", 2);
    glBindTexture(GL_TEXTURE_2D, snow.getId());

    hightmapShader.setUniform("model", modelMat);
    hightmapShader.setUniform("view", _view);
    hightmapShader.setUniform("proj", _proj);
    hightmapShader.setUniform("plane", _plane);
    glBindVertexArray(_VAO);
    glDrawElements(GL_TRIANGLES, indexcount, GL_UNSIGNED_INT, 0);

}

