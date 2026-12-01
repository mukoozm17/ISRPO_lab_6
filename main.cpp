#include "bmp.h"
#include "watermark.h"
#include <iostream>

using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 4) {
        cerr << "Не хватает аргументов\n";
        return 1;
    }

    BMPFile original, watermark;

    if (original.load(argv[1]) != 0) {
        cerr << "Не удалось загрузить исходное изображение\n";
        return 1;
    }

    if (watermark.load(argv[2]) != 0) {
        cerr << "Не удалось загрузить водяной знак\n";
        return 1;
    }

    if (applyWatermark(original, watermark, 0.3) != 0) {
        cerr << "Не удалось наложить водяной знак\n";
        return 1;
    }

    if (original.save(argv[3]) != 0) {
        cerr << "Не удалось сохранить результат\n";
        return 1;
    }

    return 0;
}