#include "stb_image.h"
#include "BaseTerrain.h"
#include <vector>
#include <iostream>
const unsigned int NUM_PATCH_PTS = 4;

BaseTerrain::BaseTerrain() :
    heightmapShader("heightmapVert.txt", "heightmapFrag.txt", "", "TCS.txt", "TES.txt")
{

    modelMat = glm::translate(glm::mat4(1.0), glm::vec3(0, -10, 0));
    _VAO = 0;
    heightMap.load("iceland.png");
    int w = heightMap.getW();
    int h = heightMap.getH();

    for (unsigned i = 0; i <= rez - 1; i++)
    {
        for (unsigned j = 0; j <= rez - 1; j++)
        {
            vertices.push_back(-w / 2.0f + w * i / (float)rez); 
            vertices.push_back(0.0f); 
            vertices.push_back(-h / 2.0f + h * j / (float)rez); 
            vertices.push_back(i / (float)rez); //u
            vertices.push_back(j / (float)rez); //v

            vertices.push_back(-w / 2.0f + w * (i + 1) / (float)rez); 
            vertices.push_back(0.0f); 
            vertices.push_back(-h / 2.0f + h * j / (float)rez); 
            vertices.push_back((i + 1) / (float)rez); 
            vertices.push_back(j / (float)rez); 

            vertices.push_back(-w / 2.0f + w * i / (float)rez); 
            vertices.push_back(0.0f); 
            vertices.push_back(-h / 2.0f + h * (j + 1) / (float)rez); 
            vertices.push_back(i / (float)rez); 
            vertices.push_back((j + 1) / (float)rez); 

            vertices.push_back(-w / 2.0f + w * (i + 1) / (float)rez); 
            vertices.push_back(0.0f); 
            vertices.push_back(-h / 2.0f + h * (j + 1) / (float)rez); 
            vertices.push_back((i + 1) / (float)rez); 
            vertices.push_back((j + 1) / (float)rez); 
        }
    }
   
    glGenVertexArrays(1, &_VAO);
    glBindVertexArray(_VAO);

    glGenBuffers(1, &_VBO);
    glBindBuffer(GL_ARRAY_BUFFER, _VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices.size(), &vertices[0], GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*) 0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(sizeof(float) * 3));
    glEnableVertexAttribArray(1);

    glPatchParameteri(GL_PATCH_VERTICES, NUM_PATCH_PTS);
    grass.load("grass.jpg");
    snow.load("snow.jpg");
    rock.load("rock.jpg");
}

BaseTerrain::~BaseTerrain()
{

}

void BaseTerrain::Draw(glm::mat4 _view, glm::mat4 _proj, glm::vec4 _plane)
{
    heightmapShader.use();
    
    glActiveTexture(GL_TEXTURE0);
    heightmapShader.setUniform("heightMap", 0);
    glBindTexture(GL_TEXTURE_2D, heightMap.getId());

    glActiveTexture(GL_TEXTURE1);
    heightmapShader.setUniform("grass", 1);
    glBindTexture(GL_TEXTURE_2D, grass.getId());

    glActiveTexture(GL_TEXTURE2);
    heightmapShader.setUniform("rock", 2);
    glBindTexture(GL_TEXTURE_2D, rock.getId());

    glActiveTexture(GL_TEXTURE3);
    heightmapShader.setUniform("snow", 3);
    glBindTexture(GL_TEXTURE_2D, snow.getId());

    

    heightmapShader.setUniform("model", modelMat);
    heightmapShader.setUniform("view", _view);
    heightmapShader.setUniform("projection", _proj);
    heightmapShader.setUniform("plane", _plane);

    glBindVertexArray(_VAO);
    glDrawArrays(GL_PATCHES, 0, NUM_PATCH_PTS*rez*rez);

}

