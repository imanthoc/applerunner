#include <SFML/Graphics.hpp>
#include <memory>

#include "scene.hpp"

int main()
{
    auto win = sf::RenderWindow(sf::VideoMode(800, 600), "Asdasd");
    win.setFramerateLimit(60);

    std::unique_ptr<Scene> active_scene = std::make_unique<Tree_Scene>();

    while (win.isOpen())
    {
        auto res = active_scene->tick();

        if (res.size())
        {
            active_scene = std::make_unique<Car_Scene>(std::stoi(res));
        }

        sf::Event ev;
        while (win.pollEvent(ev))
        {
            if (ev.type == sf::Event::Closed)
            {
                win.close();
            }
        }

        win.clear();
        active_scene->draw(win);
        win.display();
    }

    return 0;
}
