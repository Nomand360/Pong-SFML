#include "Window.h"

void Window::setupWindow(const sf::Vector2u &size, const std::string &title)
{
    _window_size = size;
    _window_title = title;
    create();
}

void Window::create()
{
    window.create(sf::VideoMode({_window_size.x, _window_size.y}), _window_title, sf::Style::Default);
    window.setFramerateLimit(60);
}

void Window::destroy()
{
    window.close();
}

Window::Window()
{
    setupWindow(sf::Vector2u(640, 480), "SFML");
}

Window::Window(const sf::Vector2u &size, const std::string &title)
{
    setupWindow(size, title);
}

Window::~Window()
{
    destroy();
}

void Window::beginDraw()
{
    window.clear();
}

void Window::endDraw()
{
    window.display();
}

void Window::update()
{
    while(const std::optional event = window.pollEvent()){
        if(event->is<sf::Event::Closed>()){
            destroy();
        }
    }
}

sf::Vector2u Window::getWindowSize()
{
    return window.getSize();
}

sf::RenderWindow *Window::getRenderWindow()
{
    return &window;
}

void Window::draw(sf::Drawable &drawable)
{
    window.draw(drawable);
}
