/** --------------------------------------------------------
* @file    imgGen.cpp
* @author  Duresa Edao
* @version 2.0
*
* this program generates PPM image of a minion cartoon charather using circles rectangles and eclipse.
* The generated image is saved as "DuresaEdao.ppm".
* @date    January 2026
* ------------------------------------------------------------ */

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

// Constants
const int WIDTH = 1000;
const int HEIGHT = 800;
const string fileName = "DuresaEdao.ppm";

struct Pixel {
	unsigned char red;
	unsigned char green;
	unsigned char blue;
};


/*
* this function draws a rectangle on the image array
by setting the pixel values within the specified rectangle area to the given color

   @param image     - 2D array of Pixels representing the image.
   @param imgHeight - The height of the image (number of rows) used to bound vertical writes.
   @param rectTop   - Top row index of the rectangle.
   @param rectLeft  - Left column index of the rectangle.
   @param rectHeight- Height of the rectangle in pixels.
   @param rectWidth - Width of the rectangle in pixels.
   @param color     - `Pixel` color to fill the rectangle with.

*/
void drawRect(Pixel image[][WIDTH], int imgHeight,
	int rectTop, int rectLeft, int rectHeight, int rectWidth, Pixel color) {
	for (int i = rectTop; i < rectTop + rectHeight && i < imgHeight; i++) {
		for (int j = rectLeft; j < rectLeft + rectWidth && j < WIDTH; j++) {
			image[i][j] = color;
		}
	}
	cout << "Rectangle drawn at (" << rectLeft << ", " << rectTop << ") with width "
		<< rectWidth << " and height " << rectHeight << endl;
}

/*
* this function draws a circle on the image array
* using the x^2 + y^2 = radius^2 equation of a circle
* x and y are the distances from the center of the circle
*
   @param image   - 2D array of Pixels representing the image.
   @param height  - The height of the image (number of rows) used to bound vertical iteration.
   @param centerX - X coordinate (column) of the circle center.
   @param centerY - Y coordinate (row) of the circle center.
   @param radius  - Radius of the circle in pixels.
   @param color   - `Pixel` color to fill the circle with.

*/
void drawCircle(Pixel image[][WIDTH], int height,
	int centerX, int centerY, int radius, Pixel color) {
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < WIDTH; j++) {
			int dx = j - centerX;
			int dy = i - centerY;
			if (dx * dx + dy * dy <= radius * radius) {
				image[i][j] = color;
			}
		}
	}
	cout << "Circle drawn at (" << centerX << ", " << centerY << ") with radius "
		<< radius << endl;
}


/*
this function draws an ellipse on the image array
*
   @param image   - 2D array of pixels represinting the image
   @param height  - The height of the image (number of rows) used to bound vertical iteration.
   @param centerX - X coordinate (column) of the ellipse center.
   @param centerY - Y coordinate (row) of the ellipse center.
   @param radiusX - Horizontal radius (along X axis) of the ellipse in pixels.
   @param radiusY - Vertical radius (along Y axis) of the ellipse in pixels.
   @param color   - `Pixel` color to fill the ellipse with.

*/
void drawEllipse(Pixel image[][WIDTH], int height,
	int centerX, int centerY, int radiusX, int radiusY, Pixel color) {
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < WIDTH; j++) {
			int dx = j - centerX;
			int dy = i - centerY;
			if ((dx * dx) * (radiusY * radiusY) + (dy * dy) * (radiusX * radiusX) <= (radiusX * radiusX) * (radiusY * radiusY)) {
				image[i][j] = color;
			}
		}
	}
	cout << "Ellipse drawn at (" << centerX << ", " << centerY << ") with radiusX "
		<< radiusX << " and radiusY " << radiusY << endl;
}

/*
this function draws a ring on the image array
   @param image    - 2D array of Pixels representing the image buffer.
   @param height   - The height of the image (number of rows) used to bound vertical iteration.
   @param centerX  - X coordinate (column) of the ring center.
   @param centerY  - Y coordinate (row) of the ring center.
   @param outerRadius - Outer radius of the ring in pixels.
   @param innerRadius - Inner radius of the ring in pixels.
   @param color    - `Pixel` color to fill the ring with.
*/
void drawRing(Pixel image[][WIDTH], int height,
	int centerX, int centerY, int outerRadius, int innerRadius, Pixel color) {
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < WIDTH; j++) {
			int dx = j - centerX;
			int dy = i - centerY;
			int distSq = dx * dx + dy * dy;
			if (distSq <= outerRadius * outerRadius && distSq >= innerRadius * innerRadius) {
				image[i][j] = color;
			}
		}
	}
	cout << "Ring drawn at (" << centerX << ", " << centerY << ") with outer radius "
		<< outerRadius << " and inner radius " << innerRadius << endl;
}



