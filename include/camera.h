#ifndef CAMERA_H
#define CAMERA_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Define several possible options for camera movement.Used as abstraction to stay away from window-system specific input methods
enum CameraMovement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT 
};

// Default camera values
const float YAW         = -90.0f;
const float PITCH       = 0.0f;
const float SPEED       = 2.5f;
const float SENSITIVITY = 0.1f;
const float ZOOM        = 45.0f;

// An abstract camera class that processes input and calculates the corresponding Euler Angles, Vectors and Matrices for use in OpenGL
class Camera {
    public:
        // Camera Attributes
        glm::vec3 Position;
        glm::vec3 Front;
        glm::vec3 Up;
        glm::vec3 Right;
        glm::vec3 WorldUp;
        // Euler Angles
        float Yaw;
        float Pitch;
        // Camera options
        float MovementSpeed;
        float MouseSensitivity;
        float Zoom;

         // constructor with vectors
    Camera(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = YAW, float pitch = PITCH) : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), Zoom(ZOOM)
    {
        Position = position;
        WorldUp = up;
        Yaw = yaw;
        Pitch = pitch;
        updateCameraVectors();
    }
    // constructor with scalar values
    Camera(float posX, float posY, float posZ, float upX, float upY, float upZ, float yaw, float pitch) : Front(glm::vec3(0.0f, 0.0f, -1.0f)), MovementSpeed(SPEED), MouseSensitivity(SENSITIVITY), Zoom(ZOOM)
    {
        Position = glm::vec3(posX, posY, posZ);
        WorldUp = glm::vec3(upX, upY, upZ);
        Yaw = yaw;
        Pitch = pitch;
        updateCameraVectors();
    }

    // returns the view matrix calculated using Euler Angles and Matrix
    glm::mat4 GetViewMatrix()
    {
        return myLookAtFunction(Position, Position + Front, WorldUp);
    }

    //camera that only walk front
    void ProcessKeyboard(CameraMovement direction, float deltaTime)
    {
        float velocity = MovementSpeed * deltaTime;
        if (direction == FORWARD)
            Position += Front * velocity;
        if (direction == BACKWARD)
            Position -= Front * velocity;
        if (direction == LEFT)
            Position -= Right * velocity;
        if (direction == RIGHT)
            Position += Right * velocity;
        // make sure the user stays at the ground level
            //Position.y = 0.0f; // <-- this one-liner keeps the user at the ground level (xz plane)
    }

    // processes input received from a mouse input system. Expects the offset value in both the x and y direction.
    void ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch = true)
    {
        xoffset *= MouseSensitivity;
        yoffset *= MouseSensitivity;

        Yaw   += xoffset;
        Pitch += yoffset;

        // make sure that when pitch is out of bounds, screen doesn't get flipped
        if (constrainPitch)
        {
            if (Pitch > 89.0f)
                Pitch = 89.0f;
            if (Pitch < -89.0f)
                Pitch = -89.0f;
        }

        // update Front, Right and Up Vectors using the updated Euler angles
        updateCameraVectors();
    }

    // processes input received from a mouse scroll-wheel event. Only requires input on the vertical wheel-axis
    void ProcessMouseScroll(float yoffset)
    {
        Zoom -= (float)yoffset;
        if (Zoom < 1.0f)
            Zoom = 1.0f;
        if (Zoom > 45.0f)
            Zoom = 45.0f;
    }

    //myLookAt function
    /*
    We want to define the camera position and orientation (View Matrix).
    -- First, we find the camera's orthonormal basis vectors:
    1. Subtract eye position from target position and normalize to find 'forward' (direction camera looks).
    2. Take the cross product of 'forward' and 'up' (and normalize) to find the 'right' vector (+X).
    3. Take the cross product of 'right' and 'forward' to find the 'trueUp' vector (+Y).
    (Note: OpenGL's camera looks down -Z, so '-forward' represents the camera's +Z axis.)

    -- Second, we find the translation vector:
    Negate the eye position (-eye) so we can shift the world to the camera's origin.

    -- Third, we fill in the 4x4 View Matrix (remembering GLM uses matrix[column][row]):
    1. Place the 'right', 'trueUp', and '-forward' vectors into the first three rows (columns 0–2).
    2. Calculate the fourth column (index 3) by taking the dot product of the negated 'translation'
      vector with 'right', 'trueUp', and '-forward' respectively (this combines rotation and translation).
    */
    glm::mat4 myLookAtFunction(glm::vec3 eye, glm::vec3 target, glm::vec3 up)
    {
        // Step 1: Calculate the forward vector
        glm::vec3 forward = glm::normalize(target - eye);

        // Step 2: Calculate the right vector
        glm::vec3 right = glm::normalize(glm::cross(forward, up));

        // Step 3: Calculate the true up vector
        glm::vec3 trueUp = glm::cross(right, forward);

        // Step 4: Create the translation vector, shift the world to the camera position
        glm::vec3 translation(-eye.x, -eye.y, -eye.z);


        // Step 5: Create the view matrix, 
        //put the left, true up, and forward vectors into the first three rows of the matrix
        //put the translation vector into the fourth row of the matrix
        glm::mat4 viewMatrix(1.0f);
        viewMatrix[0][0] = right.x;
        viewMatrix[1][0] = right.y;
        viewMatrix[2][0] = right.z;
        viewMatrix[0][1] = trueUp.x;
        viewMatrix[1][1] = trueUp.y;
        viewMatrix[2][1] = trueUp.z;
        viewMatrix[0][2] = -forward.x;
        viewMatrix[1][2] = -forward.y;
        viewMatrix[2][2] = -forward.z;
        viewMatrix[3][0] = glm::dot(translation, right);
        viewMatrix[3][1] = glm::dot(translation, trueUp);
        viewMatrix[3][2] = glm::dot(translation, -forward);

        // Step 6: Return the view matrix
        return viewMatrix;
    }

private:
    // calculates the front vector from the Camera's (updated) Euler Angles
    void updateCameraVectors()
    {
        // calculate the new Front vector
        glm::vec3 front;
        front.x = cos(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        front.y = sin(glm::radians(Pitch));
        front.z = sin(glm::radians(Yaw)) * cos(glm::radians(Pitch));
        Front = glm::normalize(front);
        // also re-calculate the Right and Up vector
        Right = glm::normalize(glm::cross(Front, WorldUp));  // normalize the vectors, because their length gets closer to 0 the more you look up or down which results in slower movement.
        Up    = glm::normalize(glm::cross(Right, Front));
    }
};

#endif
