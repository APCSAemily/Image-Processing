#include "HelperFunctions.h"
#include <stdexcept>
using namespace HelperFunctions;

const unsigned char global_max = 255;
const unsigned char global_min = 0;

Image HelperFunctions::readFile(string path) {
    ifstream file(path, ios_base::binary);
    if (file.is_open()) {
        Image::Header h;
        file.read(&h.idLength, sizeof(h.idLength));
        file.read(&h.colorMapType, sizeof(h.colorMapType));
        file.read(&h.dataTypeCode, sizeof(h.dataTypeCode));
        file.read((char*)&h.colorMapOrigin, sizeof(h.colorMapOrigin));
        file.read((char*)&h.colorMapLength, sizeof(h.colorMapLength));
        file.read((char*)&h.colorMapDepth, sizeof(h.colorMapDepth));
        file.read((char*)&h.xOrigin, sizeof(h.xOrigin));
        file.read((char*)&h.yOrigin, sizeof(h.yOrigin));
        file.read((char*)&h.width, sizeof(h.width));
        file.read((char*)&h.height, sizeof(h.height));
        file.read(&h.bitsPerPixel, sizeof(h.bitsPerPixel));
        file.read(&h.imageDescriptor, sizeof(h.imageDescriptor));

        Image img = Image(h);

        for (int i = 0; i < (h.height * h.width); ++i) {
            unsigned char b, g, r; // TGA stores in BGR order
            file.read((char*)&b, sizeof(b)); // Read blue first
            file.read((char*)&g, sizeof(g)); // Then green
            file.read((char*)&r, sizeof(r)); // Then red
            Pixel p = Pixel(r, g, b); // Store as RGB in Pixel (r, g, b)
            img.AddPixel(p);
        }

        file.close();
        return img;
    }
    // Error message if file fails to open
    cout << "Could not load: '" << path << "'!" << endl; 
    return Image();
}

// Write File
bool HelperFunctions::writeFile(string path, Image& img) {
    ofstream file(path, ios_base::binary);
    if (file.is_open()) {
        // Write Header
        Image::Header h = img.GetHeader();
        file.write(&h.idLength, sizeof(h.idLength));
        file.write(&h.colorMapType, sizeof(h.colorMapType));
        file.write(&h.dataTypeCode, sizeof(h.dataTypeCode));
        file.write((char*)&h.colorMapOrigin, sizeof(h.colorMapOrigin));
        file.write((char*)&h.colorMapLength, sizeof(h.colorMapLength));
        file.write((char*)&h.colorMapDepth, sizeof(h.colorMapDepth));
        file.write((char*)&h.xOrigin, sizeof(h.xOrigin));
        file.write((char*)&h.yOrigin, sizeof(h.yOrigin));
        file.write((char*)&h.width, sizeof(h.width));
        file.write((char*)&h.height, sizeof(h.height));
        file.write(&h.bitsPerPixel, sizeof(h.bitsPerPixel));
        file.write(&h.imageDescriptor, sizeof(h.imageDescriptor));

        // Write Pixels
        for (int i = 0; i < img.GetPixelVectorCount(); ++i) {
            unsigned char rgb[3];
            Pixel p = img.GetSinglePixel(i);
            for (int j = 0; j < 3; ++j)
                rgb[j] = p.GetRGB(j); // rgb[0] = R, rgb[1] = G, rgb[2] = B
            // TGA file uses BGR instead of RGB:
            file.write((char*)&rgb[2], sizeof(rgb[2])); // Write blue first
            file.write((char*)&rgb[1], sizeof(rgb[1])); // Then green
            file.write((char*)&rgb[0], sizeof(rgb[0])); // Then red
        }

        // Close File and Return
        file.close();
        return true;
    }

    // Return False on Failure To Write
    return false;
}

