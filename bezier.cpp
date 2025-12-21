#include <SFML/Graphics.hpp>
#include <cmath>
using namespace sf;
using namespace std;

//sf::Color operator*(float s, const sf::Color& color)
//{
//    return sf::Color(s * color.r, s * color.g, s * color.b, s * color.a);
//}
//Color operator*(float s, const sf::Color& color)
//{
//    return sf::Color(s * color.r, s * color.g, s * color.b, s * color.a);
//}

template<class T>
T lerp(T start, T end, float a)
{
    if (a <= 0) return start;
    if (a >= 1) return end;
    return (1 - a) * start + a * end;
}
void getCubicBezierCurve(const sf::Vector2f& p0, const sf::Vector2f& p1, const sf::Vector2f& p2, const Vector2f& p3,sf::VertexArray& curve)
{
    float t = 0;
    int vertexCount = curve.getVertexCount();
    float deltaT = 1.0 / (vertexCount - 1);

    for (int i = 0; i < vertexCount; i++)
    {
        Vector2f p012 = lerp(p0, p1, t);
        Vector2f p123 = lerp(p1, p2, t);
        Vector2f p234 = lerp(p2, p3, t);

        Vector2f p0123 = lerp(p012, p123, t);
        Vector2f p1234 = lerp(p123, p234, t);


        curve[i].position = lerp(p0123, p1234, t);

        //curve[i].color = lerp(sf::Color::Cyan, sf::Color::Magenta, t);

        t += deltaT;
    }
}

class DraggablePoint {

private:
    bool isDragging;

public:
    sf::CircleShape point;

    DraggablePoint(float x, float y) :point(10), isDragging(false)
    {
        point.setPosition(x, y);
        point.setOrigin(10, 10);
    }


    void onBeginDrag(sf::Vector2f mousePosition)
    {
        isDragging = point.getGlobalBounds().contains(mousePosition);
    }

    void drag(sf::Vector2f mousePosition)
    {
        if (!isDragging) return;

        point.setPosition(mousePosition);
    }

    void endDrag()
    {
        isDragging = false;
    }

    sf::Vector2f getPosition()
    {
        return point.getPosition();
    }

};
Vector2f mousePos;
int main() {
	int windowSizeX = 1920;
	int windowSizeY = 1080;
	RenderWindow window(VideoMode(windowSizeX, windowSizeY), "window1");
	window.setFramerateLimit(60);

    DraggablePoint p0(100, 500);
    DraggablePoint p1(400, 100);
    DraggablePoint p2(700, 500);
    DraggablePoint p3(900, 700);

    sf::VertexArray lines(sf::LineStrip, 4);
    sf::VertexArray curve(sf::LineStrip, 50);

    while (window.isOpen()) {
        sf::Event event;
        mousePos= (sf::Vector2f)sf::Mouse::getPosition(window);
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            if (event.type == sf::Event::MouseButtonPressed)
            {
                p0.onBeginDrag(mousePos);
                p1.onBeginDrag(mousePos);
                p2.onBeginDrag(mousePos);
                p3.onBeginDrag(mousePos);
            }
            if (event.type == sf::Event::MouseButtonReleased)
            {
                p0.endDrag();
                p1.endDrag();
                p2.endDrag();
                p3.endDrag();
            }
            if (sf::Mouse::isButtonPressed(sf::Mouse::Left))
            {
                p0.drag(mousePos);
                p1.drag(mousePos);
                p2.drag(mousePos);
                p3.drag(mousePos);
            }

            lines[0].position = p0.getPosition();
            lines[1].position = p1.getPosition();
            lines[2].position = p2.getPosition();
            lines[3].position = p3.getPosition();

            getCubicBezierCurve(p0.getPosition(), p1.getPosition(), p2.getPosition(), p3.getPosition(), curve);
        }

        window.clear();
        // draw your stuff here
        window.draw(curve);
        window.draw(lines);
        window.draw(p0.point);
        window.draw(p1.point);
        window.draw(p2.point);
        window.draw(p3.point);
        window.display();
    }

    return 0;
}