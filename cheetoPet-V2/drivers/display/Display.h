#pragma once

#include <cstdint>
#include <cstddef>
#include "Font.h"

namespace display {

struct Bitmap {
    uint16_t width;
    uint16_t height;
    const uint8_t* data;
    uint32_t dataSize;
    bool transparency;
    uint8_t transparentColor;
};

using Color = uint16_t;

constexpr Color rgb565(uint8_t r, uint8_t g, uint8_t b)
{
    return static_cast<Color>(
        ((r & 0xF8) << 8) |
        ((g & 0xFC) << 3) |
        (b >> 3)
    );
}

// DB32 colour palette colours + names
constexpr Color DB1 = rgb565(0, 0, 0);
constexpr Color DB2 = rgb565(34, 32, 52);  
constexpr Color DB3 = rgb565(69, 40, 60);
constexpr Color DB4 = rgb565(102, 57, 49);
constexpr Color DB5 = rgb565(143, 86, 59);
constexpr Color DB6 = rgb565(223, 113, 38);
constexpr Color DB7 = rgb565(217, 160, 102);
constexpr Color DB8 = rgb565(238, 195, 154);
constexpr Color DB9 = rgb565(251, 242, 54);
constexpr Color DB10 = rgb565(153, 229, 80);
constexpr Color DB11 = rgb565(106, 190, 48);
constexpr Color DB12 = rgb565(55, 148, 110);
constexpr Color DB13 = rgb565(75, 105, 47);
constexpr Color DB14 = rgb565(82, 75, 36);
constexpr Color DB15 = rgb565(50, 60, 57);
constexpr Color DB16 = rgb565(63, 63, 116);
constexpr Color DB17 = rgb565(48, 96, 130);
constexpr Color DB18 = rgb565(91, 110, 225);
constexpr Color DB19 = rgb565(99, 155, 255);
constexpr Color DB20 = rgb565(95, 205, 228);
constexpr Color DB21 = rgb565(203, 219, 252);
constexpr Color DB22 = rgb565(255, 255, 255);
constexpr Color DB23 = rgb565(155, 173, 183);
constexpr Color DB24 = rgb565(132, 126, 135);
constexpr Color DB25 = rgb565(105, 106, 106);
constexpr Color DB26 = rgb565(89, 86, 82);
constexpr Color DB27 = rgb565(118, 66, 138);
constexpr Color DB28 = rgb565(172, 50, 50);
constexpr Color DB29 = rgb565(217, 87, 99);
constexpr Color DB30 = rgb565(215, 123, 186);
constexpr Color DB31 = rgb565(143, 151, 74);
constexpr Color DB32 = rgb565(138, 111, 48);

// colour names
constexpr uint8_t BLACK       = 0;
constexpr uint8_t DARK_PURPLE = 1;
constexpr uint8_t DARK_MAROON = 2;
constexpr uint8_t DARK_BROWN  = 3;
constexpr uint8_t BROWN       = 4;
constexpr uint8_t ORANGE      = 5;
constexpr uint8_t TAN         = 6;
constexpr uint8_t PEACH       = 7;
constexpr uint8_t YELLOW      = 8;
constexpr uint8_t LIME        = 9;
constexpr uint8_t GREEN       = 10;
constexpr uint8_t TEAL        = 11;
constexpr uint8_t OLIVE_GREEN = 12;
constexpr uint8_t OLIVE       = 13;
constexpr uint8_t CHARCOAL    = 14;
constexpr uint8_t NAVY        = 15;
constexpr uint8_t BLUE        = 16;
constexpr uint8_t ROYAL_BLUE  = 17;
constexpr uint8_t SKY_BLUE    = 18;
constexpr uint8_t CYAN        = 19;
constexpr uint8_t PALE_BLUE   = 20;
constexpr uint8_t WHITE       = 21;
constexpr uint8_t LIGHT_GREY  = 22;
constexpr uint8_t GREY        = 23;
constexpr uint8_t DARK_GREY   = 24;
constexpr uint8_t BROWN_GREY  = 25;
constexpr uint8_t PURPLE      = 26;
constexpr uint8_t RED         = 27;
constexpr uint8_t CORAL       = 28;
constexpr uint8_t PINK        = 29;
constexpr uint8_t YELLOW_OLIVE = 30;
constexpr uint8_t MUSTARD     = 31;

constexpr Color palette[32] = {
    DB1, DB2, DB3, DB4, DB5, DB6, DB7, DB8,
    DB9, DB10, DB11, DB12, DB13, DB14, DB15, DB16,
    DB17, DB18, DB19, DB20, DB21, DB22, DB23, DB24,
    DB25, DB26, DB27, DB28, DB29, DB30, DB31, DB32,
};

enum class Rotation : uint8_t
{
    Rotation0   = 0,
    Rotation90  = 1,
    Rotation180 = 2,
    Rotation270  = 3
};

class Display
{
public:
    static constexpr int NativeWidth  = 240;
    static constexpr int NativeHeight = 320;

    virtual ~Display() = default;

    virtual bool begin() = 0;
    virtual void present() = 0;

    virtual uint8_t* framebuffer() = 0;
    virtual const uint8_t* framebuffer() const = 0;

    // ------------------------------------------------------------
    // Display configuration
    // ------------------------------------------------------------

    void setRotation(Rotation rotation);

    Rotation getRotation() const;