// Rest of your functions (CompareImages, PrintInfo, NormalChar, Multiply, etc.) remain unchanged...
bool HelperFunctions::CompareImages(std::string first, std::string second) {
    Image FirstImage = readFile(first);
    Image SecondImage = readFile(second);
    int ErrorsHeader = 0;
    int ErrorsPixels = 0;

    std::cout << "Comparing " << first << " and " << second << "." << std::endl;
    std::cout << "Pixels for first image " << FirstImage.GetPixelVectorCount() << " Pixels for second image " << SecondImage.GetPixelVectorCount() << std::endl;

    for (int i = 0; i < 12; ++i) {
        switch (i) {
            case 0: if (FirstImage.GetHeader().idLength != SecondImage.GetHeader().idLength) ErrorsHeader++; break;
            case 1: if (FirstImage.GetHeader().colorMapType != SecondImage.GetHeader().colorMapType) ErrorsHeader++; break;
            case 2: if (FirstImage.GetHeader().dataTypeCode != SecondImage.GetHeader().dataTypeCode) ErrorsHeader++; break;
            case 3: if (FirstImage.GetHeader().colorMapOrigin != SecondImage.GetHeader().colorMapOrigin) ErrorsHeader++; break;
            case 4: if (FirstImage.GetHeader().colorMapLength != SecondImage.GetHeader().colorMapLength) ErrorsHeader++; break;
            case 5: if (FirstImage.GetHeader().colorMapDepth != SecondImage.GetHeader().colorMapDepth) ErrorsHeader++; break;
            case 6: if (FirstImage.GetHeader().xOrigin != SecondImage.GetHeader().xOrigin) ErrorsHeader++; break;
            case 7: if (FirstImage.GetHeader().yOrigin != SecondImage.GetHeader().yOrigin) ErrorsHeader++; break;
            case 8: if (FirstImage.GetHeader().width != SecondImage.GetHeader().width) ErrorsHeader++; break;
            case 9: if (FirstImage.GetHeader().height != SecondImage.GetHeader().height) ErrorsHeader++; break;
            case 10: if (FirstImage.GetHeader().bitsPerPixel != SecondImage.GetHeader().bitsPerPixel) ErrorsHeader++; break;
            case 11: if (FirstImage.GetHeader().imageDescriptor != SecondImage.GetHeader().imageDescriptor) ErrorsHeader++; break;
        }
    }

    if (FirstImage.GetPixelVectorCount() != SecondImage.GetPixelVectorCount()) {
        ErrorsPixels += std::abs((int)FirstImage.GetPixelVectorCount() - (int)SecondImage.GetPixelVectorCount()) * 3;
    } else {
        for (int i = 0; i < FirstImage.GetPixelVectorCount(); i++) {
            for (int j = 0; j < 3; j++) {
                if (FirstImage.GetSinglePixel(i).GetRGB(j) != SecondImage.GetSinglePixel(i).GetRGB(j)) {
                    ErrorsPixels++;
                }
            }
        }
    }

    if (ErrorsHeader == 0 && ErrorsPixels == 0) {
        std::cout << "The images match." << std::endl;
        return true;
    } else {
        std::cout << "Header Errors " << ErrorsHeader << " Pixel Errors " << ErrorsPixels << std::endl;
        return false;
    }
}

// bool HelperFunctions::CompareImages(string first, string second) {
//     Image FirstImage = readFile(first);
//     Image SecondImage = readFile(second);
//     int ErrorsHeader = 0;
//     int ErrorsPixels = 0;

//     cout << "Comparing " << first << " and " << second << "." << endl;
//     cout << "Pixels for first image " << FirstImage.GetPixelVectorCount() << "Pixels for second image " << SecondImage.GetPixelVectorCount() << endl;

//     for (int i = 0; i < 12; ++i) {
//         switch (i) {
//             case 0:
//                 if (FirstImage.GetHeader().idLength != SecondImage.GetHeader().idLength) ErrorsHeader++;
//                 break;
//             case 1:
//                 if (FirstImage.GetHeader().colorMapType != SecondImage.GetHeader().colorMapType) ErrorsHeader++;
//                 break;
//             case 2:
//                 if (FirstImage.GetHeader().dataTypeCode != SecondImage.GetHeader().dataTypeCode) ErrorsHeader++;
//                 break;
//             case 3:
//                 if (FirstImage.GetHeader().colorMapOrigin != SecondImage.GetHeader().colorMapOrigin) ErrorsHeader++;
//                 break;
//             case 4:
//                 if (FirstImage.GetHeader().colorMapLength != SecondImage.GetHeader().colorMapLength) ErrorsHeader++;
//                 break;
//             case 5:
//                 if (FirstImage.GetHeader().colorMapDepth != SecondImage.GetHeader().colorMapDepth) ErrorsHeader++;
//                 break;
//             case 6:
//                 if (FirstImage.GetHeader().xOrigin != SecondImage.GetHeader().xOrigin) ErrorsHeader++;
//                 break;
//             case 7:
//                 if (FirstImage.GetHeader().yOrigin != SecondImage.GetHeader().yOrigin) ErrorsHeader++;
//                 break;
//             case 8:
//                 if (FirstImage.GetHeader().width != SecondImage.GetHeader().width) ErrorsHeader++;
//                 break;
//             case 9:
//                 if (FirstImage.GetHeader().height != SecondImage.GetHeader().height) ErrorsHeader++;
//                 break;
//             case 10:
//                 if (FirstImage.GetHeader().bitsPerPixel != SecondImage.GetHeader().bitsPerPixel) ErrorsHeader++;
//                 break;
//             case 11:
//                 if (FirstImage.GetHeader().imageDescriptor != SecondImage.GetHeader().imageDescriptor) ErrorsHeader++;
//                 break;
//         }
//     }

