#include <cmath>

#define SCROLL_SPEED 4.0f
#define STOP_INTERVAL 0.5

#include "scene.hpp"

Drawable::Drawable(std::string nm)
{
    reset(nm);
}

Drawable::Drawable(const Drawable& dr)
{
    tx = dr.tx;
    sp.setTexture(tx);
    sp.setScale({ SCALE, SCALE });
    sp.setPosition(dr.sp.getPosition());
}

Drawable::Drawable(Drawable&& dr)
{
    tx = dr.tx;
    sp.setTexture(tx);
    sp.setScale({ SCALE, SCALE });
    sp.setPosition(dr.sp.getPosition());
}

void Drawable::reset(std::string nm)
{
    tx.loadFromFile(nm);
    sp.setTexture(tx);
    sp.setScale({ SCALE, SCALE });
}

Tree_Scene::Tree_Scene():
    background("assets/bg.png"),
    player("assets/guy1.png"),
    cop("assets/cop.png"),
    car("assets/car.png"),
    tree("assets/tree.png")
{
    tree.sp.setPosition({ 10, 200 });
    car.sp.setPosition({ 180, 285 });
    player.sp.setPosition({ 80, 280 });
    cop.sp.setPosition({ 816, 280 });

    font.loadFromFile("assets/font.ttf");
    text.setFont(font);
    font.setSmooth(false);
    text.setOutlineThickness(0.0f);
    text.setPosition({ 10, 500 });
}

void Tree_Scene::draw(sf::RenderWindow& win)
{
    win.draw(background.sp);
    win.draw(player.sp);
    win.draw(car.sp);
    win.draw(tree.sp);
    win.draw(text);

    for (auto& p: peaches)
    {
        win.draw(p.sp);
    }

    win.draw(cop.sp);
}

void Tree_Scene::add_peach_to_truck()
{
    int num = peaches.size();
    int row = num / 5;
    int col = num % 5;

    peaches.emplace_back("assets/peach.png");
    peaches.back().sp.setPosition({ SP_X + col * 25, SP_Y - row * 25 });
}

void Tree_Scene::handle_reaching_cop()
{
    if (cop_in_counter < 120)
    {
        cop.sp.move({ -5, 0 });

        cop_in_counter++;
    }
    else if (cop_in_counter < 240)
    {
        cop_in_counter++;
    }
    else if (cop_in_counter < 300)
    {
        cop.sp.move({ -5, 0 });

        cop_in_counter++;
    }
    else
    {
        cop_in_counter = 0;
        cop_out_counter = 0;
        cop.sp.setPosition({ 816, 280 });
    }
}

void Tree_Scene::handle_reaching_anim()
{
    if (reaching_counter > 60)
    {
        reaching_counter = 0;
        player.reset("assets/guy1.png");

        add_peach_to_truck();
    }
    else
    {
        player.reset("assets/guy3.png");

        reaching_counter++;
    }
}

void Tree_Scene::check_for_crime()
{
    caught = cop_in_counter >= 120 && cop_in_counter < 240 && reaching_counter;
}

std::string Tree_Scene::tick()
{
    if (!caught)
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space) && !reaching_counter && space_released)
        {
            reaching_counter = 1;
        }

        if (reaching_counter)
        {
            handle_reaching_anim();
        }

        if (cop_out_counter > 60 * 5 && !cop_in_counter)
        {
            cop_out_counter = 0;
            cop_in_counter = 1;
        }
        else
        {
            cop_out_counter++;
        }

        if (cop_in_counter)
        {
            handle_reaching_cop();
            check_for_crime();
        }
    }

    space_released = !sf::Keyboard::isKeyPressed(sf::Keyboard::Space);

    if (!caught)
    {
        text.setString(std::string("STOLEN PEACHES: " + std::to_string(peaches.size())));
    }
    else
    {
        text.setString("YOU WERE CAUGHT WITH " + std::to_string(peaches.size()) + " STOLEN PEACHES\nPRESS N TO ESCAPE FROM THE COP");
    }

    if (caught && sf::Keyboard::isKeyPressed(sf::Keyboard::N))
    {
        return std::to_string(peaches.size());
    }
    else
    {
        return { "" };
    }
}


