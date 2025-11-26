#include <SFML/Graphics.hpp>
#include <iostream>
#include <sstream>
#include <complex>
#include "ComplexPlane.h"
#include "utilities.h"
#include <thread>
#include <vector>

using namespace sf;
using namespace std;

ComplexPlane::ComplexPlane(int pixelWidth, int pixelHeight, int numberCores)
{
	m_pixel_size = { pixelWidth, pixelHeight };
	m_aspectRatio = static_cast<float>(pixelHeight) / pixelWidth;
	m_plane_center = { 0, 0 };
	m_plane_size = { BASE_WIDTH, BASE_HEIGHT * m_aspectRatio };
	m_zoomCount = 0;
	m_state = State::CALCULATING;
	m_vArray.setPrimitiveType(Points);
	m_vArray.resize(pixelWidth * pixelHeight);		//Stores a 2D array~
	//assign multi-thread cores count
	m_cores_cnt = numberCores;
}

void ComplexPlane::draw(RenderTarget& target, RenderStates states) const
{
	target.draw(m_vArray);
}

void ComplexPlane::zoomIn()
{
	m_zoomCount++;
	float xs = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
	float ys = BASE_HEIGHT * m_aspectRatio * pow(BASE_ZOOM, m_zoomCount);
	m_plane_size = { xs, ys };
	m_state = State::CALCULATING;
}

void ComplexPlane::zoomOut()
{
	m_zoomCount--;
	float xs = BASE_WIDTH * pow(BASE_ZOOM, m_zoomCount);
	float ys = BASE_HEIGHT * m_aspectRatio * pow(BASE_ZOOM, m_zoomCount);
	m_plane_size = { xs, ys };
	m_state = State::CALCULATING;
}

void ComplexPlane::setCenter(Vector2i mousePixel)
{
	m_plane_center = mapPixelToCoords(mousePixel);
	m_state = State::CALCULATING;
}

void ComplexPlane::setMouseLocation(Vector2i mousePixel)
{
	m_mouseLocation = mapPixelToCoords(mousePixel);
}

void ComplexPlane::loadText(Text& text)
{
	stringstream ss;

	ss << "Mandelbrot Set" << endl;
	ss << "Center: (" << m_plane_center.x << ", " << m_plane_center.y << ")" << endl;
	ss << "Cursor: (" << m_mouseLocation.x << ", " << m_mouseLocation.y << ")" << endl;
	ss << "Left-click to Zoom in" << endl;
	ss << "Right-click to Zoom out" << endl;

	text.setString(ss.str());
}

void ComplexPlane::updateRender()
{
	if (m_state == State::CALCULATING)
	{
		//timer start~
		Utilities::Timer tmr;

		//updateRenderPart();	//Without multi-threading
		
		//** Multi-threading **
		vector<thread*> trdArr;
		for (int i = 1; i <= m_cores_cnt; i++)
		{
			trdArr.push_back(new thread(&ComplexPlane::updateRenderPart, &(*this), i, m_cores_cnt));
		}
		for (thread* t : trdArr) t->join();

		//timer end #
		cout << "updateRender() used " << tmr.elapsed_seconds() << " seconds." << endl;

		m_state = State::DISPLAYING;
	}
}
//+
//void ComplexPlane::updateRenderPart()
//{
//	int numerator = 1;
//	int denominator = 1;
void ComplexPlane::updateRenderPart(int numerator, int denominator)
{
	int pixelHeight = m_pixel_size.y / denominator;
	int pixelWidth = m_pixel_size.x;

	int rndrStartY = (numerator - 1) * pixelHeight;
	int rndrEndY = numerator * pixelHeight;

	for (int i = rndrStartY; i < rndrEndY; i++)
	{
		for (int j = 0; j < pixelWidth; j++)
		{
			m_vArray[i * pixelWidth + j].position = { (float)j, (float)i };

			Vector2f pt = mapPixelToCoords({ j, i });
			int cnt = countIterations(pt);

			Uint8 r, g, b;
			iterationsToRGB(cnt, r, g, b);
			m_vArray[i * pixelWidth + j].color = { r, g, b };
		}
	}
}


/* Private Methods */

int ComplexPlane::countIterations(Vector2f coord)
{
	complex<double> c(coord.x, coord.y);
	complex<double> z = c;
	int i = 0;
	//while (abs(z) < 2.0 && i < 64)
	//this is a little bit faster:
	while((z.real() * z.real() + z.imag() + z.imag()) < 4.0 && i < 64)
	{
		z = z * z + c;
		i++;
	}
	return i;
}

void ComplexPlane::iterationsToRGB(size_t count, Uint8& r, Uint8& g, Uint8& b)
{
	// HSL color mapping, fix S = 100% and L = 50%, H: 0 ~ 360
	float h = static_cast<float>(count) / MAX_ITER;
	if (h >= 5.0 / 6)
	{
		r = 255;
		g = 0;
		b = (6 - h) * 255;
	}
	else if (h >= 4.0 / 6)
	{
		r = (h - 4) * 255;
		g = 0;
		b = 255;
	}
	else if (h >= 3.0 / 6)
	{
		r = 0;
		g = (4 - h) * 255;
		b = 255;
	}
	else if (h >= 2.0 / 6)
	{
		r = 0;
		g = 255;
		b = (h - 2) * 255;
	}
	else if (h >= 1.0 / 6)
	{
		r = (2 - h) * 255;
		g = 255;
		b = 0;
	}
	else
	{
		r = 255;
		g = h * 255;
		b = 0;
	}
	
	//gray scale
	//Uint8 c = 255 * static_cast<float>((MAX_ITER - count)) / MAX_ITER;
	//r = c;	g = c;  b = c;
}

Vector2f ComplexPlane::mapPixelToCoords(Vector2i mousePixel) const
{
	float cx = m_plane_center.x - m_plane_size.x / 2.0;
	float cy = m_plane_center.y - m_plane_size.y / 2.0;

	Vector2f coord;
	coord.x = (static_cast<float>(mousePixel.x - 0) / m_pixel_size.x) * m_plane_size.x + cx;
	coord.y = (static_cast<float>((mousePixel.y) - m_pixel_size.y) / -m_pixel_size.y) * m_plane_size.y + cy;

	return coord;
}