//     // FIX: Check pixel counts to avoid out-of-bounds access
//     if (FirstImage.GetPixelVectorCount() != SecondImage.GetPixelVectorCount()) {
//         ErrorsPixels += std::abs((int)FirstImage.GetPixelVectorCount() - (int)SecondImage.GetPixelVectorCount()) * 3;
//     } else {
//         for (int i = 0; i < FirstImage.GetPixelVectorCount(); i++) {
//             for (int j = 0; j < 3; j++) {
//                 if (FirstImage.GetSinglePixel(i).GetRGB(j) != SecondImage.GetSinglePixel(i).GetRGB(j)) {
//                     ErrorsPixels++;
//                 }
//             }
//         }
//     }

//     if (ErrorsHeader == 0 && ErrorsPixels == 0) {
//         cout << "The images match." << endl;
//         return true;
//     } else {
//         cout << "Header Errors" << ErrorsHeader << "Pixel Errors" << ErrorsPixels << endl;
//         return false;
//     }
// }

void HelperFunctions::PrintInfo(Image& img) {
    img.PrintHeader();
}

// Nomralization function essentially converts the RGB values into a percentage (0 to 1) of 255, so that is when you perform
//muliplications, the values don't overspill past their valid range.
//After normalizaton function, we must scale it back tho.
float HelperFunctions::NormalChar(unsigned char character, unsigned char top, unsigned char bottom) {
    // FIX: Guard against division by zero
    if (top == bottom) {
        return 0.0f;
    }
    float temp = ((float)character / (float)(top - bottom));
    return temp;
}

//multiply: to combine top layer with bottom layer
//multiplies the standardized (based on he domain) tonal values of the foreand background pixels.
//The effect can be compared to two slides put on top of each oteh rnad projected together. THe light, forced to pass thorugh each of the slides, is weaked twitce/
Image HelperFunctions::Multiply(const Image& top, const Image& bottom) {
    if (top.GetPixelVectorCount() != bottom.GetPixelVectorCount()) {
        throw std::invalid_argument("Multiply: Input images must have the same pixel count");
    }
    Image img = Image(top.GetHeader());
    for (int i = 0; i < top.GetPixelVectorCount(); i++) {
        Pixel pix_top = top.GetSinglePixel(i);
        Pixel pix_bottom = bottom.GetSinglePixel(i);
        float topRgb[3], botRgb[3];
        unsigned char result_Rgb[3];
        for (int j = 0; j < 3; j++) {
            topRgb[j] = NormalChar(pix_top.GetRGB(j), global_max, global_min);
            botRgb[j] = NormalChar(pix_bottom.GetRGB(j), global_max, global_min);
        }
        for (int j = 0; j < 3; j++) {
            float value = topRgb[j] * botRgb[j];
            result_Rgb[j] = (unsigned char)(value * 255.0f + 0.5f); // Consistent rounding
        }
        Pixel p = Pixel(result_Rgb[0], result_Rgb[1], result_Rgb[2]);
        img.AddPixel(p);
    }
    return img;
}

Image HelperFunctions::Subtract(const Image& top, const Image& bottom) {
    if (top.GetPixelVectorCount() != bottom.GetPixelVectorCount()) {
        throw std::invalid_argument("Subtract: Input images must have the same pixel count");
    }
    Image img = Image(top.GetHeader());
    for (int i = 0; i < top.GetPixelVectorCount(); i++) {
        Pixel pix_top = top.GetSinglePixel(i);
        Pixel pix_bottom = bottom.GetSinglePixel(i);
        float topRgb[3], botRgb[3];
        unsigned char result_Rgb[3];
        for (int j = 0; j < 3; j++) {
            topRgb[j] = NormalChar(pix_top.GetRGB(j), global_max, global_min);
            botRgb[j] = NormalChar(pix_bottom.GetRGB(j), global_max, global_min);
        }
        for (int j = 0; j < 3; j++) {
            float value = botRgb[j] - topRgb[j]; // Bottom - Top per criteria
            result_Rgb[j] = value < 0 ? 0 : (unsigned char)(value * 255.0f + 0.5f);
        }
        Pixel p = Pixel(result_Rgb[0], result_Rgb[1], result_Rgb[2]);
        img.AddPixel(p);
    }
    return img;
}
Image HelperFunctions::Screen(const Image& top, const Image& bottom, const Image& screen) {
    if (top.GetPixelVectorCount() != bottom.GetPixelVectorCount() || top.GetPixelVectorCount() != screen.GetPixelVectorCount()) {
        throw std::invalid_argument("Screen: Input images must have the same pixel count");
    }
    Image temp = Multiply(top, bottom); // layer1 * pattern2
    Image img = Image(screen.GetHeader());
    for (int i = 0; i < screen.GetPixelVectorCount(); i++) {
        Pixel pix_screen = screen.GetSinglePixel(i); // text.tga as top
        Pixel pix_temp = temp.GetSinglePixel(i);
        float screenRgb[3], tempRgb[3];
        unsigned char result_Rgb[3];
        for (int j = 0; j < 3; j++) {
            screenRgb[j] = NormalChar(pix_screen.GetRGB(j), global_max, global_min);
            tempRgb[j] = NormalChar(pix_temp.GetRGB(j), global_max, global_min);
        }
        for (int j = 0; j < 3; j++) {
            float value = 1.0f - (1.0f - screenRgb[j]) * (1.0f - tempRgb[j]); // Screen formula
            result_Rgb[j] = (unsigned char)(value * 255.0f + 0.5f);
        }
        
        Pixel p = Pixel(result_Rgb[0], result_Rgb[1], result_Rgb[2]);
        img.AddPixel(p); 
    }
    return img;
}