Car_Scene::Car_Scene(int no_of_peaches):
    car("assets/car.png"),
    background("assets/bg.png"),
    stop_sign("assets/stop.png")
{
    car.sp.scale(-1, 1);
    car.sp.setPosition(SP_X_R, SP_Y);

    road_tx.loadFromFile("assets/road.png");
    road_tx.setRepeated(true);
    road_rc.setSize({ 160, 35 });
    road_rc.setTexture(&road_tx);
    road_rc.setScale(5.0f, 5.0f);
    road_rc.setPosition({ 0, 335 });

    stop_sign.sp.setPosition(800, 200 + rand() % 150);

    font.loadFromFile("assets/font.ttf");
    text.setFont(font);
    font.setSmooth(false);
    text.setOutlineThickness(0.0f);
    text.setPosition({ 10, 500 });

    for (int i = 0; i < no_of_peaches; ++i)
    {
        int row = i / 5;
        int col = 5 - i % 5;

        peaches.emplace_back("assets/peach.png");
        peaches.back().sp.setPosition({ SP_X_R - 335 + col * 25, SP_Y + 65 - row * 25 });
    }
}

void Car_Scene::draw(sf::RenderWindow& win)
{
    win.draw(background.sp);
    win.draw(road_rc);
    win.draw(stop_sign.sp);
    win.draw(car.sp);
    win.draw(text);

    for (auto& p: peaches) win.draw(p.sp);
}

void Car_Scene::check_for_crash()
{
    auto car_y_s = car.sp.getPosition().y;
    auto car_y_e = car.sp.getPosition().y + 64;

    auto sign_y = stop_sign.sp.getPosition().y + 40;

    auto car_x = car.sp.getPosition().x;

    auto sign_x = stop_sign.sp.getPosition().x + 64;

    std::cout << "car_s:" << car_y_s << '\n';
    std::cout << "car_e:" << car_y_e << '\n';
    std::cout << "sign_y:" << sign_y << '\n';
    std::cout << '\n';

    if (sign_y >= car_y_s && sign_y <= car_y_e && abs(car_x - sign_x) < 10)
    {
        collision = true;
    }
}

std::string Car_Scene::tick()
{
    if (collision) return { "" };

    check_for_crash();

    if (road_offset >= static_cast<int>(road_tx.getSize().x)) road_offset = 0;
    else road_offset += SCROLL_SPEED;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))      car_y_offset = -2.5f;
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) car_y_offset = 2.5f;
    else car_y_offset = 0;

    if ((car_y_offset < 0 && car.sp.getPosition().y > 200) ||
        (car_y_offset > 0 && car.sp.getPosition().y < 345))
    {
        car.sp.move(0, car_y_offset);
        for (auto& p: peaches) p.sp.move(0, car_y_offset);
    }

    road_rc.setTextureRect({ road_offset, 0, road_rc.getSize().x, road_rc.getSize().y });

    if (stop_counter < STOP_INTERVAL * 60)
    {
        stop_counter++;
    }
    else if (stop_counter < STOP_INTERVAL + 3 * 60)
    {
        stop_sign.sp.move(-SCROLL_SPEED * 5, 0);

        stop_counter++;
    }
    else
    {
        stop_sign.sp.setPosition(800, 200 + rand() % 150);
        stop_counter = 0;
    }

    if (!collision)
    {
        text.setString(std::string("DISTANCE YOU RUN: " + std::to_string(meters++)));
    }
    else
    {
        text.setString(std::string(
            "YOU CRASHED :(\n"
            "YOUR SCORE IS " + std::to_string(peaches.size()) + " * " + std::to_string(meters) +
            " = " + std::to_string(peaches.size() * meters) + " peaches * meters"
        ));
    }

    return { "" };
}
