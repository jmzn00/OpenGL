#include <iostream>
#include <eng/core/engine.h>
#include <filesystem>
#include <eng/util/stb_image.h>
#include <eng/math/math.h>
#include <glm.hpp>
#include <gtc/matrix_transform.hpp>
#include <gtc/type_ptr.hpp>
#include <vector>

#include <eng/camera/camera.h>
#include <eng/graphics/light/light.h>

#include <eng/entity/entity.h>
#include <eng/renderer/vertex_layout.h>
#include <eng/renderer/mesh.h>

#include <eng/profiler/profiler.h>

namespace eng
{	void Engine::FrameBufferSizeCallback(GLFWwindow* window, int w, int h)
    {
        auto* engine =
            static_cast<Engine*>(glfwGetWindowUserPointer(window));

        if (!engine)
        {
            std::cout << "ENGINE::FRAME_BUFFER_SIZE_CALLBACK:: ENGINE NULL";
            return;
        }
        engine->m_window->SetSize(static_cast<uint32_t>(w), static_cast<uint32_t>(h));           

        engine->m_context->WindowResizeEvents().Publish(
            {
                static_cast<uint32_t>(w),
                static_cast<uint32_t>(h)
            });
    }
    void Engine::ScrollCallback(GLFWwindow* window, double xo, double yo)
    {
        auto* engine =
            static_cast<Engine*>(glfwGetWindowUserPointer(window));
        if (!engine)
        {
            std::cout << "ENGINE::SCROLL_CALLBACK:: ENGINE NULL";
            return;
        }
        engine->m_input.AddScroll(static_cast<float>(xo), static_cast<float>(yo));
    }
	bool Engine::Init(int width, int height)
	{
        if (!m_application)
        {
            std::cerr << "ENGINE::INIT: NO APPLICATION";
            return false;
        }

        if (!glfwInit())
        {
            std::cerr << "ENGINE::INIT: FAILED TO INIT GLFW\n";
            return false;
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
        glfwWindowHint(GLFW_FOCUSED, GLFW_TRUE);
        glfwWindowHint(GLFW_FOCUS_ON_SHOW, GLFW_TRUE);

        GLFWwindow* window = nullptr;
        auto cleanup = [&]()
        {
            if (m_window)
            {
                m_window.reset();
            }
            else if(window)                
            {
                glfwDestroyWindow(window);
                window = nullptr;
            }
            glfwTerminate();
        };
        
        window = glfwCreateWindow(
            width,
            height,
            "ENG",
            nullptr,
            nullptr
        );
        if (!window)
        {
            cleanup();
            std::cerr << "ENGINE::INIT: FAILED TO CREATE WINDOW\n";
            return false;
        } 
        glfwMakeContextCurrent(window);
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        {
            cleanup();
            std::cerr << "ENGINE::INIT: FAILED TO INIT GLAD\n";
            return false;
        } 
        glfwSetWindowUserPointer(window, this);

        m_window = std::make_unique<Window>
            (window, static_cast<uint32_t>(width), static_cast<uint32_t>(height));        
        
        glfwSetFramebufferSizeCallback(window, FrameBufferSizeCallback);
        glfwSetScrollCallback(window, ScrollCallback);

        if (!m_graphicsApi.Init())
        {
            cleanup();
            std::cerr << "ENGINE::INIT: FAILED TO INIT GRAPHICS API\n";
            return false;
        }
        if (!m_input.Init(window))
        {
            cleanup();
            std::cerr << "ENGINE::INIT: FAILED TO INIT INPUT\n";
            return false;
        }                        

        m_assets.Init();
        m_renderer = std::make_unique<Renderer>(m_graphicsApi);
        m_context = std::make_unique<EngineContext>
            (*m_window, m_logger, m_graphicsApi, m_input, *m_renderer);

        glGenQueries(1, &m_gpuQuery);

        return m_application->Init(*m_context);
	}
	void Engine::Run()
	{                  
        m_graphicsApi.SetClearColor(0.5, 0.5, 0.5, 1);        

        while (!m_application->NeedsToBeClosed())
        {                           
            Profiler::Get().BeginFrame();
            
            if (m_gpuQueryPending)
            {
                GLint available = GL_FALSE;
                glGetQueryObjectiv(
                    m_gpuQuery, GL_QUERY_RESULT_AVAILABLE, &available);

                if (available)
                {
                    GLuint64 nanoseconds = 0;
                    glGetQueryObjectui64v(
                        m_gpuQuery, GL_QUERY_RESULT, &nanoseconds);

                    Profiler::Get().SetGpuMs(
                        static_cast<double>(nanoseconds) / 1'000'000.0);

                    m_gpuQueryPending = false;
                }
            }

            glfwPollEvents();
            m_input.Update(m_window->GetNativeWindow());
            m_time.Update();
            
            const bool measureGpu = !m_gpuQueryPending;
            if (measureGpu)
                glBeginQuery(GL_TIME_ELAPSED, m_gpuQuery);

            m_graphicsApi.ClearBuffers();
            m_application->Update(m_time.Delta());            

            if (measureGpu)
            {
                glEndQuery(GL_TIME_ELAPSED);
                m_gpuQueryPending = true;
            }

            glfwSwapBuffers(m_window->GetNativeWindow());

            Profiler::Get().EndFrame();
        }
	}
	void Engine::Destroy()
	{
        if (m_application)
        {
            m_application->Destroy();
            m_application.reset();
        }
        glDeleteQueries(1, &m_gpuQuery);

        m_renderer.reset();
        m_window.reset();
        m_context.reset();              
        
        glfwTerminate();
	}
	void Engine::SetApplication(std::unique_ptr<Application> app)
	{
		m_application = std::move(app);
	}
	Application* Engine::GetApplication()
	{
		return m_application.get();
	}
}
