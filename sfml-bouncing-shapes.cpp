#include <SFML/Graphics.hpp>
#include <optional>
#include <fstream>
#include <iostream>
#include <vector>


class Shape
{
public:
    std::string command;
    std::string name;
    int r, g, b;
    float x, y, speedX, speedY;
};

class Circle : public Shape
{
public:
    int radius;
    sf::CircleShape shape;
};

class Rectangle : public Shape
{
public:
    float x_size, y_size;
    sf::RectangleShape shape;
};


int main()
{
    std::ifstream file("config.txt");

    if (!file)
    {
        std::cerr << "Error! No file found!" << std::endl;
        return 1;
    }
    std::string window_title;
    unsigned int window_x, window_y;
    file >> window_title >> window_x >> window_y;

    if (window_title != "Window")
    {
        std::cerr << "Error! No window found!" << std::endl;
        return 1;
    }

    sf::RenderWindow window(sf::VideoMode({window_x, window_y}), window_title);
    window.setFramerateLimit(460);

    std::string font, font_type;
    int font_size, font_r, font_g, font_b;

    file >> font >> font_type >> font_size >> font_r >> font_g >> font_b;

    sf::Font gameFont(font_type);

    std::string command, name;
    float x, y, speedX, speedY, r, g, b, radius, x_size, y_size;

    std::vector<Rectangle> rect_vec;
    std::vector<Circle> circle_vec;

    while (file >> command)
    {
        if (command == "Circle")
        {
            file >> name >> x >> y >> speedX >> speedY >> r >> g >> b >> radius;
            Circle circle;
            circle.name = name;
            circle.speedX = speedX;
            circle.speedY = speedY;
            circle.radius = radius;
            circle.shape.setRadius(circle.radius);
            circle.shape.setFillColor(sf::Color(r, g, b));
            circle.shape.setOrigin(circle.shape.getGeometricCenter());
            circle.shape.setPosition({x, y});

            circle_vec.push_back(circle);
        }
        else if (command == "Rectangle")
        {
            file >> name >> x >> y >> speedX >> speedY >> r >> g >> b >> x_size >> y_size;
            Rectangle rectangle;
            rectangle.name = name;
            rectangle.speedX = speedX;
            rectangle.speedY = speedY;
            rectangle.x_size = x_size;
            rectangle.y_size = y_size;
            rectangle.shape.setSize({rectangle.x_size, rectangle.y_size});
            rectangle.shape.setFillColor(sf::Color(r, g, b));
            rectangle.shape.setOrigin(rectangle.shape.getGeometricCenter());
            rectangle.shape.setPosition({x, y});

            rect_vec.push_back(rectangle);
        }
        else
        {
            std::cerr << "Invalid command!" << std::endl;
            return 1;
        }
        
    }

    

    while (window.isOpen())
    {
        while (std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            else if (event->is<sf::Event::Resized>())
            {
                sf::View view({static_cast<float>(window.getSize().x/2.f), static_cast<float>(window.getSize().y/2.f)}, sf::Vector2f(window.getSize()));
                window.setView(view);
            }
        }

        window.clear(sf::Color(0, 0, 0));

        for (int i = 0; i < circle_vec.size(); i++)
        {
            window.draw(circle_vec[i].shape);
            sf::Text shape_name(gameFont, circle_vec[i].name, font_size);
            shape_name.setFillColor(sf::Color(font_r, font_g, font_b));
            auto bounds = shape_name.getLocalBounds();
            shape_name.setOrigin(bounds.position + bounds.size / 2.f);
            shape_name.setPosition(circle_vec[i].shape.getPosition());
            window.draw(shape_name);
            if (circle_vec[i].shape.getPosition().x + circle_vec[i].radius >= window.getSize().x && circle_vec[i].speedX > 0 || circle_vec[i].shape.getPosition().x - circle_vec[i].radius <= 0 && circle_vec[i].speedX < 0)
            {
                circle_vec[i].speedX *= -1;
            }
            if (circle_vec[i].shape.getPosition().y + circle_vec[i].radius >= window.getSize().y && circle_vec[i].speedY > 0 || circle_vec[i].shape.getPosition().y - circle_vec[i].radius <= 0 && circle_vec[i].speedY < 0)
            {
                circle_vec[i].speedY *= -1;
            }
            circle_vec[i].shape.move({circle_vec[i].speedX, circle_vec[i].speedY});
        }
        for (int j = 0; j < rect_vec.size(); j++)
        {
            window.draw(rect_vec[j].shape);
            sf::Text shape_name(gameFont, rect_vec[j].name, font_size);
            shape_name.setFillColor(sf::Color(font_r, font_g, font_b));
            auto bounds = shape_name.getLocalBounds();
            shape_name.setOrigin(bounds.position + bounds.size / 2.f);
            shape_name.setPosition(rect_vec[j].shape.getPosition());
            window.draw(shape_name);
            if (rect_vec[j].shape.getPosition().x + rect_vec[j].x_size/2 >= window.getSize().x && rect_vec[j].speedX > 0 || rect_vec[j].shape.getPosition().x - rect_vec[j].x_size/2 <= 0 && rect_vec[j].speedX < 0)
            {
                rect_vec[j].speedX *= -1;
            }
            if (rect_vec[j].shape.getPosition().y + rect_vec[j].y_size/2 >= window.getSize().y && rect_vec[j].speedY > 0 || rect_vec[j].shape.getPosition().y - rect_vec[j].y_size/2 <= 0 && rect_vec[j].speedY < 0)
            {
                rect_vec[j].speedY *= -1;
            }
            rect_vec[j].shape.move({rect_vec[j].speedX, rect_vec[j].speedY});
        }


        window.display();
    }
    

    return 0;
}