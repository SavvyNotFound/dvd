#include <GL/glew.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <iostream>

int WIDTH = 1080;
int HEIGHT = 720;
int rectWIDTH = 2 * WIDTH / 10;
int rectHEIGHT = 2 * HEIGHT / 10; 
float FPS = 60.0f;

const char* vertexShader = 
    "#version 450 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "uniform mat4 u_MVP;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = u_MVP * vec4(aPos, 1.0f);\n"
    "}\n"
;

const char* fragmentShader = 
    "#version 450 core\n"
    "layout (location = 0) out vec4 color;\n"
    "void main()\n"
    "{\n"
    "   color = vec4(1.0f);\n"
    "}\n"
;

int main()
{
    GLFWwindow* window;

    glfwInit();

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(WIDTH, HEIGHT, "DVD", NULL, NULL);

    if (!window)
    {
        glfwTerminate();
        std::cout << "Failed to create window" << std::endl;
        return -1;
    }

    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;
    GLenum err = glewInit();
    if ( err != GLEW_OK )
    {
        std::cout << "Failed to initialize glew" << std::endl;
    }

    float vertices[] = {
        0.0f,             0.0f,              1.0f,
        (float)rectWIDTH, 0.0f,              1.0f,
        (float)rectWIDTH, (float)rectHEIGHT, 1.0f,
        0.0f,             (float)rectHEIGHT, 1.0f
    };

    int indices[6] = { 0, 1, 2, 2, 3, 0};

    int success;
    char log[512];

    unsigned int vao, vbo, ibo, vertex, fragment, Shader, uniformLoc;

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glGenBuffers(1, &ibo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vertexShader, NULL);
    glCompileShader(vertex);

    glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertex, 512, NULL, log);
        std::cout << "Vertex Shader failed to compile:\n" << log << std::endl;
    }

    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fragmentShader, NULL);
    glCompileShader(fragment);

    glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragment, 512, NULL, log);
        std::cout << "Fragment Shader failed to compile\n" << log << std::endl;
    }

    Shader = glCreateProgram();
    glAttachShader(Shader, vertex);
    glAttachShader(Shader, fragment);
    glLinkProgram(Shader);

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    glm::vec3 translate(10, 10, 0);
    glm::mat4 view, proj, model, mvp;
    proj = glm::ortho(0.0f, (float)WIDTH, 0.0f, (float)HEIGHT, -1.0f, 1.0f);
    view = glm::translate(glm::mat4(1.0f), glm::vec3(10, 10, 0));

    float increment[2] = {5.0f, 5.0f};

    double deltaTime, currentTime, lastTime, lastFPSTime;
    deltaTime = 1 / FPS;
    lastFPSTime = (lastTime = glfwGetTime());
    uniformLoc = glGetUniformLocation(Shader, "u_MVP");

    glUseProgram(Shader);
    while (!glfwWindowShouldClose(window))
    {
        currentTime = glfwGetTime();
        if ( (currentTime - lastTime) >= deltaTime )
        {
            lastTime = currentTime;

            glClearColor(0.105f, 0.105f, 0.105f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            model = glm::translate(glm::mat4(1.0f), translate);
            mvp = proj * view * model;

            glUniformMatrix4fv(uniformLoc, 1, GL_FALSE, glm::value_ptr(mvp));

            glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

            translate.x += increment[0];
            translate.y += increment[1];

            if ( translate.x > WIDTH - rectWIDTH || translate.x < 0 )
                increment[0] = - increment[0];
            if ( translate.y > HEIGHT - rectHEIGHT || translate.y < 0 )
                increment[1] = - increment[1];

            glfwSwapBuffers(window);
        }

        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