    int width() const;
    int height() const;

    // ------------------------------------------------------------
    // Basic drawing
    // ------------------------------------------------------------

    void drawPixel(
        int x,
        int y,
        uint8_t color
    );

    uint8_t getPixel(
        int x,
        int y
    ) const;

    void fillScreen(uint8_t color);

    void drawFastHLine(
        int x,
        int y,
        int w,
        uint8_t color
    );

    void drawFastVLine(
        int x,
        int y,
        int h,
        uint8_t color
    );

    void drawLine(
        int x0,
        int y0,
        int x1,
        int y1,
        uint8_t color
    );

    void drawRect(
        int x,
        int y,
        int w,
        int h,
        uint8_t color
    );

    void fillRect(
        int x,
        int y,
        int w,
        int h,
        uint8_t color
    );

    void drawRoundRect(
        int x,
        int y,
        int w,
        int h,
        int radius,
        uint8_t color
    );

    void drawThickRoundRect(
        int x,
        int y,
        int w,
        int h,
        int radius,
        int thickness,
        uint8_t color
    );

    void fillRoundRect(
        int x,
        int y,
        int w,
        int h,
        int radius,
        uint8_t color
    );

    void drawCircle(
        int x,
        int y,
        int radius,
        uint8_t color
    );

    void fillCircle(
        int x,
        int y,
        int radius,
        uint8_t color
    );

    void drawTriangle(
        int x0, int y0,
        int x1, int y1,
        int x2, int y2,
        uint8_t color
    );

    void fillTriangle(
        int x0, int y0,
        int x1, int y1,
        int x2, int y2,
        uint8_t color
    );

    // ------------------------------------------------------------
    // Images
    // ------------------------------------------------------------

    void drawBitmap(
        int x,
        int y,
        const uint8_t* pixels,
        int w,
        int h
    );

    void pushImage(
        int x,
        int y,
        int w,
        int h,
        const uint8_t* pixels,
        int stride = 0
    );

    void drawMonoBitmap(
        int x,
        int y,
        const uint8_t* bitmap,
        int w,
        int h,
        uint8_t fg,
        uint8_t bg = 0,
        bool transparent = false
    );

    void drawBitmap(
        const Bitmap& bitmap
    );

    void drawBitmap(
        int x, 
        int y, 
        const Bitmap& bitmap
    );

    void drawBitmap(
        int x, 
        int y, 
        const Bitmap& bitmap,
        int scale
    );

    void drawBitmap(
        int x, 
        int y, 
        const Bitmap& bitmap,
        int scale,
        bool flipped
    );

    void drawBitmapHelper(
        int x, 
        int y, 
        const Bitmap& bitmap, 
        int scale, 
        bool flipped
    );

    uint8_t getPixel(
        const Bitmap& bitmap,
        uint32_t index
    );

    void setSoftBrightness(
        int brightness
    );

    // ------------------------------------------------------------
    // Text
    // ------------------------------------------------------------

    void setTextColor(uint8_t color);

    void setTextColor(
        uint8_t fg,
        uint8_t bg
    );

    void setTextSize(uint8_t size);
    
    void setCursor(
        int x,
        int y
    );

    int cursorX() const;
    int cursorY() const;

    void drawChar(
        int x,
        int y,
        char c,
        uint8_t color
    );

    void drawChar(char c);

    void drawCenteredText(const char* text, int y);

    void print(const char* text);
    void println(const char* text);
    void print(char c);

    void print(int value);
    void print(unsigned int value);

    void print(long value);
    void print(unsigned long value);

    void print(long long value);
    void print(unsigned long long value);

    void print(float value, int decimals = 2);
    void print(double value, int decimals = 2);

    void println();

    void println(char c);

    void println(int value);
    void println(unsigned int value);

    void println(long value);
    void println(unsigned long value);

    void println(long long value);
    void println(unsigned long long value);

    void println(float value, int decimals = 2);
    void println(double value, int decimals = 2);

    void setFont(const Font& font);

    const Font& getFont() const;

    uint8_t fontHeight() const;

    int textWidth(const char* text) const;
    
    int textWidth(
        const char* text,
        const Font& font
    ) const;
    
    // ------------------------------------------------------------
    // Clipping
    // ------------------------------------------------------------

    void setClipRect(
        int x,
        int y,
        int w,
        int h
    );

    void resetClipRect();

protected:

    Display();

    /*
     * Backend-specific operations.
     *
     * Coordinates passed here are always native, unrotated
     * framebuffer coordinates.
     */
    virtual void writePixelNative(
        int x,
        int y,
        uint8_t color
    ) = 0;

    virtual uint8_t readPixelNative(
        int x,
        int y
    ) const = 0;

    bool logicalInBounds(
        int x,
        int y
    ) const;

    bool logicalInClip(
        int x,
        int y
    ) const;

    void logicalToNative(
        int x,
        int y,
        int& nativeX,
        int& nativeY
    ) const;

    uint8_t textColor_;
    uint8_t textBackground_;

    bool textBackgroundEnabled_;

    uint8_t textSize_;

    int cursorX_;
    int cursorY_;

    int sBrightness_;

private:

    Rotation rotation_;

    int logicalWidth_;
    int logicalHeight_;

    int clipX_;
    int clipY_;
    int clipW_;
    int clipH_;

    const Font* font_;
};

} // namespace display