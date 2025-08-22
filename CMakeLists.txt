cmake_minimum_required(VERSION 3.10.0)
project(LearningOpenGL VERSION 0.1.0 LANGUAGES C CXX)

find_package(glm CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

add_executable(LearningOpenGL main.cpp include/glad/glad.c)
target_include_directories(LearningOpenGL PRIVATE include)
target_link_libraries(LearningOpenGL PRIVATE glm::glm glfw)
