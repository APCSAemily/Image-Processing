#include <string>
#include <iostream>
#include "Image.h"
using namespace std;

Image::Image(Header header){
    head = header;
    width = header.width;
    height = header.height;
}

Image::Image(){
    head.idLength = 0;
    width = 0;
    height = 0;
}

void Image::PrintHeader(){
    cout << head.idLength << endl;
    cout << head.colorMapType << endl;
    cout << head.dataTypeCode << endl;
    cout << head.colorMapOrigin << endl;
    cout << head.colorMapLength << endl;
    cout << head.colorMapDepth << endl;
    cout << head.xOrigin << endl;
    cout << head.yOrigin << endl;
    cout << head.width << endl;
    cout << head.height << endl;
    cout << head.bitsPerPixel << endl;
    cout << head.imageDescriptor << endl;
    cout << "Pixels: " << GetPixelVectorCount() << endl;
}

const Image::Header Image::GetHeader() const{
    return head;
}

Image::Header Image::GetHeader(){
    return head;
}

void Image::AddPixel(Pixel& p){
    pixelsList.push_back(p);
}

const int Image::GetPixelVectorCount() const{
    return pixelsList.size();
}

int Image::GetPixelVectorCount(){
    return pixelsList.size();
}

const Pixel Image::GetSinglePixel(int x) const{
    return pixelsList.at(x);
}

Pixel Image::GetSinglePixel(int x){
    return pixelsList.at(x);
}

const short Image::GetHeight() const {
    return height;
}

const short Image::GetWidth() const{
    return width;
}


