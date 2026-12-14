#include "lab/lab05/lab05.h"

#include <vector>
#include <iostream>

#include "components/transform.h"
#include "core/engine.h"
#include "utils/gl_utils.h"

#include "lab/lab05/transform3D.h"

using namespace std;
using namespace lab;


/*
 *  To find out more about `FrameStart`, `Update`, `FrameEnd`
 *  and the order in which they are called, see `world.cpp`.
 */


Lab05::Lab05()
{
}


Lab05::~Lab05()
{
}


void Lab05::Init()
{
    color = glm::vec3(0);

    viewport_space = {0, 0, 1280, 720};

    cullFace = GL_BACK;

    translateY = 0.0f;
    translateDir = 1;

    rotationAngle = 0.0f;

    scaleFactor = 0.5f;
    scaleDir = 1;

    verticalMovement = 0.0f;
    horizontalMovement = 0.0f;
    depthMovement = 0.0f;

    sunRotation = 0.0f;
    earthOrbitAngle = 0.0f;
    earthRotation = 0.0f;
    moonOrbitAngle = 0.0f;

    // Create a mesh box using custom data
    {
        vector<VertexFormat> vertices
        {
            VertexFormat(glm::vec3(-0.5, -0.5, 0.5), glm::vec3(1, 0, 0)),
            VertexFormat(glm::vec3(0.5, -0.5, 0.5), glm::vec3(0, 1, 0)),
            VertexFormat(glm::vec3(-0.5, 0.5, 0.5), glm::vec3(0, 0, 1)),
            VertexFormat(glm::vec3(0.5, 0.5, 0.5), glm::vec3(0, 1, 1)),
            VertexFormat(glm::vec3(-0.5, -0.5, -0.5), glm::vec3(1, 1, 0)),
            VertexFormat(glm::vec3(0.5, -0.5, -0.5), glm::vec3(1, 0, 1)),
            VertexFormat(glm::vec3(-0.5, 0.5, -0.5), glm::vec3(1, 1, 1)),
            VertexFormat(glm::vec3(0.5, 0.5, -0.5), glm::vec3(0, 0, 0)),
        };

        vector<unsigned int> indices
        {
            0, 1, 2,    // indices for first triangle
            1, 3, 2,    // indices for second triangle
            2, 3, 7,
            2, 7, 6,
            1, 7, 3,
            1, 5, 7,
            6, 7, 4,
            7, 5, 4,
            0, 4, 1,
            1, 4, 5,
            2, 6, 4,
            0, 2, 4
        };

        // Create the mesh from the data
        CreateMesh("cube", vertices, indices);
    }
}


void Lab05::CreateMesh(const char *name, const std::vector<VertexFormat> &vertices, const std::vector<unsigned int> &indices)
{
    unsigned int VAO = 0;
    // TODO(student): Create the VAO and bind it
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    unsigned int VBO = 0;
    // TODO(student): Create the VBO and bind it
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // TODO(student): Send vertices data into the VBO buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices[0]) * vertices.size(), &vertices[0], GL_STATIC_DRAW);

    unsigned int IBO = 0;
    // TODO(student): Create the IBO and bind it
    glGenBuffers(1, &IBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);

    // TODO(student): Send indices data into the IBO buffer
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices[0]) * indices.size(), &indices[0], GL_STATIC_DRAW);

    // ========================================================================
    // This section demonstrates how the GPU vertex shader program
    // receives data. It will be learned later, when GLSL shaders will be
    // introduced. For the moment, just think that each property value from
    // our vertex format needs to be sent to a certain channel, in order to
    // know how to receive it in the GLSL vertex shader.

    // Set vertex position attribute
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(VertexFormat), 0);

    // Set vertex normal attribute
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(VertexFormat), (void*)(sizeof(glm::vec3)));

    // Set texture coordinate attribute
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(VertexFormat), (void*)(2 * sizeof(glm::vec3)));

    // Set vertex color attribute
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, sizeof(VertexFormat), (void*)(2 * sizeof(glm::vec3) + sizeof(glm::vec2)));
    // ========================================================================

    // TODO(student): Unbind the VAO
    glBindVertexArray(0);

    // Check for OpenGL errors
    if (GetOpenGLError() == GL_INVALID_OPERATION)
    {
        cout << "\t[NOTE] : For students : DON'T PANIC! This error should go away when completing the tasks." << std::endl;
        cout << "\t[NOTE] : For developers : This happens because OpenGL core spec >=3.1 forbids null VAOs." << std::endl;
    }

    // Mesh information is saved into a Mesh object
    meshes[name] = new Mesh(name);
    meshes[name]->InitFromBuffer(VAO, static_cast<unsigned int>(indices.size()));
}


void Lab05::FrameStart()
{

}


