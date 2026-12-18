#pragma once

#include <cstdint>
#include <cstddef>
#include "Font.h"

namespace display {

using Color = uint16_t;

constexpr Color rgb565(uint8_t r, uint8_t g, uint8_t b)
{
    return static_cast<Color>(
        ((r & 0xF8) << 8) |
        ((g & 0xFC) << 3) |
        (b >> 3)
    );
}

// regular boring stupid normal colours
constexpr Color BLACK   = rgb565(0,   0,   0);
constexpr Color WHITE   = rgb565(255, 255, 255);
// constexpr Color RED     = rgb565(255, 0,   0);
// constexpr Color GREEN   = rgb565(0,   255, 0);
// constexpr Color BLUE    = rgb565(0,   0,   255);
// constexpr Color YELLOW  = rgb565(255, 255, 0);
// constexpr Color CYAN    = rgb565(0,   255, 255);
// constexpr Color MAGENTA = rgb565(255, 0,   255);
// constexpr Color GRAY    = rgb565(128, 128, 128);

// DB32 colour palette colours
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
constexpr Color DB25 = rgb565(105, 106, 106);
constexpr Color DB26 = rgb565(89, 86, 82);
constexpr Color DB27 = rgb565(118, 66, 138);
constexpr Color DB28 = rgb565(172, 50, 50);
constexpr Color DB29 = rgb565(217, 87, 99);
constexpr Color DB30 = rgb565(215, 123, 186);
constexpr Color DB31 = rgb565(143, 151, 74);
constexpr Color DB32 = rgb565(138, 111, 48);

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

    virtual Color* framebuffer() = 0;
    virtual const Color* framebuffer() const = 0;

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
        Color color
    );

    Color getPixel(
        int x,
        int y
    ) const;

    void fillScreen(Color color);

    void drawFastHLine(
        int x,
        int y,
        int w,
        Color color
    );

    void drawFastVLine(
        int x,
        int y,
        int h,
        Color color
    );

    void drawLine(
        int x0,
        int y0,
        int x1,
        int y1,
        Color color
    );

    void drawRect(
        int x,
        int y,
        int w,
        int h,
        Color color
    );

    void fillRect(
        int x,
        int y,
        int w,
        int h,
        Color color
    );

    void drawRoundRect(
        int x,
        int y,
        int w,
        int h,
        int radius,
        Color color
    );

    void fillRoundRect(
        int x,
        int y,
        int w,
        int h,
        int radius,
        Color color
    );

    void drawCircle(
        int x,
        int y,
        int radius,
        Color color
    );

    void fillCircle(
        int x,
        int y,
        int radius,
        Color color
    );

    void drawTriangle(
        int x0, int y0,
        int x1, int y1,
        int x2, int y2,
        Color color
    );

    void fillTriangle(
        int x0, int y0,
        int x1, int y1,
        int x2, int y2,
        Color color
    );

    // ------------------------------------------------------------
    // Images
    // ------------------------------------------------------------

    void drawBitmap(
        int x,
        int y,
        const Color* pixels,
        int w,
        int h
    );

    void pushImage(
        int x,
        int y,
        int w,
        int h,
        const Color* pixels,
        int stride = 0
    );

    void drawMonoBitmap(
        int x,
        int y,
        const uint8_t* bitmap,
        int w,
        int h,
        Color fg,
        Color bg = BLACK,
        bool transparent = false
    );

    // ------------------------------------------------------------
    // Text
    // ------------------------------------------------------------

    void setTextColor(Color color);

    void setTextColor(
        Color fg,
        Color bg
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
        Color color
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
        Color color
    ) = 0;

    virtual Color readPixelNative(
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

    Color textColor_;
    Color textBackground_;

    bool textBackgroundEnabled_;

    uint8_t textSize_;

    int cursorX_;
    int cursorY_;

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