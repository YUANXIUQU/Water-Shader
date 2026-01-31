#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera
{
public:
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f),
        float _yaw = -90, float _pitch = 0.0f)
    {
        Front = glm::vec3(0.0f, 0.0f, -1.0f);
        moveSpeed = 10;
        mouseSensitivity = 0.1;
        Position = position;
        WorldUp = up;
        yaw = _yaw;
        pitch = _pitch;
        updateCameraVectors();
    }

    void Update(float deltaTime);

    void MoveForward(float delta)
    {
        float velocity = moveSpeed * delta;
        Position += Front * velocity;
    }
    void MoveBackward(float delta)
    {
        float velocity = moveSpeed * delta;
        Position -= Front * velocity;
    }
    void MoveRight(float delta)
    {
        float velocity = moveSpeed * delta;
        Position += Right * velocity;
    }
    void MoveLeft(float delta)
    {
        float velocity = moveSpeed * delta;
        Position -= Right * velocity;
    }

    void AddYaw(float delta)
    {
        yaw += delta;
        updateCameraVectors();
    }

    void AddPitch(float delta)
    {
        pitch += delta;
        if (pitch > 89)
        {
            pitch = 89;
        }
        if (pitch < -89)
        {
            pitch = -89;
        }
        updateCameraVectors();
    }

    glm::mat4 GetViewMatrix()
    {
        return glm::lookAt(Position, Position + Front, Up);
    }

    void invertPitch()
    {
        pitch = -pitch;
        updateCameraVectors();
    }

    glm::vec3 GetPosition() { return Position; }
    void SetPosition(glm::vec3 _p) { Position = _p; }

    glm::vec3 Position;

    glm::vec3 Front;
    glm::vec3 Right;
    glm::vec3 Up;
    glm::vec3 WorldUp;

    float yaw;
    float pitch;

    float moveSpeed;
    float mouseSensitivity;

private:
    void updateCameraVectors()
    {
        // calculate the new Front vector
        glm::vec3 front;
        front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        front.y = sin(glm::radians(pitch));
        front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        Front = glm::normalize(front);
        Right = glm::normalize(glm::cross(Front, WorldUp));
        Up = glm::normalize(glm::cross(Right, Front));
    }
};
