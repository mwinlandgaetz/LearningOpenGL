#include <iostream>
#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

/*This is the vertex shader. It is written in GLSL and is assembled at compile time; 
therefore, it is stored like this, apparently as plaintext.
I have to assume that shaders can be imported as text files separately, this seems ridiculous.*/
const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\0";


void framebuffer_size_callback(GLFWwindow* window, int width, int height);  //Function prototype for screen resizing.

void processInput(GLFWwindow *window)
{
    if(glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

int main(int, char**){
    glfwInit(); //Initialize glfw
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3); //The next two lines set the version to OpenGL 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE); //Using the core profile means we don't need the backwards-compatible features.

    GLFWwindow* window = glfwCreateWindow(800, 600, "LearnOpenGL", NULL, NULL); //Creating a GLFW window object and returning a pointer. (width, height, name, monitor [full vs NULL = windowed], share). Worry about the details later.
    if(window == NULL){
        std::cout << "Failed to create a window! Oh no!" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window); // Don't forget to create the context, or else GLAD won't actually be able to talk to it.

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) //Check whether GLAD has loaded correctly. Looks like function pointer stuff coerced into a return property.
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }
    
    glViewport(0,0,800,600); //(Left, bottom, right, top). Can be understood as the position of the lower left corner, then the upper right corner.
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);  //The window resizing function? I need to investigate how this works.

    float vertices[] = {
        0.5f, -0.5f, 0.0f,
        -0.5f, -0.5f, 0.0f,
        0.0f,  0.5f, 0.0f
    }; //test triangle dimensions. z is 0 for all.  

    unsigned int VBO; //Setting up a buffer now.
    glGenBuffers(1,&VBO); //Accepts a reference to VBO as an argument. VBO is now the ID of the buffer we've created.
    glBindBuffer(GL_ARRAY_BUFFER,VBO); //Binds the vertex array buffer to the object VBO. Only one buffer can be bound for each buffer type.
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); 
        /*A function that copies user-defined data directly into the buffer.
        Because GL_ARRAY_BUFFER is bound to VBO, this will refer to VBO.
        The second argument indicates the size of the data we are going to be passing into the buffer.
        The third argument specifies the data.
        The fourth argument sets how we want the buffer to respond to this data. STATIC here means it's set once and used many times. */

    while(!glfwWindowShouldClose(window)) //Main rendering loop.
        {
            processInput(window); //Process keyboard inputs.
            glClearColor(0.2f, 0.3f, 0.3f, 1.0f); //This doesn't need to be set in the loop, but it is here, for some reason, presumably because we're not always going to want to clear to a fixed colour.
            glClear(GL_COLOR_BUFFER_BIT);
            glfwSwapBuffers(window); //Swap the front and back buffers
            glfwPollEvents();    //Poll the IO events.
        }
    
    glfwTerminate(); //All done! Clean up time.
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) //Resizes the viewport, for when the window changes size.
{
    glViewport(0, 0, width, height);
}  