Image HelperFunctions::Overlay(const Image& top, const Image& bottom) {
    // FIX: Validate input sizes
    if (top.GetPixelVectorCount() != bottom.GetPixelVectorCount()) {
        throw std::invalid_argument("Overlay: Input images must have the same pixel count");
    }

    Image img = Image(top.GetHeader());
    for (int i = 0; i < top.GetPixelVectorCount(); i++) {
        Pixel pix_top = top.GetSinglePixel(i);
        Pixel pix_bottom = bottom.GetSinglePixel(i);

        float topRgb[3];
        float botRgb[3];
        unsigned char result_Rgb[3];

        // Normalize top RGB
        for (int j = 0; j < 3; j++) {
            topRgb[j] = NormalChar(pix_top.GetRGB(j), global_max, global_min);
        }

        for (int j = 0; j < 3; j++) {
            botRgb[j] = NormalChar(pix_bottom.GetRGB(j), global_max, global_min);
        }

        //Overlay Formula per channel
        for (int j = 0; j < 3; j++) {
            float a;
            if (botRgb[j] <= 0.5f) {
                a = 2 * topRgb[j] * botRgb[j];
            } else {
                a = 1 - 2 * (1 - topRgb[j]) * (1 - botRgb[j]);
            }
            if (a > 1) a = 1;
            if (a < 0) a = 0;
            result_Rgb[j] = (unsigned char)(a * 255 + 0.5f);
        }
        Pixel p = Pixel(result_Rgb[0], result_Rgb[1], result_Rgb[2]);
        img.AddPixel(p);
    }
    return img;
}

Image HelperFunctions::AddRGB(const Image& top, unsigned char red, unsigned char green, unsigned char blue){
    //Load images, create temp
    Image img = Image(top.GetHeader());

    //Add RGb each pixel
    for(int i = 0; i < top.GetPixelVectorCount(); i++){
        Pixel pTop = top.GetSinglePixel(i);
        float rgb[3];
        unsigned char out[3];
        //Adds normal chars together
        rgb[0] = NormalChar(pTop.GetRGB(0), global_max, global_min) + NormalChar(red, global_max, global_min);
        rgb[1] = NormalChar(pTop.GetRGB(1), global_max, global_min) + NormalChar(green, global_max, global_min);
        rgb[2] = NormalChar(pTop.GetRGB(2), global_max, global_min) + NormalChar(blue, global_max, global_min);

        for(int j = 0; j < 3; j++){
            if(rgb[j] > 1){
                rgb[j] = 1;
            }
            out[j] = static_cast<unsigned char>(rgb[j] * 255 + 0.5f);
        }
        Pixel p = Pixel(out[0], out[1], out[2]);
        img.AddPixel(p);
    }
    return img;
}

Image HelperFunctions::Scale(const Image& top, bool red, float x, bool green, float y, bool blue, float z){
    Image img = Image(top.GetHeader());

    for(int i = 0; i < top.GetPixelVectorCount(); i++){
        Pixel pTop = top.GetSinglePixel(i);
        unsigned char rgb[3];
        unsigned char out[3];
        for(int j = 0; j < 3; j++){
            rgb[j] = pTop.GetRGB(j);
        }

        if(red){
            float scaled = rgb[0] * x;
            // FIX: Clamp negative values to prevent wraparound
            out[0] = scaled < 0 ? 0 : (scaled > global_max ? global_max : (unsigned char)scaled);
        }else{
            out[0] = rgb[0];
        }

        if(green){
            float scaled = rgb[1] * y;
            // FIX: Clamp negative values to prevent wraparound
            out[1] = scaled < 0 ? 0 : (scaled > global_max ? global_max : (unsigned char)scaled);
        }else{
            out[1] = rgb[1];
        }

        if(blue){
            float scaled = rgb[2] * z;
            // FIX: Clamp negative values to prevent wraparound
            out[2] = scaled < 0 ? 0 : (scaled > global_max ? global_max : (unsigned char)scaled);
        }else{
            out[2] = rgb[2];
        }
        Pixel p = Pixel(out[0], out[1], out[2]);
        img.AddPixel(p);
    }
    return img;
}