void Lab05::Update(float deltaTimeSeconds)
{
    glm::ivec2 resolution = window->GetResolution();

    // TODO(student): Set the screen cleaning color. Use the 'color' attribute.
    glClearColor(color.r, color.g, color.b, 1.0f);

    // Clears the color buffer (using the previously set color) and depth buffer
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Universe - Ex bonus
    sunRotation += 0.5f * deltaTimeSeconds;
    earthOrbitAngle += 1.0f * deltaTimeSeconds;
    earthRotation += 1.5f * deltaTimeSeconds;
    moonOrbitAngle += 4.0f * deltaTimeSeconds;

    // Ex3
    // Translation
    float translateSpeed = 2.0f;
    translateY += translateDir * translateSpeed * deltaTimeSeconds;
    if (translateY >= 3.0f)
    {
        translateY = 3.0f;
        translateDir = -1;
    }
    else if (translateY <= 0.0f)
    {
        translateY = 0.0f;
        translateDir = 1;
    }

    // Rotation
    float rotationSpeed = 2.0f;
    rotationAngle += rotationSpeed * deltaTimeSeconds;

    // Scale
    float scaleSpeed = 1.0f;
    scaleFactor += scaleDir * scaleSpeed * deltaTimeSeconds;
    if (scaleFactor >= 2.0f)
    {
        scaleFactor = 2.0f;
        scaleDir = -1;
    }
    else if (scaleFactor <= 0.5f)
    {
        scaleFactor = 0.5f;
        scaleDir = 1;
    }

    static auto camera = new gfxc::Camera();

    // TODO(student): Draw the objects 4 times in different viewports.
    // Send the 4 cameras with predefined viewing positions and directions to the drawing.

    viewport_space = transform2D::ViewportSpace(0, 0, resolution.x * 0.75f, resolution.y * 0.5f);
    DrawObjects(GetSceneCamera(), viewport_space);

    camera->SetPositionAndRotation(glm::vec3(0, 3, -3), glm::quatLookAt(glm::normalize(glm::vec3(0, -3, 3)), glm::vec3(0, 1, 0)));
    viewport_space = transform2D::ViewportSpace(resolution.x * 0.75f, 0, resolution.x * 0.25f, resolution.y * 0.75f);
    DrawObjects(camera, viewport_space);

    camera->SetPositionAndRotation(glm::vec3(3, 3, 3), glm::quatLookAt(glm::normalize(glm::vec3(-3, -3, -3)), glm::vec3(0, 1, 0)));
    viewport_space = transform2D::ViewportSpace(0, resolution.y * 0.5f, resolution.x * 0.75f, resolution.y * 0.5f);
    DrawObjects(camera, viewport_space);

    camera->SetPositionAndRotation(glm::vec3(-3, 3, 3), glm::quatLookAt(glm::normalize(glm::vec3(3, -3, -3)), glm::vec3(0, 1, 0)));
    viewport_space = transform2D::ViewportSpace(resolution.x * 0.75f, resolution.y * 0.75f, resolution.x * 0.25f, resolution.y * 0.25f);
    DrawObjects(camera, viewport_space);
}


void Lab05::FrameEnd()
{

}

void Lab05::DrawObjects(gfxc::Camera *camera, const transform2D::ViewportSpace & viewport_space)
{
    glm::mat4 view = transform3D::View(
        camera->m_transform->GetWorldPosition(),
        camera->m_transform->GetLocalOZVector(),
        camera->m_transform->GetLocalOXVector(),
        camera->m_transform->GetLocalOYVector()
    );

    glm::mat4 projection = transform3D::Perspective(
        glm::radians(60.0f), (float)viewport_space.width / viewport_space.height, 0.1f, 100.0f
    );

    // TODO(student): Enable face culling
    glEnable(GL_CULL_FACE);
    glFrontFace(GL_CCW);

    // TODO(student): Set face custom culling. Use the `cullFace` variable.
    glCullFace(cullFace);

    // TODO(student): Set the position and size of the view port based on the
    // information received from the 'viewport_space' parameter.
    glViewport(viewport_space.x, viewport_space.y, viewport_space.width, viewport_space.height);

    glm::mat4 model = glm::mat4(1);
    model *= transform3D::Translate(glm::vec3(-1.5f, translateY, 0));
    model *= transform3D::RotateOX(glm::radians(45.0f));
    model *= transform3D::RotateOZ(glm::radians(-45.0f));
    model *= transform3D::Scale(glm::vec3(0.75f));
    RenderMesh(meshes["cube"], shaders["VertexColor"], model, view, projection);

    model = glm::mat4(1);
    model *= transform3D::Translate(glm::vec3(0, 0.5f, 0));
    model *= transform3D::RotateOY(rotationAngle);
    model *= transform3D::Scale(glm::vec3(0.75f));
    RenderMesh(meshes["cube"], shaders["VertexColor"], model, view, projection);

    model = glm::mat4(1);
    model *= transform3D::Translate(glm::vec3(1.5f, 0.5f, 0));
    model *= transform3D::RotateOX(glm::radians(45.0f));
    model *= transform3D::RotateOZ(glm::radians(45.0f));
    model *= transform3D::Scale(glm::vec3(scaleFactor));
    RenderMesh(meshes["cube"], shaders["VertexColor"], model, view, projection);

    model = glm::mat4(1);
    model *= transform3D::Translate(glm::vec3(horizontalMovement, verticalMovement, depthMovement));
    model *= transform3D::Scale(glm::vec3(1.0f));
    RenderMesh(meshes["cube"], shaders["VertexColor"], model, view, projection);

    // Universe
    glm::mat4 sunModel = glm::mat4(1);
    sunModel *= transform3D::Translate(glm::vec3(0, 0, -6.0f));
    sunModel *= transform3D::RotateOY(sunRotation);
    sunModel *= transform3D::Scale(glm::vec3(1.5f));
    RenderMesh(meshes["cube"], shaders["VertexColor"], sunModel, view, projection);

    glm::mat4 earthCenter = glm::mat4(1);
    earthCenter *= transform3D::Translate(glm::vec3(0, 0, -6.0f));
    earthCenter *= transform3D::RotateOY(earthOrbitAngle);
    earthCenter *= transform3D::Translate(glm::vec3(3.0f, 0, 0));

    glm::mat4 earthModel = earthCenter;
    earthModel *= transform3D::RotateOY(earthRotation);
    earthModel *= transform3D::Scale(glm::vec3(0.5f));
    RenderMesh(meshes["cube"], shaders["VertexColor"], earthModel, view, projection);

    glm::mat4 moonModel = earthCenter;
    moonModel *= transform3D::RotateOY(moonOrbitAngle);
    moonModel *= transform3D::Translate(glm::vec3(1.0f, 0, 0));
    moonModel *= transform3D::Scale(glm::vec3(0.2f));
    RenderMesh(meshes["cube"], shaders["VertexColor"], moonModel, view, projection);

    // TODO(student): Disable face culling
    glDisable(GL_CULL_FACE);

    DrawCoordinateSystem(view, projection);
}

