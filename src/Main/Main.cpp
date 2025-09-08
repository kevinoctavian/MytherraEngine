#include "Main/Main.hpp"

#include "Core/OS/OS.hpp"
#include "Core/OS/DisplayManager.hpp"

#include <glad/gl.h>

static bool shouldClose = false;

namespace MytherraEngine
{

  struct GLContext
  {
    GLuint shader_program;
    GLuint vao;
    GLuint vbo;
  } context;

  const char *vertex_shader_source = R"(
  #version 330 core
  layout (location = 0) in vec3 aPos;

  void main() {
    gl_Position = vec4(aPos, 1.0);
  }
  )";

  const char *fragment_shader_source = R"(
  #version 330 core
  out vec4 FragColor;

  void main() {
    FragColor = vec4(1.0f, 0.2f, 0.9f, 1.0f);
  }
  )";

  void Main::SetShouldClose(bool value)
  {
    shouldClose = value;
  }

  int Main::Setup(int argc, char **argv)
  {
    OS::GetInstance()->Initialize();

    return 0;
  }

  int Main::Start()
  {
    GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex_shader, 1, &vertex_shader_source, nullptr);
    glCompileShader(vertex_shader);

    int success;
    char info_log[512];
    glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
      glGetShaderInfoLog(vertex_shader, 512, nullptr, info_log);
      OS::GetInstance()->PrintErr(info_log);
    }

    GLuint fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment_shader, 1, &fragment_shader_source, nullptr);
    glCompileShader(fragment_shader);

    glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
      glGetShaderInfoLog(fragment_shader, 512, nullptr, info_log);
      OS::GetInstance()->PrintErr(info_log);
    }

    context.shader_program = glCreateProgram();
    glAttachShader(context.shader_program, vertex_shader);
    glAttachShader(context.shader_program, fragment_shader);
    glLinkProgram(context.shader_program);

    glGetProgramiv(context.shader_program, GL_LINK_STATUS, &success);
    if (!success)
    {
      glGetProgramInfoLog(context.shader_program, 512, nullptr, info_log);
      OS::GetInstance()->PrintErr(info_log);
    }
    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    float vertices[] = {
        -0.5f, -0.5f, 0.0f, // bottom left
        0.5f, -0.5f, 0.0f,  // bottom right
        0.7f, 0.5f, 0.0f,   // top right

        -0.5f, -0.5f, 0.0f, // bottol left
        -0.3f, 0.5f, 0.0f,  // top left
        0.7f, 0.5f, 0.0f,   // top right
    };

    glGenVertexArrays(1, &context.vao);
    glGenBuffers(1, &context.vbo);

    glBindVertexArray(context.vao);
    glBindBuffer(GL_ARRAY_BUFFER, context.vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    return 0;
  }

  bool Main::Iteration()
  {
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(context.shader_program);
    glBindVertexArray(context.vao);
    glDrawArrays(GL_TRIANGLES, 0, 6);

    DisplayManager::GetInstance()->SwapBuffers();
    return shouldClose;
  }

  void Main::Shutdown()
  {
    SetShouldClose(true);
    OS::GetInstance()->Shutdown();
  }

}