vector<Image> HelperFunctions::SeperateRGB(const Image& top){
    // FIX: Removed redefinition of temp to avoid compilation error
    vector<Image> temp(3, Image(top.GetHeader())); // avoids repetition of getting the header
    //Seperate each layer
    for(int i = 0; i < top.GetPixelVectorCount(); i++){
        Pixel pTop = top.GetSinglePixel(i);
        unsigned char red = pTop.GetRGB(0);
        unsigned char green = pTop.GetRGB(1);
        unsigned char blue = pTop.GetRGB(2);
        Pixel red_pix = Pixel(red, red, red);
        Pixel green_pix = Pixel(green, green, green);
        Pixel blue_pix = Pixel(blue, blue, blue);

        temp.at(0).AddPixel(red_pix);
        temp.at(1).AddPixel(green_pix);
        temp.at(2).AddPixel(blue_pix);
    }
    return temp;
}

Image HelperFunctions::Combine(const Image& red, const Image& green, const Image& blue){
    //load images
    // FIX: Validate input sizes
    if (red.GetPixelVectorCount() != green.GetPixelVectorCount() || red.GetPixelVectorCount() != blue.GetPixelVectorCount()) {
        throw std::invalid_argument("Combine: Input images must have the same pixel count");
    }

    Image img = Image(red.GetHeader());
    for(int i = 0; i < red.GetPixelVectorCount(); i++){
        unsigned char rgb[3];

        rgb[0] = red.GetSinglePixel(i).GetRGB(0);
        rgb[1] = green.GetSinglePixel(i).GetRGB(1);
        rgb[2] = blue.GetSinglePixel(i).GetRGB(2);

        Pixel p = Pixel(rgb[0], rgb[1], rgb[2]);
        // FIX: Add pixel to output image
        img.AddPixel(p);
    }
    return img;
}

Image HelperFunctions::Rotate180(const Image& top){
    Image img = Image(top.GetHeader());

    //rotate image 180 degrees
    int width = top.GetWidth();
    int height = top.GetHeight();

    //rotate the image by accessing pixels from the bottom rgith corner to the top-left
    for(int y = height - 1; y >= 0; --y){
        for(int x = width - 1; x >= 0; --x){
            Pixel p = top.GetSinglePixel(y * width + x);
            img.AddPixel(p);
        }
    }
    return img;
}

Image HelperFunctions::Quadrant(const Image& first, const Image& second, const Image& third, const Image& fourth) {
    // Get the max heights for rows and widths for columns
    int leftWidth = std::max(first.GetWidth(), third.GetWidth());
    int rightWidth = std::max(second.GetWidth(), fourth.GetWidth());
    int topHeight = std::max(first.GetHeight(), second.GetHeight());
    int bottomHeight = std::max(third.GetHeight(), fourth.GetHeight());
    int maxWidth = leftWidth + rightWidth;
    int maxHeight = topHeight + bottomHeight;

    // Create a new header for the combined image
    Image::Header h = first.GetHeader();
    h.width = maxWidth;
    h.height = maxHeight;

    // Create the result image with the new header
    Image img(h);

    // Single loop to fill pixels in row-major order
    for (int y = 0; y < maxHeight; ++y) {
        for (int x = 0; x < maxWidth; ++x) {
            Pixel pixel(0, 0, 0); // Initialize with black pixel for out-of-bounds areas
            if (y < topHeight) {
                if (x < leftWidth && y < first.GetHeight() && x < first.GetWidth()) {
                    // Top-left (first)
                    pixel = first.GetSinglePixel(y * first.GetWidth() + x);
                } else if (x >= leftWidth && y < second.GetHeight() && (x - leftWidth) < second.GetWidth()) {
                    // Top-right (second)
                    pixel = second.GetSinglePixel(y * second.GetWidth() + (x - leftWidth));
                }
            } else {
                if (x < leftWidth && (y - topHeight) < third.GetHeight() && x < third.GetWidth()) {
                    // Bottom-left (third)
                    pixel = third.GetSinglePixel((y - topHeight) * third.GetWidth() + x);
                } else if (x >= leftWidth && (y - topHeight) < fourth.GetHeight() && (x - leftWidth) < fourth.GetWidth()) {
                    // Bottom-right (fourth)
                    pixel = fourth.GetSinglePixel((y - topHeight) * fourth.GetWidth() + (x - leftWidth));
                }
            }
            img.AddPixel(pixel); // Pass initialized pixel to AddPixel
        }
    }

    return img;
}
//Read file uses sizeof to make sure we read EXACTLY the amount of the data we need/
// Image HelperFunctions::readFile(string path) {
//     ifstream file(path, ios::binary);
//     if (file.is_open()) {
//         Image::Header header;
//         file.read(reinterpret_cast<char*>(&header.idLength), sizeof(header.idLength));
//         file.read(reinterpret_cast<char*>(&header.colorMapType), sizeof(header.colorMapType));
//         file.read(reinterpret_cast<char*>(&header.dataTypeCode), sizeof(header.dataTypeCode));
//         file.read(reinterpret_cast<char*>(&header.colorMapOrigin), sizeof(header.colorMapOrigin));
//         file.read(reinterpret_cast<char*>(&header.colorMapLength), sizeof(header.colorMapLength));
//         file.read(reinterpret_cast<char*>(&header.colorMapDepth), sizeof(header.colorMapDepth));
//         file.read(reinterpret_cast<char*>(&header.xOrigin), sizeof(header.xOrigin));
//         file.read(reinterpret_cast<char*>(&header.yOrigin), sizeof(header.yOrigin));
//         file.read(reinterpret_cast<char*>(&header.width), sizeof(header.width));
//         file.read(reinterpret_cast<char*>(&header.height), sizeof(header.height));
//         file.read(reinterpret_cast<char*>(&header.bitsPerPixel), sizeof(header.bitsPerPixel));
//         file.read(reinterpret_cast<char*>(&header.imageDescriptor), sizeof(header.imageDescriptor));

