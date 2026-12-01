#include "bmp.h"
#include <fstream>
using namespace std;


int BMPFile::load(char* filename) {
    ifstream file(filename, ios::binary);

    if (!file) {
        return -1;
    }

    file.read(
        reinterpret_cast<char*>(&fileHeader),
        sizeof(fileHeader)
    );

    file.read(
        reinterpret_cast<char*>(&infoHeader),
        sizeof(infoHeader)
    );

    width = infoHeader.biWidth;
    height = infoHeader.biHeight;

    rowSize = static_cast<size_t>(width) * sizeof(Pixel);

    padding = (4 - rowSize % 4) % 4;

    pixels.resize(static_cast<size_t>(width) * height);

    file.seekg(fileHeader.bfOffBits, ios::beg);

    for (int y = 0; y < height; ++y) {
        Pixel* row = pixels.data() + (y * width);

        file.read(
            reinterpret_cast<char*>(row),
            (rowSize)
        );

        if (padding != 0) {
            file.seekg((padding), ios::cur);
        }
    }

    return 0;
}

Pixel BMPFile::getPixel(int x, int y) {
    return pixels.at(static_cast<size_t>(y) * width + x);
}

int BMPFile::save(char* filename) {
    ofstream file(filename, ios::binary);

    if (!file) {
        return 1;
    }
    const uint8_t paddingBytes[3] = {0, 0, 0};

    fileHeader.bfType = 0x4D42;
    fileHeader.bfReserved1 = 0;
    fileHeader.bfReserved2 = 0;
    fileHeader.bfOffBits = sizeof(BITMAPFILEHEADER) + sizeof(BITMAPINFOHEADER);

    infoHeader.biSize = sizeof(BITMAPINFOHEADER);
    infoHeader.biPlanes = 1;
    infoHeader.biBitCount = 24;
    infoHeader.biCompression = 0;
    infoHeader.biSizeImage = static_cast<uint32_t>((rowSize + padding) * height);

    fileHeader.bfSize = fileHeader.bfOffBits + infoHeader.biSizeImage;

    file.write(
        reinterpret_cast<const char*>(&fileHeader),
        sizeof(fileHeader)
    );

    file.write(
        reinterpret_cast<const char*>(&infoHeader),
        sizeof(infoHeader)
    );

    for (int y = 0; y < height; ++y) {

        const Pixel* row = pixels.data() + static_cast<size_t>(y) * width;

        file.write(
            reinterpret_cast<const char*>(row),
            static_cast<streamsize>(rowSize)
        );

        if (padding > 0) {
            file.write(
                reinterpret_cast<const char*>(paddingBytes),
                static_cast<streamsize>(padding)
            );
        }
    }

    file.close();
    return 0;
}