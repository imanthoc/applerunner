#ifndef SCENE_HPP
#define SCENE_HPP

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <iostream>

#define SCALE (5.0f)
#define SP_X (365.0f)
#define SP_Y (350.0f)
#define SP_X_R (325.0f)

struct Drawable
{
    sf::Sprite sp;
    sf::Texture tx;

    Drawable(std::string nm);
    Drawable(const Drawable& dr);
    Drawable(Drawable&& dr);

    void reset(std::string nm);
};

class Scene
{
public:
    virtual void draw(sf::RenderWindow& win) = 0;
    virtual std::string tick() = 0;
};

class Tree_Scene: public Scene
{
private:
    Drawable background;
    Drawable player;
    Drawable cop;
    Drawable car;
    Drawable tree;
    std::vector<Drawable> peaches;
    sf::Text text;
    sf::Font font;
private:
    int reaching_counter = 0;
    bool space_released = false;
private:
    int cop_out_counter = 0;
    int cop_in_counter = 0;
    bool caught = false;
private:
    void handle_reaching_anim();
    void handle_reaching_cop();
    void add_peach_to_truck();
    void check_for_crime();
public:
    Tree_Scene();
    void draw(sf::RenderWindow& win) override;
    std::string tick() override;

};

class Car_Scene: public Scene
{
private:
    std::vector<Drawable> peaches;
    Drawable background;
    Drawable car;
    Drawable stop_sign;

    sf::Texture road_tx;
    sf::RectangleShape road_rc;

    float car_y_offset = 0;
    int road_offset = 0;

    int meters = 0;

    int stop_counter = 0;
    bool collision = false;

    sf::Text text;
    sf::Font font;
private:
    void check_for_crash();
public:
    Car_Scene(int no_of_peaches);

    void draw(sf::RenderWindow& win) override;
    std::string tick() override;
};

#endif
