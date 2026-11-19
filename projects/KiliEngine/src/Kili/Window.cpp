#include "klpch.h"
#include "Window.h"

#include "Core/Events/WindowEvent.h"
#include "Kili/Rendering/RenderCommand.h"
#include "Rendering/Renderer.h"

namespace Kili
{
    Window* Window::mInstance = nullptr;
    
    bool Window::init()
    {    
        if (mMsaa) RenderCommand::setMsaa(mMsaa);
    
        int windowFlags = 0;
        if (mFlags & WindowFullscreen) windowFlags |= SDL_WINDOW_FULLSCREEN;
        if (mFlags & WindowBorderless) windowFlags |= SDL_WINDOW_BORDERLESS;
        if (mFlags & WindowResizable) windowFlags |= SDL_WINDOW_RESIZABLE;
        if (mFlags & WindowAlwaysOnTop) windowFlags |= SDL_WINDOW_ALWAYS_ON_TOP;
        windowFlags |= RenderCommand::getWindowFlag();
    
        mWindow = SDL_CreateWindow(mTitle.c_str(), static_cast<int>(mWidth), static_cast<int>(mHeight), windowFlags);
        if (!mWindow) return false;
    
        mContext = GraphicContext::create(mWindow);
        if (!mContext) return false;
    
        mContext->init();
    
        RenderCommand::setVsync(mVsync);
    
        mInstance = this;
    
        return true;
    }

    void Window::update()
    {
        if (mContext) mContext->swapBuffers();
    }

    void Window::close()
    {
        if (mContext) mContext->close();
    
        SDL_DestroyWindow(mWindow);
        mWindow = nullptr;
    }

    void Window::onEvent(const IEvent& event)
    {
        DispatchEvent<WindowResizeEvent>(event,[this](const WindowResizeEvent& e)
        {
            mWidth = e.getWidth();
            mHeight = e.getHeight();
        
            Renderer::resizeRenderer(mWidth, mHeight);
        });
    }

    Window::Window(std::string title, const WindowParameters params) :
        mTitle(std::move(title)), 
        mWindow(nullptr), mContext(nullptr),
        mWidth(params.width), mHeight(params.height), 
        mFlags(params.flags), mMsaa(params.msaa), mVsync(params.vsync)
    {
    }

    Window::~Window()
    {
        close();
    }
}