//         // FIX: Check if header read successfully
//         if (!file.good()) {
//             cout << "Failed to read header from " << path << endl;
//             file.close();
//             return Image();
//         }

//         Image image_input(header);

//         for (unsigned int i = 0; i < (header.height * header.width); i++) {
//             unsigned char r, g, b;
//             file.read(reinterpret_cast<char*>(&b), sizeof(b));
//             file.read(reinterpret_cast<char*>(&g), sizeof(g));
//             file.read(reinterpret_cast<char*>(&r), sizeof(r));
//             // FIX: Check if pixel data read successfully
//             if (!file.good()) {
//                 cout << "Incomplete pixel data in " << path << endl;
//                 file.close();
//                 return Image();
//             }
//             Pixel pix = Pixel(r, g, b);
//             image_input.AddPixel(pix); //extracts all the image's pixels and place it here
//         }

//         file.close();
//         return image_input;
//     }
//     cout << "A error in loading has occured." << endl;
//     return Image();
// }
// Image HelperFunctions::readFile(string path) {
//     ifstream file(path, ios::binary);
//     if (!file.is_open()) {
//         cout << "A error in loading has occurred." << endl;
//         return Image();
//     }

//     Image::Header header;
//     file.read(reinterpret_cast<char*>(&header.idLength), sizeof(header.idLength));
//     file.read(reinterpret_cast<char*>(&header.colorMapType), sizeof(header.colorMapType));
//     file.read(reinterpret_cast<char*>(&header.dataTypeCode), sizeof(header.dataTypeCode));
//     file.read(reinterpret_cast<char*>(&header.colorMapOrigin), sizeof(header.colorMapOrigin));
//     file.read(reinterpret_cast<char*>(&header.colorMapLength), sizeof(header.colorMapLength));
//     file.read(reinterpret_cast<char*>(&header.colorMapDepth), sizeof(header.colorMapDepth));
//     file.read(reinterpret_cast<char*>(&header.xOrigin), sizeof(header.xOrigin));
//     file.read(reinterpret_cast<char*>(&header.yOrigin), sizeof(header.yOrigin));
//     file.read(reinterpret_cast<char*>(&header.width), sizeof(header.width));
//     file.read(reinterpret_cast<char*>(&header.height), sizeof(header.height));
//     file.read(reinterpret_cast<char*>(&header.bitsPerPixel), sizeof(header.bitsPerPixel));
//     file.read(reinterpret_cast<char*>(&header.imageDescriptor), sizeof(header.imageDescriptor));

//     if (!file.good()) {
//         cout << "Failed to read header from " << path << endl;
//         file.close();
//         return Image();
//     }

//     // Validate TGA format
//     if (header.dataTypeCode != 2 || header.bitsPerPixel != 24) {
//         cout << "Unsupported TGA format in " << path << ": dataTypeCode=" << (int)header.dataTypeCode 
//              << ", bitsPerPixel=" << (int)header.bitsPerPixel << endl;
//         file.close();
//         return Image();
//     }

//     // Skip ID field if present
//     if (header.idLength > 0) {
//         file.ignore(header.idLength);
//     }

