#include <iostream>
#include <math.h>
#include <random>
#include <thread>
#include <iomanip>

// OpenGL helpers
#include "VertexBuffer/VertexBuffer.hpp"
#include "IndexBuffer/IndexBuffer.hpp"
#include "VertexArray/VertexArray.hpp"
#include "Shader/Shader.hpp"
#include "VertexBufferLayout/VertexBufferLayout.hpp"
#include "Rectangle/Rectangle.hpp"
#include "Circle/Circle.hpp"
#include "Line/Line.hpp"

// project-specific includes go here
// #include "Utilities/Utilities.hpp"

SDL_Window* window;
SDL_GLContext gl_context;

const uint8_t num_threads { static_cast<uint8_t>(std::thread::hardware_concurrency()) };

const bool renderGraphics { true };

bool is_running;
bool paused { true };
bool step { false };

const float width { 768.0f };
const float height { 768.0f };

// const double DT { 0.025 };

// project-specific settings
// unsigned int res { 20 / 2 };

// initialize random
std::random_device rd;


void set_sdl_gl_attributes()
{
    SDL_GL_SetAttribute(SDL_GL_RED_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_GREEN_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_BLUE_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_ALPHA_SIZE, 8);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
}

void evolveTime(SDL_Event& event)
{
    if (event.type == SDL_KEYDOWN)
    {
        if (event.key.keysym.scancode == SDL_SCANCODE_SPACE)
        {
            paused = paused ? false : true;
        }
        else if (event.key.keysym.scancode == SDL_SCANCODE_RIGHT)
        {
            step = true;
        }
        // else if (event.key.keysym.scancode == SDL_SCANCODE_LEFT)
        // {
        //     GLOBAL_TIME < DT ? GLOBAL_TIME = 0.0 : GLOBAL_TIME -= DT; // prevent negative time
        // }
    }
}

void printKey()
{
    std::cout << '\n' << "###################################" << '\n';
    std::cout << "KEY" << '\n';
    std::cout << "Spacebar" << '\t' << "Play/pause" << '\n';
    std::cout << "Right arrow" << '\t' << "Time forward" << '\n';
    // std::cout << "Left arrow" << '\t' << "Time reverse" << '\n';
    // std::cout << "Enter/Return" << '\t' << "Reset particles" << '\n';
    std::cout << "###################################" << '\n' << '\n';
}

int main()
{
    if (renderGraphics)
    {
        if(SDL_Init(SDL_INIT_EVERYTHING)==0)
        {
            std::cout<<"SDL2 initialized successfully."<<std::endl;
            set_sdl_gl_attributes();
            
            window = SDL_CreateWindow("Window Title", 0.0f, 0.0f, static_cast<int>(width), static_cast<int>(height), SDL_WINDOW_OPENGL);
            gl_context = SDL_GL_CreateContext(window);
            SDL_GL_SetSwapInterval(1);

            if(glewInit() == GLEW_OK)
            {
                std::cout << "GLEW initialization successful" << std::endl;
            }
            else
            {
                std::cout << "GLEW initialization failed" << std::endl;
                return -1;
            }

            GLCall(glEnable(GL_BLEND));
            GLCall(glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA));

            printKey();

            // buffer stuff and initialization happens here

            std::vector<Circle> circs;
            unsigned int num_objs { 1 };
            circs.reserve(1);
            
            // create circles
            for (unsigned int i = 0; i < num_objs; ++i)
            {
                circs.emplace_back(Circle(glm::vec2(width/2.0f, height/2.0f), 0.2f * std::sqrt(width * height / static_cast<float>(num_objs)), glm::fvec4(1.0f)));
            }

            // prepare circles for graphics
            Circles circles(circs);

            VertexArray circ_VAO, line_VAO;

            // constructor automatically binds buffer
            VertexBuffer circ_VBO(circles.m_vertices.data(), static_cast<unsigned int>(circles.m_vertices.size() * sizeof(float)), GL_STATIC_DRAW);

            VertexBufferLayout circ_layout;
            for (int i = 0; i < 5; ++i)
            {
                circ_layout.push<float>(Circle::layout_descriptor[i]);
            }
            circ_VAO.addBuffer(circ_VBO, circ_layout);

            // constructor automatically binds buffer
            IndexBuffer circ_IBO(circles.m_indices.data(), static_cast<unsigned int>(circles.m_indices.size()));

            // set up MPV matrix
            glm::mat4 proj { glm::ortho(0.0f, width, 0.0f, height, -1.0f, 1.0f) };
            glm::mat4 view { glm::translate(glm::mat4(1.0f), glm::vec3(0, 0, 0)) };
            glm::mat4 model { glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, 0.0f)) };
            glm::mat4 MVP { proj * view * model };

            // circ_shader stuff happens here
            Shader circ_shader("/Users/max/OpenGL_Framework/res/shaders", "circle_");
            circ_shader.bind();
            circ_shader.setUniformMatrix4fv("u_MVP", MVP);

            circ_VBO.unbind();
            circ_VAO.unbind();
            circ_IBO.unbind();
            circ_shader.unbind();

            Renderer renderer;

            // Main loop
            SDL_Event event;
            is_running = true;

            while(is_running)
            {
                while(SDL_PollEvent(&event))
                {
                    if( event.type == SDL_QUIT || (event.type == SDL_KEYDOWN && event.key.keysym.scancode == SDL_SCANCODE_ESCAPE) )
                    {
                        is_running = false;
                    }

                    evolveTime(event);
                }

                // evolve time if unpaused
                if (not paused)
                {
                    // evolve(DT)
                    // func wrapper for "write val to file"
                    // Utilities::addLine("path/to/file/name", val);
                }
                if (step)
                {
                    // evolve(DT)
                    step = false;
                }

                // updating and rendering stuff happens here
                
                // update buffers (circle position, color, alpha)
                // circles.updateColors(values);
                // circ_VBO.updateBuffer(circles.m_vertices.data());

                renderer.clear();

                // draw objects
                renderer.drawCircles(circ_VAO, circ_IBO, circ_shader);

                SDL_GL_SwapWindow(window);
            }

            SDL_Quit();
        }
        else
        {
            std::cout<<"SDL2 initialization failed."<<std::endl;
            return -1;
        }

        return 0;
    }
    else
    {
        // parallel compute no graphics

        // TODO: thread pooling
        std::cout << "Thread count: " << static_cast<int>(num_threads) << '\n';
        for (int i = 0; i < 112; ++i)
        {
            std::cout << '\n' << "Iteration " << i << '\n' << '\n';

            std::vector<std::thread> workers;
            workers.reserve((num_threads));
            for (std::size_t thread_ID = 0; thread_ID < num_threads; ++thread_ID)
            {
                // uint32_t base_seed = rd();
                // workers.emplace_back(&Utilities::function_name, thread_ID, base_seed, width, height, res, DT, i);
            }

            for (auto& thread : workers)
            {
                thread.join();
            }
        }
    }
}
