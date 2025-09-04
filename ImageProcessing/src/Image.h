#pragma once
#include <vector>
#include "Pixel.h"
using namespace std;

class Image{
    public:
        struct Header{
            char idLength; //Length of ID field
            char colorMapType; //Type of color map
            char dataTypeCode; //Code representing the data type of the image
            short colorMapOrigin; // Starting index for color map
            short colorMapLength; // Length of the color map
            char colorMapDepth; // Depth of the color map //BUG!!!!!!!!!!!!!!!!!!!!!!!!!!!! Changed from short to char
            short xOrigin; // X coordinate for the origin of the image
            short yOrigin; // Y coordinate for the origin of the image
            short width; // Image width in pixels
            short height; // Image height in pixels
            char bitsPerPixel; // Number of bits per pixel (24 for RBG)
            char imageDescriptor; //Image descriptor
        };
        //construcotrs to initialize image object
        Image();
        Image(Header header);

        void PrintHeader(); // Prints header
	    const Header GetHeader() const; // Gets the header, read only
	    Header GetHeader(); //Gets the header, non const
	    const Pixel GetSinglePixel(int x) const; // Gets a specific pixel from iamge, read only
	    Pixel GetSinglePixel(int x);  //Gets a specific pixel from image, non-read only
	    const int GetPixelVectorCount() const; //Retrieves the count of pixels in an image
	    int GetPixelVectorCount(); //Retrieves the count of pixels in an image, non const
	    const short GetHeight() const; // Gets the height of the image, read only
	    const short GetWidth() const; // Gets the width of the image, read only
        void AddPixel(Pixel& p); //function to add a pixel to image


    private:
        private:
            Header head;
            short width;
            short height;
            vector<Pixel> pixelsList;
};