//     // Skip color map if present (assuming no color map for simplicity)
//     if (header.colorMapType != 0) {
//         int colorMapBytes = header.colorMapLength * (header.colorMapDepth / 8);
//         file.ignore(colorMapBytes);
//     }

//     Image image_input(header);
//     bool bottomToTop = !(header.imageDescriptor & 0x20); // Bit 5: 0 = bottom-to-top, 1 = top-to-bottom

//     if (bottomToTop) {
//         // Read bottom-to-top, adjust to top-to-bottom for storage
//         for (int y = header.height - 1; y >= 0; y--) {
//             for (int x = 0; x < header.width; x++) {
//                 unsigned char b, g, r;
//                 file.read(reinterpret_cast<char*>(&b), sizeof(b));
//                 file.read(reinterpret_cast<char*>(&g), sizeof(g));
//                 file.read(reinterpret_cast<char*>(&r), sizeof(r));
//                 if (!file.good()) {
//                     cout << "Incomplete pixel data in " << path << endl;
//                     file.close();
//                     return Image();
//                 }
//                 Pixel pix(r, g, b);
//                 image_input.AddPixel(pix);
//             }
//         }
//     } else {
//         // Already top-to-bottom
//         for (int i = 0; i < header.height * header.width; i++) {
//             unsigned char b, g, r;
//             file.read(reinterpret_cast<char*>(&b), sizeof(b));
//             file.read(reinterpret_cast<char*>(&g), sizeof(g));
//             file.read(reinterpret_cast<char*>(&r), sizeof(r));
//             if (!file.good()) {
//                 cout << "Incomplete pixel data in " << path << endl;
//                 file.close();
//                 return Image();
//             }
//             Pixel pix(r, g, b);
//             image_input.AddPixel(pix);
//         }
//     }

//     file.close();
//     return image_input;
// }

// Image HelperFunctions::readFile(string path) {
//     ifstream file(path, ios::binary);
//     if (!file.is_open()) {
//         cout << "A error in loading has occurred: Unable to open " << path << endl;
//         return Image();
//     }

//     // Get file size
//     file.seekg(0, ios::end);
//     streampos fileSize = file.tellg();
//     file.seekg(0, ios::beg);
//     cout << "File size of " << path << ": " << fileSize << " bytes" << endl;

//     Image::Header header;
//     file.read(reinterpret_cast<char*>(&header.idLength), sizeof(header.idLength));
//     file.read(reinterpret_cast<char*>(&header.colorMapType), sizeof(header.colorMapType));
//     file.read(reinterpret_cast<char*>(&header.dataTypeCode), sizeof(header.dataTypeCode));
//     file.read(reinterpret_cast<char*>(&header.colorMapOrigin), sizeof(header.colorMapOrigin));
//     file.read(reinterpret_cast<char*>(&header.colorMapLength), sizeof(header.colorMapLength));
//     file.read(reinterpret_cast<char*>(&header.colorMapDepth), sizeof(header.colorMapDepth));
//     file.read(reinterpret_cast<char*>(&header.xOrigin), sizeof(header.xOrigin));
//     file.read(reinterpret_cast<char*>(&header.yOrigin), sizeof(header.yOrigin));
//     file.read(reinterpret_cast<char*>(&header.width), sizeof(header.width));
//     file.read(reinterpret_cast<char*>(&header.height), sizeof(header.height));
//     file.read(reinterpret_cast<char*>(&header.bitsPerPixel), sizeof(header.bitsPerPixel));
//     file.read(reinterpret_cast<char*>(&header.imageDescriptor), sizeof(header.imageDescriptor));

//     if (!file.good()) {
//         cout << "Failed to read header from " << path << endl;
//         file.close();
//         return Image();
//     }

//     // Print header details
//     cout << "Header for " << path << ": "
//          << "idLength=" << (int)header.idLength
//          << ", colorMapType=" << (int)header.colorMapType
//          << ", dataTypeCode=" << (int)header.dataTypeCode
//          << ", width=" << header.width
//          << ", height=" << header.height
//          << ", bitsPerPixel=" << (int)header.bitsPerPixel
//          << ", imageDescriptor=" << (int)header.imageDescriptor << endl;

//     // Validate TGA format
//     if (header.dataTypeCode != 2 || header.bitsPerPixel != 24) {
//         cout << "Unsupported TGA format in " << path << ": dataTypeCode=" << (int)header.dataTypeCode 
//              << ", bitsPerPixel=" << (int)header.bitsPerPixel << endl;
//         file.close();
//         return Image();
//     }

//     // Skip ID field if present
//     if (header.idLength > 0) {
//         file.ignore(header.idLength);
//         cout << "Skipped " << (int)header.idLength << " bytes for ID field" << endl;
//     }

