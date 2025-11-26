#include <SFML/Graphics.hpp>
#include <iostream>
#include <thread>
#include "ComplexPlane.h"

// Make code easier to type with "using namespace"
using namespace sf;
using namespace std;

int main()
{
	//detect number of CPU cores:
	int nCores = std::thread::hardware_concurrency();
	cout << nCores << " CPU cores!" << endl;

	int scrWidth = VideoMode::getDesktopMode().width;
	if (scrWidth > 1900) scrWidth = 1900;	//instead of 1920
	int scrHeight = VideoMode::getDesktopMode().height;
	if (scrHeight > 1000) scrHeight = 1000;	//instead of 1080
	cout << "ViewPort: " << scrWidth << ", " << scrHeight << endl;
	VideoMode vm(scrWidth, scrHeight);

	//Construct the RenderWindow
	RenderWindow window(vm, "Mandelbrot Set", Style::Default);

	//Construct the ComplexPlane
	ComplexPlane cPlane(scrWidth, scrHeight, nCores);

	//Construct the Font and Text objects with styles
	sf::Font font;
	sf::Text hintText;
	if (!font.loadFromFile("verdana.ttf"))
	{
		cout << "Failed to load Font file!!" << endl;
	}
	else
	{
		hintText.setFont(font);
		hintText.setCharacterSize(24); // in pixels, not points!
		hintText.setFillColor(sf::Color::Black);
		//hintText.setStyle(sf::Text::Bold | sf::Text::Underlined);
	}

	while (window.isOpen())
	{
		if (Keyboard::isKeyPressed(Keyboard::Escape))
		{
			window.close();
		}

		/*
		****************************************
		Handle the players input
		****************************************
		*/
		Event event;
		while (window.pollEvent(event))
		{
			if (event.type == sf::Event::Closed) window.close();
			else if (event.type == sf::Event::MouseButtonPressed)
			{
				if (event.mouseButton.button == sf::Mouse::Left)
				{
					cout << "Point(L): ";
					cPlane.setCenter({ event.mouseButton.x, event.mouseButton.y });
					cPlane.zoomIn();
				}
				else if (event.mouseButton.button == sf::Mouse::Right)
				{
					cout << "Point(R): ";
					cPlane.setCenter({ event.mouseButton.x, event.mouseButton.y });
					cPlane.zoomOut();
				}
				cout << event.mouseButton.x << ", " << event.mouseButton.y << endl;
			}
			else if (event.type == Event::MouseMoved)
			{
				//real-time mouse cursor position
				cPlane.setMouseLocation({ event.mouseMove.x, event.mouseMove.y });
			}
		}

		/*
		****************************************
		Update the scene
		****************************************
		*/
		cPlane.updateRender();
		cPlane.loadText(hintText);

		/*
		****************************************
		Draw the scene
		****************************************
		*/
		window.clear();
		window.draw(cPlane);
		window.draw(hintText);
		window.display();
	}

}