/*
this function creates the image by initializing all pixels to a background color
then callers may draw shapes on the prepared canvas.
*
   @param image  - 2D array of Pixels representing the image.
   @param height - The height of the image (number of rows) to initialize.

*/
void createImage(Pixel image[][WIDTH], int height)
{
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < WIDTH; j++) {
			image[i][j] = { 48,174,209 }; // create a light blue background
		}

	}
}

// this function writes the image array to a PPM file
/*
   @param image    - 2D array of `Pixel` representing the image buffer to write.
   @param height   - The height of the image (number of rows) to write.
   @param fileName - Path and name of the output PPM file.
   @return bool - Returns `true` if the file was opened and written successfully; `false` on failure.
*/
bool writeImage(Pixel image[][WIDTH], int height, const string& fileName) {
	ofstream outfile(fileName); // overwrite by default
	if (!outfile) {
		cout << "Error opening file for writing: " << fileName << endl;
		return false;
	}

	// PPM (P3) header
	outfile << "P3\n";
	outfile << WIDTH << " " << height << "\n";
	outfile << "255\n";


	// pixel data 
	for (int r = 0; r < HEIGHT; r++) {
		for (int c = 0; c < WIDTH; c++) {
			outfile << (int)image[r][c].red << ' '
				<< (int)image[r][c].green << ' '
				<< (int)image[r][c].blue << ' ';
		}
		outfile << '\n';
	}

	return true;
}

int main()
{
	static Pixel image[HEIGHT][WIDTH];// image array
	createImage(image, HEIGHT);

	//main body parts
	drawCircle(image, HEIGHT, 500, 350, 100, { 207, 164, 8 });//head orange
	drawCircle(image, HEIGHT, 500, 530, 100, { 67, 106, 158 });//  belly with clothes blue
	drawRect(image, HEIGHT, 350, 400, 180, 200, { 207, 164, 8 }); // orange body
	drawRect(image, HEIGHT, 470, 450, 100, 100, { 67, 106, 158 });// overall blue
	drawRect(image, HEIGHT, 470, 400, 20, 50, { 67, 106, 158 });//pantstrap left
	drawRect(image, HEIGHT, 470, 550, 20, 50, { 67, 106, 158 });// pantstrap right


	//left eye
	drawEllipse(image, HEIGHT, 455, 350, 30, 20, { 255, 255, 255 });// lefteye white
	drawCircle(image, HEIGHT, 455, 350, 13, { 104, 71, 55 }); // left iris
	drawCircle(image, HEIGHT, 455, 350, 6, { 0,0,0 }); // left pupil
	drawCircle(image, HEIGHT, 452, 346, 1, { 255,255,255 }); // left highlight


	// right eye
	drawEllipse(image, HEIGHT, 545, 350, 30, 20, { 255, 255, 255 });// righteye white
	drawCircle(image, HEIGHT, 545, 350, 13, { 104, 71, 55 }); // right iris
	drawCircle(image, HEIGHT, 545, 350, 6, { 0,0,0 }); // right pupil
	drawCircle(image, HEIGHT, 542, 346, 1, { 255,255,255 }); // right highlight

	//goggles
	drawRing(image, HEIGHT, 455, 350, 40, 30, { 110, 108, 91 });// left goggle
	drawRing(image, HEIGHT, 545, 350, 40, 30, { 110, 108, 91 });// right goggle
	drawRect(image, HEIGHT, 340, 400, 20, 20, { 64, 136, 104 });// goggle strap left
	drawRect(image, HEIGHT, 340, 580, 20, 20, { 64, 136, 104 });// goggle strap right
	drawRect(image, HEIGHT, 345, 490, 10, 20, { 64, 136, 104 });// goggle strap middle

	//mouth
	drawRect(image, HEIGHT, 420, 450, 15, 100, { 0,0,0 });// mouth
	drawRect(image, HEIGHT, 420, 475, 15, 20, { 255,255,255 });// teeth left
	drawRect(image, HEIGHT, 420, 504, 15, 20, { 255,255,255 });// teeth right

	// write the image to a PPM file
		writeImage(image, HEIGHT, fileName);
		cout << " you have successfully generated armless minion image as " << fileName << endl;


	return 0;

}

