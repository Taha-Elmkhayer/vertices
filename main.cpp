#include <glad\gl.h>
#include <glfw/glfw3.h>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


#define WIDTH 900
#define HEIGHT 600

char* toString(const char* path)
{
    FILE* file = fopen(path , "r");

    fseek(file , 0 , SEEK_END);
    size_t len = ftell(file);
    rewind(file);

    char* string = (char*)malloc(len + 1); 

    len = fread(string , 1 , len , file);
    string[len] = '\0';

    fclose(file);
    return string;
}

void errorCallback(int id , const char* error)
{
    std::cout << id << " Error: " << error << "\n";
}

void resizeCallback(GLFWwindow* window , int width , int height)
{
    glViewport(0 , 0 , width , height);
}

void handleInputs(GLFWwindow* window , glm::mat4* translation , glm::mat4* rotation)
{
    // terminate window
    if (glfwGetKey(window , GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window , 1);
    
    // translation matrix
    if (glfwGetKey(window , GLFW_KEY_A) == GLFW_PRESS)
        *translation = glm::translate(*translation , glm::vec3(-0.1, 0.0 , 0.0));
    if (glfwGetKey(window , GLFW_KEY_D) == GLFW_PRESS)
        *translation = glm::translate(*translation , glm::vec3(0.1 , 0.0 , 0.0));
    if (glfwGetKey(window , GLFW_KEY_W) == GLFW_PRESS)
        *translation = glm::translate(*translation , glm::vec3(0.0 , 0.1 , 0.0));
    if (glfwGetKey(window , GLFW_KEY_S) == GLFW_PRESS)
        *translation = glm::translate(*translation , glm::vec3(0.0 ,-0.1 , 0.0));
    
    // rotation matrix
    if (glfwGetKey(window , GLFW_KEY_L) == GLFW_PRESS)
        *rotation = glm::rotate(*rotation , glm::radians(-10.0f) , glm::vec3(0.0f , 0.0f , 1.0f)); 
    if (glfwGetKey(window , GLFW_KEY_J) == GLFW_PRESS)
        *rotation = glm::rotate(*rotation , glm::radians(10.0f) , glm::vec3(0.0f , 0.0f , 1.0f)); 

}

unsigned int compileShaders(const char* vPath , const char* fPath)
{
    int success;
    char infoLog[255];
    unsigned int shaderProgram = glCreateProgram();

    if (vPath)
    {
        unsigned int shader = glCreateShader(GL_VERTEX_SHADER);
        const char* shaderSource = toString(vPath);
        glShaderSource(shader , 1 , &shaderSource , NULL);
        glCompileShader(shader);
        glGetShaderiv(shader , GL_COMPILE_STATUS , &success);
        if (!success)
        {
            glGetShaderInfoLog(shader , sizeof(infoLog) , NULL , infoLog);
            std::cout << "Vertex Shader Error\n" << infoLog << '\n';
        }
        glAttachShader(shaderProgram , shader);
        glDeleteShader(shader);
        free((void*)shaderSource);
    }

    if (fPath)
    {
        unsigned int shader = glCreateShader(GL_FRAGMENT_SHADER);
        const char* shaderSource = toString(fPath);
        glShaderSource(shader , 1 , &shaderSource , NULL);
        glCompileShader(shader);
        glGetShaderiv(shader , GL_COMPILE_STATUS , &success);
        if (!success)
        {
            glGetShaderInfoLog(shader , sizeof(infoLog) , NULL , infoLog);
            std::cout << "Fragment Shader Error\n" << infoLog << '\n';
        }
        glAttachShader(shaderProgram , shader);
        glDeleteShader(shader);
        free((void*)shaderSource);
    }

    glLinkProgram(shaderProgram);
    return shaderProgram;
}

unsigned int createVAO(void* vertices , size_t vSize , void* indices , size_t iSize)
{
    unsigned int vao , vbo , ebo;
    glGenVertexArrays(1 , &vao);
    glGenBuffers(1 , &vbo);
    glGenBuffers(1 , &ebo);

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER , vbo);
    glBufferData(GL_ARRAY_BUFFER , vSize , vertices , GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER , ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER  , iSize , indices , GL_STATIC_DRAW);

    glVertexAttribPointer(0 , 3 , GL_FLOAT , GL_FALSE , 6 * sizeof(float) , (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1 , 3 , GL_FLOAT , GL_FALSE , 6 * sizeof(float) , (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER , 0);

    return vao;
}

int main()
{
    glfwSetErrorCallback(errorCallback);

    if (!glfwInit())
    {
        std::cout << "Unable To Init GLFW\n";
        glfwTerminate();
        return 1;
    }

    GLFWwindow* window = glfwCreateWindow(WIDTH , HEIGHT , "Vertices ", NULL , NULL);
    if (!window)
    {
        std::cout << "Unable To Create Window\n";
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window , resizeCallback);

    if (!gladLoadGL(glfwGetProcAddress))
    {
        std::cout << "Unable To Load GLAD\n";
        glfwTerminate();
        return 1;
    }

    float vertices[] = {
        -0.5f, -0.5f, 0.0f, 0.27, 0.64, 0.59,// lower left 
         0.5f, -0.5f, 0.0f, 0.77, 0.15, 0.79,// lower right
        -0.5f,  0.5f, 0.0f, 0.86, 0.73, 0.31,// upper left
         0.5f,  0.5f, 0.0f, 0.82, 0.27, 0.6// upper right
    };

    unsigned int indices[] = {
        0 , 1 , 2,
        2 , 3 , 1
    };

    unsigned int shaderProgram = compileShaders("shaders/vertex.vs" , "shaders/fragment.fs");

    unsigned int vao = createVAO(vertices , sizeof(vertices) , indices , sizeof(indices));
    // the vao will come out bound

    // matrices
    glm::mat4 scaling(1.0f);  scaling = glm::scale(scaling , glm::vec3(0.3 , 0.3 , 0.3));
    glm::mat4 translation(1.0f); 
    glm::mat4 rotation(1.0f); 
    while(!glfwWindowShouldClose(window))
    {
        

        handleInputs(window , &translation , &rotation);

        glClearColor(0.25, 0.31, 0.31 , 1.0);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glBindVertexArray(vao);
        glDrawElements(GL_TRIANGLES , 6 , GL_UNSIGNED_INT , 0);

        // uniforms
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram , "scaling") , 1 , GL_FALSE , glm::value_ptr(scaling));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram , "translation") , 1 , GL_FALSE , glm::value_ptr(translation));
        glUniformMatrix4fv(glGetUniformLocation(shaderProgram , "rotation") , 1 , GL_FALSE , glm::value_ptr(rotation));

        glfwSwapBuffers(window);
        glfwPollEvents();
        glfwWaitEvents();
    }

    glfwTerminate();
    return 0;
}