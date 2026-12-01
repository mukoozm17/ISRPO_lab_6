#include "bmp.h"

#include <algorithm>

int applyWatermark(BMPFile& original, BMPFile& watermark, double alpha) {
    alpha = max(0.0, min(1.0, alpha));

    int startX = (original.width - watermark.width) / 2;
    int startY = (original.height - watermark.height) / 2;

    for (int y = 0; y < watermark.height; y++) {
        for (int x = 0; x < watermark.width; x++) {
            int dstX = startX + x;
            int dstY = startY + y;

            if (dstX < 0 || dstX >= original.width ||
                dstY < 0 || dstY >= original.height)
                continue;

            Pixel& a = original.pixels[dstY * original.width + dstX];
            Pixel& b = watermark.pixels[y * watermark.width + x];

            a.red   = a.red   * (1 - alpha) + b.red   * alpha;
            a.green = a.green * (1 - alpha) + b.green * alpha;
            a.blue  = a.blue  * (1 - alpha) + b.blue  * alpha;
        }
    }

    return 0;
}