void Lab05::RenderMesh(Mesh * mesh, Shader * shader, const glm::mat4 & modelMatrix,
    const glm::mat4 &viewMatrix, const glm::mat4 &projectionMatrix)
{
    if (!mesh || !shader || !shader->program)
        return;

    // Render an object using the specified shader and the specified position
    shader->Use();
    glUniformMatrix4fv(shader->loc_view_matrix, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glUniformMatrix4fv(shader->loc_projection_matrix, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniformMatrix4fv(shader->loc_model_matrix, 1, GL_FALSE, glm::value_ptr(modelMatrix));

    mesh->Render();
}


/*
 *  These are callback functions. To find more about callbacks and
 *  how they behave, see `input_controller.h`.
 */


void Lab05::OnInputUpdate(float deltaTime, int mods)
{
    // TODO(student): Add some key hold events that will let you move
    // a mesh instance on all three axes. You will also need to
    // generalize the position used by `RenderMesh`.
    //
    // Use the 'window->KeyHold()' and 'window->MouseHold()' methods
    // to check if a certain key or mouse button is pressed.
    //
    // Use the 'deltaTime' parameter to make a movement independent
    // of the number of frames rendered per second. More precisely,
    // when we want to move an object at a speed of 5 units per second,
    // we have:
    //     5 units ... 1 second
    //     x units ... deltaTime seconds
    //
    // Use this association to calculate the number of units of
    // movement at the current frame for a given speed per second.
    //
    // Don't change the position of the object when the position
    // of the camera in the scene changes.

    if (!window->MouseHold(GLFW_MOUSE_BUTTON_RIGHT))
    {
        float movementSpeed = 5.0f;

        if (window->KeyHold(GLFW_KEY_E))
        {
            verticalMovement += movementSpeed * deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_Q))
        {
            verticalMovement -= movementSpeed * deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_A))
        {
            horizontalMovement -= movementSpeed * deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_D))
        {
            horizontalMovement += movementSpeed * deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_S))
        {
            depthMovement += movementSpeed * deltaTime;
        }
        if (window->KeyHold(GLFW_KEY_W))
        {
            depthMovement -= movementSpeed * deltaTime;
        }
    }
}


void Lab05::OnKeyPress(int key, int mods)
{
    if (key == GLFW_KEY_R) {
        // TODO(student): Change the values of the color components.
        color.r = (rand() % 101) / 100.0f;
        color.g = (rand() % 101) / 100.0f;
        color.b = (rand() % 101) / 100.0f;
    }

    // TODO(student): Switch between GL_FRONT and GL_BACK culling.
    // Save the state in `cullFace` variable and apply it in the
    // `Update()` method, NOT here!
    if (key == GLFW_KEY_F) 
    {
        if (cullFace == GL_BACK)
        {
            cullFace = GL_FRONT;
        }
        else cullFace = GL_BACK;
    }
}


void Lab05::OnKeyRelease(int key, int mods)
{
    // Add key release event
}


void Lab05::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
    // Add mouse move event
}


void Lab05::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button press event
}


void Lab05::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
    // Add mouse button release event
}


void Lab05::OnMouseScroll(int mouseX, int mouseY, int offsetX, int offsetY)
{
}


void Lab05::OnWindowResize(int width, int height)
{
}