//     // Skip color map if present
//     if (header.colorMapType != 0) {
//         int colorMapBytes = header.colorMapLength * (header.colorMapDepth / 8);
//         file.ignore(colorMapBytes);
//         cout << "Skipped " << colorMapBytes << " bytes for color map" << endl;
//     }

//     // Calculate expected pixel data size
//     int expectedPixelBytes = header.width * header.height * 3;
//     cout << "Expected pixel data size: " << expectedPixelBytes << " bytes" << endl;
//     cout << "Total expected file size: " << (18 + header.idLength + (header.colorMapType ? header.colorMapLength * header.colorMapDepth / 8 : 0) + expectedPixelBytes) << " bytes" << endl;

//     Image image_input(header);
//     bool bottomToTop = !(header.imageDescriptor & 0x20); // Bit 5: 0 = bottom-to-top, 1 = top-to-bottom
//     cout << "Row order: " << (bottomToTop ? "bottom-to-top" : "top-to-bottom") << endl;
//     if (bottomToTop) {
//         for (int y = header.height - 1; y >= 0; y--) {
//             for (int x = 0; x < header.width; x++) {
//                 unsigned char b, g, r;
//                 file.read(reinterpret_cast<char*>(&b), sizeof(b));
//                 file.read(reinterpret_cast<char*>(&g), sizeof(g));
//                 file.read(reinterpret_cast<char*>(&r), sizeof(r));
//                 if (!file.good()) {
//                     cout << "Incomplete pixel data in " << path << " at pixel (" << x << ", " << y << ")" << endl;
//                     cout << "Bytes read so far: " << file.tellg() << endl;
//                     file.close();
//                     return Image();
//                 }
//                 Pixel pix(r, g, b);
//                 image_input.AddPixel(pix);
//             }
//         }
//     } else {
//         for (int i = 0; i < header.height * header.width; i++) {
//             unsigned char b, g, r;
//             file.read(reinterpret_cast<char*>(&b), sizeof(b));
//             file.read(reinterpret_cast<char*>(&g), sizeof(g));
//             file.read(reinterpret_cast<char*>(&r), sizeof(r));
//             if (!file.good()) {
//                 cout << "Incomplete pixel data in " << path << " at pixel " << i << endl;
//                 cout << "Bytes read so far: " << file.tellg() << endl;
//                 file.close();
//                 return Image();
//             }
//             Pixel pix(r, g, b);
//             image_input.AddPixel(pix);
//         }
//     }

//     cout << "Successfully read " << path << endl;
//     file.close();
//     return image_input;
// }

// bool HelperFunctions::writeFile(std::string path, Image& img) {
//     if (img.GetPixelVectorCount() != img.GetHeader().width * img.GetHeader().height) {
//         return false;
//     }

//     std::ofstream file(path, std::ios::binary);
//     if (file.is_open()) {
//         Image::Header head = img.GetHeader();
//         file.write(reinterpret_cast<char*>(&head.idLength), sizeof(head.idLength));
//         file.write(reinterpret_cast<char*>(&head.colorMapType), sizeof(head.colorMapType));
//         file.write(reinterpret_cast<char*>(&head.dataTypeCode), sizeof(head.dataTypeCode));
//         file.write(reinterpret_cast<char*>(&head.colorMapOrigin), sizeof(head.colorMapOrigin));
//         file.write(reinterpret_cast<char*>(&head.colorMapLength), sizeof(head.colorMapLength));
//         file.write(reinterpret_cast<char*>(&head.colorMapDepth), sizeof(head.colorMapDepth));
//         file.write(reinterpret_cast<char*>(&head.xOrigin), sizeof(head.xOrigin));
//         file.write(reinterpret_cast<char*>(&head.yOrigin), sizeof(head.yOrigin));
//         file.write(reinterpret_cast<char*>(&head.width), sizeof(head.width));
//         file.write(reinterpret_cast<char*>(&head.height), sizeof(head.height));
//         file.write(reinterpret_cast<char*>(&head.bitsPerPixel), sizeof(head.bitsPerPixel));
//         file.write(reinterpret_cast<char*>(&head.imageDescriptor), sizeof(head.imageDescriptor));

//         for (int i = 0; i < img.GetPixelVectorCount(); i++) {
//             Pixel pix = img.GetSinglePixel(i);
//             unsigned char rgb[3] = { pix.GetRGB(0), pix.GetRGB(1), pix.GetRGB(2) };
//             file.write(reinterpret_cast<char*>(&rgb[2]), sizeof(rgb[2])); // B
//             file.write(reinterpret_cast<char*>(&rgb[1]), sizeof(rgb[1])); // G
//             file.write(reinterpret_cast<char*>(&rgb[0]), sizeof(rgb[0])); // R
//         }

//         file.close();
//         return true;
//     }
//     return false;
// }
