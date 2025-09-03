#include "StdAfx.h"
#include "Text.h"
#include "macros.h"
#include "Interface.h"
#include "ServerInfo.h"

#include <sstream>
#include <iostream>
#include <string>
#include <atlbase.h> // Add this include at the top of the file

#include <Windows.h>
#include <gl/GL.h>
// Thêm ở đầu file
#define SAFE_DELETE_OBJECT(obj) if(obj) { DeleteObject(obj); obj = NULL; }

CMuText* g_Text = new CMuText;

void CMuText::Out(char* text, int x, int y) {
    __asm {
        PUSH 0;
        PUSH 0;
        PUSH 0;
        PUSH 0;
        PUSH text;
        PUSH y;
        PUSH x;

        MOV EDX, TEXT_GET_CONTEXT;
        CALL EDX;
        MOV ECX, EAX;
        MOV EDX, TEXT_PRINT;
        CALL EDX;
    }
}

void CMuText::SetFont(HFONT hFont) {
    __asm {
        PUSH hFont;
        MOV EDX, TEXT_GET_CONTEXT;
        CALL EDX;
        MOV ECX, EAX;
        MOV EDX, TEXT_SET_FONT;
        CALL EDX;
    }
}

void CMuText::SetColor(COLORREF color) {
    __asm {
        PUSH color;
        MOV EAX, TEXT_GET_CONTEXT;
        CALL EAX;
        MOV ECX, EAX;
        MOV EAX, TEXT_SET_COLOR;
        CALL EAX;
    }
}

void CMuText::SetBack(COLORREF color) {
    BYTE r = GetRValue(color);
    BYTE g = GetGValue(color);
    BYTE b = GetBValue(color);
    BYTE a = GetAValue(color);
    __asm {
        PUSH a;
        PUSH b;
        PUSH g;
        PUSH r;
        MOV EDX, TEXT_GET_CONTEXT;
        CALL EDX;
        MOV ECX, EAX;
        MOV EDX, TEXT_SET_BK_COLOR;
        CALL EDX;
    }
}

CGlFont* g_Font2[100];


//CGlFont::CGlFont(const wchar_t* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset)
//{
//    // Tạo font GDI
//    m_Font = CreateFontW(
//        Size, 0, 0, 0, Weight,
//        bItalic, bUnderline, FALSE,
//        charset,
//        OUT_TT_PRECIS,
//        CLIP_DEFAULT_PRECIS,
//        ANTIALIASED_QUALITY,
//        FF_DONTCARE | DEFAULT_PITCH,
//        Name
//    );
//
//    if (!m_Font)
//    {
//        DWORD err = GetLastError();
//        char msg[256];
//        sprintf(msg, "CreateFont failed (Error: %d)", err);
//        pDrawMessage(msg, 1);
//        return;
//    }
//
//    // Khởi tạo texture OpenGL
//    width_ = 256;
//    height_ = 256;
//    spacing_ = Size / 3;
//    fontSize_ = Size;
//
//    HDC hDC = CreateCompatibleDC(NULL);
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//
//    // Tạo texture bitmap
//    BITMAPINFO bmi = { 0 };
//    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//    bmi.bmiHeader.biWidth = width_;
//    bmi.bmiHeader.biHeight = -height_;
//    bmi.bmiHeader.biPlanes = 1;
//    bmi.bmiHeader.biBitCount = 32;
//
//    DWORD* pBitmapBits;
//    HBITMAP hbmBitmap = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, (void**)&pBitmapBits, NULL, 0);
//    HGDIOBJ hbmOld = SelectObject(hDC, hbmBitmap);
//
//    // Thiết lập màu sắc
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkColor(hDC, RGB(0, 0, 0));
//    SetTextAlign(hDC, TA_TOP);
//
//    // Tạo texture
//    glGenTextures(1, &texture_);
//    glBindTexture(GL_TEXTURE_2D, texture_);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
//
//    // Dọn dẹp
//    SelectObject(hDC, hbmOld);
//    SelectObject(hDC, hOldFont);
//    DeleteObject(hbmBitmap);
//    DeleteDC(hDC);
//}

//CGlFont::CGlFont(const char* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset)
//{
//    // Phần 1: Tạo font GDI đơn giản
//    m_Font = CreateFontA(
//        Size, 0, 0, 0, Weight,
//        bItalic, bUnderline, FALSE,
//        charset,
//        OUT_DEFAULT_PRECIS,
//        CLIP_DEFAULT_PRECIS,
//        DEFAULT_QUALITY,  // Thay đổi từ ANTIALIASED_QUALITY
//        DEFAULT_PITCH | FF_DONTCARE,
//        Name
//    );
//
//    if (!m_Font) {
//        pDrawMessage("CreateFontA failed", 1);
//        return;
//    }
//
//    // Phần 2: Khởi tạo OpenGL texture (ĐƠN GIẢN HÓA)
//    width_ = 256;
//    height_ = 256;
//    texture_ = 0;
//
//    HDC hDC = CreateCompatibleDC(NULL);
//    if (!hDC) return;
//
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//
//    // Tạo bitmap đơn giản
//    HBITMAP hBitmap = CreateCompatibleBitmap(hDC, width_, height_);
//    if (!hBitmap) {
//        SelectObject(hDC, hOldFont);
//        DeleteDC(hDC);
//        return;
//    }
//
//    SelectObject(hDC, hBitmap);
//
//    // Thiết lập màu cơ bản
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkColor(hDC, RGB(0, 0, 0));
//
//    // Vẽ ký tự test
//    TextOutA(hDC, 0, 0, "TEST", 4);
//
//    // Tạo texture OpenGL cơ bản
//    glGenTextures(1, &texture_);
//    if (texture_ == 0) {
//        pDrawMessage("glGenTextures failed", 1);
//    }
//    else {
//        glBindTexture(GL_TEXTURE_2D, texture_);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
//
//        BITMAP bitmap;
//        GetObject(hBitmap, sizeof(BITMAP), &bitmap);
//
//        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB,
//            bitmap.bmWidth, bitmap.bmHeight,
//            0, GL_BGR_EXT, GL_UNSIGNED_BYTE, bitmap.bmBits);
//    }
//
//    // Dọn dẹp
//    SelectObject(hDC, hOldFont);
//    DeleteObject(hBitmap);
//    DeleteDC(hDC);
//}

//CGlFont::CGlFont(const char* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset)
//{
//    m_Font = CreateFontA(
//        Size, 0, 0, 0, Weight,
//        bItalic, bUnderline, FALSE,
//        charset,
//        OUT_TT_PRECIS,
//        CLIP_DEFAULT_PRECIS,
//        DEFAULT_QUALITY,
//        DEFAULT_PITCH | FF_DONTCARE,
//        Name
//    );
//
//    texture_ = 0;
//    width_ = 256;
//    height_ = 256;
//
//    if (!m_Font) return;
//
//    HDC hDC = CreateCompatibleDC(NULL);
//    if (!hDC) return;
//
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//
//    // Tạo bitmap đơn giản
//    HBITMAP hBitmap = CreateCompatibleBitmap(hDC, width_, height_);
//    if (!hBitmap) {
//        SelectObject(hDC, hOldFont);
//        DeleteDC(hDC);
//        return;
//    }
//
//    SelectObject(hDC, hBitmap);
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkColor(hDC, RGB(0, 0, 0));
//    TextOutA(hDC, 10, 10, "TEST", 4);
//
//    // Tạo texture OpenGL
//    glGenTextures(1, &texture_);
//    if (texture_) {
//        glBindTexture(GL_TEXTURE_2D, texture_);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//
//        BITMAP bitmap;
//        GetObject(hBitmap, sizeof(bitmap), &bitmap);
//        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB,
//            bitmap.bmWidth, bitmap.bmHeight,
//            0, GL_BGR_EXT, GL_UNSIGNED_BYTE, bitmap.bmBits);
//    }
//
//    // Dọn dẹp
//    SelectObject(hDC, hOldFont);
//    SAFE_DELETE_OBJECT(hBitmap);
//    DeleteDC(hDC);
//}
//CGlFont::CGlFont(const char* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset)
//{
//    m_Font = CreateFontA(
//        Size, 0, 0, 0, Weight,
//        bItalic, bUnderline, FALSE,
//        charset,
//        OUT_TT_PRECIS,
//        CLIP_DEFAULT_PRECIS,
//        DEFAULT_QUALITY,
//        DEFAULT_PITCH | FF_DONTCARE,
//        Name
//    );
//
//    texture_ = 0;
//    if (!m_Font) return;
//
//    // Tạo texture đơn giản màu đen để test
//    glGenTextures(1, &texture_);
//    if (texture_)
//    {
//        unsigned char pixels[] = { 0,0,0, 255,255,255, 255,255,255, 0,0,0 }; // 2x2 texture
//        glBindTexture(GL_TEXTURE_2D, texture_);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
//        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 2, 2, 0, GL_RGB, GL_UNSIGNED_BYTE, pixels);
//    }
//}

//CGlFont::CGlFont_OK(const char* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset) {
//    m_Font = CreateFontA(Size, 0, 0, 0, Weight, bItalic, bUnderline, FALSE, charset,
//        OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, NONANTIALIASED_QUALITY,
//        DEFAULT_PITCH | FF_DONTCARE, Name);
//
//    //// Khởi tạo texture cơ bản
//    //glGenTextures(1, &texture_);
//    //glBindTexture(GL_TEXTURE_2D, texture_);
//    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//
//    //// Tạo texture trống
//    //unsigned char pixels[] = { 0,0,0,0 }; // 1x1 transparent pixel
//    //glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixels);
//
//    m_Font = CreateFontA(Size, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
//        DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
//        ANTIALIASED_QUALITY, FF_DONTCARE, Name);
//
//    // Tạo display lists cho ASCII (0-255)
//    HDC hDC = wglGetCurrentDC();
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//    wglUseFontBitmaps(hDC, 0, 255, 1000);
//    SelectObject(hDC, hOldFont);
//
//    
//}

// KHÔNG khai báo default parameters ở đây
CGlFont::CGlFont(const char* Name, int Size, int Weight, bool bItalic) {
    // Implementation không thay đổi
    m_Font = CreateFontA(
        Size, 0, 0, 0, Weight,
        bItalic, FALSE, FALSE,
        VIETNAMESE_CHARSET,
        OUT_TT_PRECIS,
        CLIP_DEFAULT_PRECIS,
        NONANTIALIASED_QUALITY,
        DEFAULT_PITCH | FF_DONTCARE,
        Name
    );
}

CGlFont::~CGlFont()
{
    if (m_Font) DeleteObject(m_Font);
}



//CGlFont::CGlFont(TCHAR* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline) {
// Thêm tham số charset vào constructor
//CGlFont::CGlFont(TCHAR* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset = DEFAULT_CHARSET) {
//CGlFont::CGlFont(TCHAR* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset ) {
//    /*m_Font = CreateFont(Size, 0, 0, 0, Weight, bItalic, bUnderline, FALSE,
//        g_ServerInfo->GetCharset(), OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
//        ANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH, Name);*/
//    //m_Font = CreateFont(Size, 0, 0, 0, Weight, bItalic, bUnderline, FALSE, charset, // Sử dụng charset được truyền vào
//    //    OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
//    //    ANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH, Name);
//    m_Font = CreateFont(Size, 0, 0, 0, Weight, bItalic, bUnderline, FALSE, VIETNAMESE_CHARSET, // Sử dụng charset được truyền vào
//        OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
//        ANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH, Name);
//
//    if (!m_Font) {
//        pDrawMessage("Failed to create font", 1);
//    }
//
//    width_ = 128;
//    height_ = 128;
//
//    spacing_ = Size / 3;
//    fontSize_ = Size;
//
//    if (!m_Font) {
//        return;
//    }
//
//    HDC hDC = CreateCompatibleDC(NULL);
//    SetMapMode(hDC, MM_TEXT);
//
//    HFONT hFontOld = (HFONT)SelectObject(hDC, m_Font);
//
//    PAINT_RESULT p;
//    while (PAINT_MORE_DATA == (p = PaintAlphabet(hDC, true))) {
//        width_ *= 2;
//        height_ *= 2;
//    }
//
//    DWORD* pBitmapBits;
//    BITMAPINFO bmi;
//    ZeroMemory(&bmi.bmiHeader, sizeof(BITMAPINFOHEADER));
//    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//    bmi.bmiHeader.biWidth = (int)width_;
//    bmi.bmiHeader.biHeight = -(int)height_;
//    bmi.bmiHeader.biPlanes = 1;
//    bmi.bmiHeader.biCompression = BI_RGB;
//    bmi.bmiHeader.biBitCount = 32;
//
//    HBITMAP hbmBitmap = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS,
//        (void**)&pBitmapBits, NULL, 0);
//
//    HGDIOBJ hbmOld = SelectObject(hDC, hbmBitmap);
//
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkColor(hDC, RGB(0, 0, 0));
//    SetTextAlign(hDC, TA_TOP);
//
//    p = PaintAlphabet(hDC, false);
//    if (p == PAINT_SUCCESS) {
//        glGenTextures(1, &texture_);
//        BITMAP bitmap;
//        GetObject(hbmBitmap, sizeof(BITMAP), &bitmap);
//        glBindTexture(GL_TEXTURE_2D, texture_);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
//        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width_, height_, 0, GL_RGBA, GL_UNSIGNED_BYTE, bitmap.bmBits);
//        if (texture_ == 0) {
//            pDrawMessage("ERROR: Texture creation failed", 1);
//        }
//        if (texCoords_ == nullptr) {
//            pDrawMessage("ERROR: texCoords_ is null", 1);
//        }
//    }
//    SelectObject(hDC, hbmOld);
//    SelectObject(hDC, hFontOld);
//    DeleteObject(hbmBitmap);
//    DeleteDC(hDC);
//}

//CGlFont::CGlFont(const wchar_t* Name, int Size, int Weight, BOOL bItalic, BOOL bUnderline, DWORD charset) {
//    // Sử dụng CW2A một cách an toàn
//    USES_CONVERSION;
//    const char* fontName = W2A(Name);
//
//    m_Font = CreateFontA(Size, 0, 0, 0, Weight, bItalic, bUnderline, FALSE,
//        VIETNAMESE_CHARSET, // Sử dụng charset được truyền vào
//        OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
//        ANTIALIASED_QUALITY, FF_DONTCARE | DEFAULT_PITCH, fontName);
//
//    if (!m_Font) {
//        pDrawMessage("Failed to create font", 1);
//    }
//
//    width_ = 128;
//    height_ = 128;
//
//    spacing_ = Size / 3;
//    fontSize_ = Size;
//
//    if (!m_Font) {
//        return;
//    }
//
//    HDC hDC = CreateCompatibleDC(NULL);
//    SetMapMode(hDC, MM_TEXT);
//
//    HFONT hFontOld = (HFONT)SelectObject(hDC, m_Font);
//
//    PAINT_RESULT p;
//    while (PAINT_MORE_DATA == (p = PaintAlphabet(hDC, true))) {
//        width_ *= 2;
//        height_ *= 2;
//    }
//
//    DWORD* pBitmapBits;
//    BITMAPINFO bmi;
//    ZeroMemory(&bmi.bmiHeader, sizeof(BITMAPINFOHEADER));
//    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//    bmi.bmiHeader.biWidth = (int)width_;
//    bmi.bmiHeader.biHeight = -(int)height_;
//    bmi.bmiHeader.biPlanes = 1;
//    bmi.bmiHeader.biCompression = BI_RGB;
//    bmi.bmiHeader.biBitCount = 32;
//
//    HBITMAP hbmBitmap = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS,
//        (void**)&pBitmapBits, NULL, 0);
//
//    HGDIOBJ hbmOld = SelectObject(hDC, hbmBitmap);
//
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkColor(hDC, RGB(0, 0, 0));
//    SetTextAlign(hDC, TA_TOP);
//
//    p = PaintAlphabet(hDC, false);
//    if (p == PAINT_SUCCESS) {
//        glGenTextures(1, &texture_);
//        BITMAP bitmap;
//        GetObject(hbmBitmap, sizeof(BITMAP), &bitmap);
//        glBindTexture(GL_TEXTURE_2D, texture_);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
//        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width_, height_, 0, GL_RGBA, GL_UNSIGNED_BYTE, bitmap.bmBits);
//        if (texture_ == 0) {
//            pDrawMessage("ERROR: Texture creation failed", 1);
//        }
//        if (texCoords_ == nullptr) {
//            pDrawMessage("ERROR: texCoords_ is null", 1);
//        }
//    }
//    SelectObject(hDC, hbmOld);
//    SelectObject(hDC, hFontOld);
//    DeleteObject(hbmBitmap);
//    DeleteDC(hDC);
//}

PAINT_RESULT CGlFont::PaintAlphabet(HDC hDC, bool bMeasureOnly) {
    SIZE size;
    TCHAR str[2] = TEXT("x");

    if (0 == GetTextExtentPoint32(hDC, str, 1, &size))
        return PAINT_FAIL;
    spacing_ = (int)ceil(size.cy * 0.3f);

    DWORD x = spacing_;
    DWORD y = 0;

    for (int i = 32; i < 255; i++) {
        str[0] = i;
        if (0 == GetTextExtentPoint32(hDC, str, 1, &size))
            return PAINT_FAIL;

        if ((DWORD)(x + size.cx + spacing_) > width_) {
            x = spacing_;
            y += size.cy + 1;
        }

        if (y + size.cy > height_)
            return PAINT_MORE_DATA;

        if (!bMeasureOnly) {
            if (0 == ExtTextOut(hDC, x + 0, y + 0, ETO_OPAQUE, NULL, str, 1, NULL))
                return PAINT_FAIL;

            texCoords_[i - 32][0] = ((FLOAT)(x)) / width_;
            texCoords_[i - 32][1] = ((FLOAT)(y)) / height_;
            texCoords_[i - 32][2] = ((FLOAT)(x + size.cx)) / width_;
            texCoords_[i - 32][3] = ((FLOAT)(y + size.cy)) / height_;
        }
        x += size.cx + (2 * spacing_);
    }

    return PAINT_SUCCESS;
}

float CGlFont::RenderChar(BYTE ch, float x, float y) const {
    if (ch < 32 || ch >= 127) {
        return 0.0f;
    }

    if (texCoords_ == nullptr || width_ <= 0 || height_ <= 0) {
        return 0.0f;
    }

    float tx1, ty1, tx2, ty2;
    __try {
        tx1 = texCoords_[ch - 32][0];
        ty1 = texCoords_[ch - 32][1];
        tx2 = texCoords_[ch - 32][2];
        ty2 = texCoords_[ch - 32][3];
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        return 0.0f;
    }

    float w = (tx2 - tx1) * width_;
    float h = (ty2 - ty1) * height_;

    glTexCoord2f(tx1, ty2);
    glVertex2f(x, y);

    glTexCoord2f(tx2, ty2);
    glVertex2f(x + w, y);

    glTexCoord2f(tx2, ty1);
    glVertex2f(x + w, y + h);

    glTexCoord2f(tx1, ty1);
    glVertex2f(x, y + h);

    return w;
}

//CGlFont::~CGlFont() {
//    glDeleteTextures(1, &texture_);
//}

template<typename T>
std::string to_string(const T& value) {
    std::ostringstream oss;
    oss << value;
    return oss.str();
}

bool SafeGetWindowSize_2(int(&WindowSize)[2]) {
    if ((DWORD)&gInterface <= 0x10000 || IsBadReadPtr(&gInterface, sizeof(gInterface)))
        return false;

    __try {
        gInterface.muGetWindowSize(WindowSize);
        return true;
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        WindowSize[0] = 640;
        WindowSize[1] = 480;
        return false;
    }
}

void CGlFont::Print(int xs, int ys, TCHAR* text) {
    if (!this || !IsValid()) {
        pDrawMessage("ERROR: Font object is invalid", 1);
        return;
    }

    if (!text || IsBadReadPtr(text, sizeof(TCHAR))) {
        pDrawMessage("ERROR: Invalid text pointer", 1);
        return;
    }

    if (strlen(text) == 0) {
        pDrawMessage("WARNING: Empty text string", 1);
        return;
    }

    char debugMsg[256];
    debugMsg[0] = '\0';
    strncpy_s(debugMsg, text, _TRUNCATE);
    pDrawMessage(("Rendering text: " + std::string(debugMsg)).c_str(), 1);

    int WindowSize[2] = { 800, 600 };
    SafeGetWindowSize(WindowSize);

    float x = static_cast<float>(xs);
    float y = static_cast<float>(ys);

    GLboolean blendEnabled = glIsEnabled(GL_BLEND);
    GLint blendSrc, blendDst;
    glGetIntegerv(GL_BLEND_SRC, &blendSrc);
    glGetIntegerv(GL_BLEND_DST, &blendDst);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture_);

    glBegin(GL_QUADS);
    for (const TCHAR* ptr = text; *ptr; ++ptr) {
        if (*ptr == ' ') {
            x += spacing_;
        }
        else if (*ptr == '\n') {
            y += fontSize_;
            x = static_cast<float>(xs);
        }
        else {
            x += RenderChar(*ptr, x, y);
        }
    }
    glEnd();

    if (!blendEnabled) glDisable(GL_BLEND);
    glBlendFunc(blendSrc, blendDst);
    glDisable(GL_TEXTURE_2D);
}

void CGlFont::PrintNewui(int xs, int ys, TCHAR* text) {
    int WindowSize[2];
    gInterface.muGetWindowSize(WindowSize);
    float x = (float)xs;
    float y = (float)WindowSize[1] - (float)ys;
    y -= fontSize_;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_COLOR, GL_ONE);
    glBindTexture(GL_TEXTURE_2D, texture_);
    glBegin(GL_QUADS);

    for (const TCHAR* ptr = text; *ptr; ++ptr) {
        if (*ptr == ' ') {
            x += spacing_;
        }
        else if (*ptr == '\n') {
            y += fontSize_;
            x = (float)xs * (float)WindowSize[0] / 640.0f;
        }
        else if ((*ptr - 32) < 0 || (*ptr - 32) >= 128 - 32) {
            x += RenderChar(*ptr, x, y);
        }
        else {
            x += RenderChar(*ptr, x, y);
        }
    }
    glEnd();
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_BLEND);
}

void CGlFont::Draw(int x, int y, TCHAR* text) {
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    Print(x, y, text);
}

void CGlFont::DrawNewui(int x, int y, TCHAR* text) {
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    PrintNewui(x, y, text);
}

void CGlFont::DrawColor(int x, int y, COLORREF color, TCHAR* text) {
    float r = (float)GetRValue(color);
    float g = (float)GetGValue(color);
    float b = (float)GetBValue(color);
    glColor4f(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
    Print(x, y, text);
}
//tue add 

//----------------------------------


void CGlFont::DrawNewuiColor(int x, int y, COLORREF color, TCHAR* text) {
    float r = (float)GetRValue(color);
    float g = (float)GetGValue(color);
    float b = (float)GetBValue(color);
    glColor4f(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
    PrintNewui(x, y, text);
}

void CGlFont::DrawFormat(int x, int y, TCHAR* format, ...) {
    TCHAR TextBuff[1024] = { 0 };
    va_list va;
    va_start(va, format);
    tvsprintf(TextBuff, format, va);
    va_end(va);
    Draw(x, y, TextBuff);
}

void CGlFont::DrawNewuiFormat(int x, int y, TCHAR* format, ...) {
    TCHAR TextBuff[1024] = { 0 };
    va_list va;
    va_start(va, format);
    tvsprintf(TextBuff, format, va);
    va_end(va);
    DrawNewui(x, y, TextBuff);
}

void CGlFont::DrawColorFormat(int x, int y, COLORREF color, TCHAR* format, ...) {
    TCHAR TextBuff[1024] = { 0 };
    va_list va;
    va_start(va, format);
    tvsprintf(TextBuff, format, va);
    va_end(va);
    DrawColor(x, y, color, TextBuff);
}

void CGlFont::DrawNewuiColorFormat(int x, int y, COLORREF color, TCHAR* format, ...) {
    TCHAR TextBuff[1024] = { 0 };
    va_list va;
    va_start(va, format);
    tvsprintf(TextBuff, format, va);
    va_end(va);
    DrawNewuiColor(x, y, color, TextBuff);
}

void CGlFont::GetTextSize(TCHAR* text, SIZE& tsize) {
    tsize.cx = 0;
    tsize.cy = 0;

    if (!IsValid() || !text || IsBadReadPtr(text, sizeof(TCHAR))) {
        return;
    }

    int WindowSize[2] = { 640, 480 };
    SafeGetWindowSize(WindowSize);

    float totalWidth = 0.0f;
    float maxHeight = 0.0f;

    for (const TCHAR* ptr = text; *ptr; ++ptr) {
        __try {
            if (*ptr == ' ') {
                totalWidth += spacing_;
            }
            else if (*ptr == '\n') {
                break;
            }
            else if ((*ptr - 32) >= 0 && (*ptr - 32) < (128 - 32)) {
                int ch = *ptr;
                if (ch >= 32 && ch < 127) {
                    float tx1 = texCoords_[ch - 32][0];
                    float ty1 = texCoords_[ch - 32][1];
                    float tx2 = texCoords_[ch - 32][2];
                    float ty2 = texCoords_[ch - 32][3];

                    float charWidth = (tx2 - tx1) * width_;
                    float charHeight = (ty2 - ty1) * height_;

                    totalWidth += charWidth;
                    if (maxHeight < charHeight) {
                        maxHeight = charHeight;
                    }
                }
            }
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            continue;
        }
    }

    float scaleX = (WindowSize[0] > 0) ? (640.0f / WindowSize[0]) : 1.0f;
    float scaleY = (WindowSize[1] > 0) ? (480.0f / WindowSize[1]) : 1.0f;

    tsize.cx = static_cast<LONG>(totalWidth * scaleX);
    tsize.cy = static_cast<LONG>(maxHeight * scaleY);
}

int CGlFont::GetTextWidth(TCHAR* text) {
    if (!this || !text || IsBadReadPtr(text, sizeof(TCHAR))) {
        return 0;
    }

    int WindowSize[2] = { 800, 600 };
    if ((DWORD)&gInterface > 0x10000 && !IsBadReadPtr(&gInterface, sizeof(gInterface))) {
        __try {
            gInterface.muGetWindowSize(WindowSize);
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            WindowSize[0] = 800;
            WindowSize[1] = 600;
        }
    }

    float size = 0.0f;
    for (const TCHAR* ptr = text; *ptr; ++ptr) {
        __try {
            if (*ptr == ' ') {
                size += spacing_;
            }
            else if ((*ptr - 32) >= 0 && (*ptr - 32) < (128 - 32)) {
                int ch = *ptr;
                float tx1 = texCoords_[ch - 32][0];
                float tx2 = texCoords_[ch - 32][2];
                size += (tx2 - tx1) * width_;
            }
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            continue;
        }
    }

    return (int)(size * 640.0f / WindowSize[0]);
}

void CGlFont::GetNewuiTextSize(TCHAR* text, SIZE& tsize) {
    float size = 0.0f;
    float maxH = 0.0f;
    for (const TCHAR* ptr = text; *ptr; ++ptr) {
        if (*ptr == ' ') {
            size += spacing_;
        }
        else if (*ptr == '\n') {
            break;
        }
        else if ((*ptr - 32) < 0 || (*ptr - 32) >= 128 - 32) {
        }
        else {
            int ch = *ptr;
            float tx1 = texCoords_[ch - 32][0];
            float ty1 = texCoords_[ch - 32][1];
            float tx2 = texCoords_[ch - 32][2];
            float ty2 = texCoords_[ch - 32][3];

            float w = (tx2 - tx1) * width_;
            float h = (ty2 - ty1) * height_;
            size += w;
            if (maxH < h)
                maxH = h;
        }
    }
    tsize.cx = size;
    tsize.cy = maxH;
}

int CGlFont::GetNewuiTextWidth(TCHAR* text) {
    float size = 0.0f;
    for (const TCHAR* ptr = text; *ptr; ++ptr) {
        if (*ptr == ' ') {
            size += spacing_;
        }
        else if (*ptr == '\n') {
            break;
        }
        else if ((*ptr - 32) < 0 || (*ptr - 32) >= 128 - 32) {
        }
        else {
            int ch = *ptr;
            float tx1 = texCoords_[ch - 32][0];
            float ty1 = texCoords_[ch - 32][1];
            float tx2 = texCoords_[ch - 32][2];
            float ty2 = texCoords_[ch - 32][3];

            float w = (tx2 - tx1) * width_;
            float h = (ty2 - ty1) * height_;
            size += w;
        }
    }
    return size;
}
//tue add funct
// Thêm các hàm xử lý Unicode
int CGlFont::GetTextWidthW(const wchar_t* text) {
    if (!this || !text || IsBadReadPtr(text, sizeof(wchar_t))) {
        return 0;
    }

    int WindowSize[2] = { 800, 600 };
    if ((DWORD)&gInterface > 0x10000 && !IsBadReadPtr(&gInterface, sizeof(gInterface))) {
        __try {
            gInterface.muGetWindowSize(WindowSize);
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            WindowSize[0] = 800;
            WindowSize[1] = 600;
        }
    }

    HDC hDC = CreateCompatibleDC(NULL);
    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);

    SIZE size = { 0 };
    GetTextExtentPoint32W(hDC, text, wcslen(text), &size);

    SelectObject(hDC, hOldFont);
    DeleteDC(hDC);

    return (int)(size.cx * 640.0f / WindowSize[0]);
}

// Thêm hàm hỗ trợ Unicode
//void CGlFont::DrawColorW(int x, int y, COLORREF color, const wchar_t* text)
//{
//    if (!text || !IsValid()) return;
//
//    // Tạo bitmap tạm
//    HDC hDC = CreateCompatibleDC(NULL);
//    HBITMAP hBmp = CreateCompatibleBitmap(hDC, 1024, 1024);
//    SelectObject(hDC, hBmp);
//    SelectObject(hDC, m_Font);
//
//    // Vẽ text vào bitmap
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkColor(hDC, RGB(0, 0, 0));
//    TextOutW(hDC, 0, 0, text, wcslen(text));
//
//    // Lấy dữ liệu bitmap
//    BITMAP bmp;
//    GetObject(hBmp, sizeof(BITMAP), &bmp);
//
//    // Tạo texture từ bitmap
//    GLuint texture;
//    glGenTextures(1, &texture);
//    glBindTexture(GL_TEXTURE_2D, texture);
//    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, bmp.bmWidth, bmp.bmHeight, 0,
//        GL_BGRA_EXT, GL_UNSIGNED_BYTE, bmp.bmBits);
//
//    // Vẽ texture
//    glEnable(GL_TEXTURE_2D);
//    glEnable(GL_BLEND);
//    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//    float r = GetRValue(color) / 255.0f;
//    float g = GetGValue(color) / 255.0f;
//    float b = GetBValue(color) / 255.0f;
//    glColor4f(r, g, b, 1.0f);
//
//    glBegin(GL_QUADS);
//    glTexCoord2f(0, 1); glVertex2i(x, y);
//    glTexCoord2f(1, 1); glVertex2i(x + bmp.bmWidth, y);
//    glTexCoord2f(1, 0); glVertex2i(x + bmp.bmWidth, y + bmp.bmHeight);
//    glTexCoord2f(0, 0); glVertex2i(x, y + bmp.bmHeight);
//    glEnd();
//
//    // Dọn dẹp
//    glDisable(GL_BLEND);
//    glDisable(GL_TEXTURE_2D);
//    glDeleteTextures(1, &texture);
//    DeleteObject(hBmp);
//    DeleteDC(hDC);
//}
////==========================================================
// OK 1
//void CGlFont::DrawUnicode(int x, int y, COLORREF color, const wchar_t* text)
//{
//    // Kiểm tra nghiêm ngặt hơn
//    if (!text || !*text || !IsValid()) {
//        return;
//    }
//
//    HDC hDC = NULL;
//    HBITMAP hBitmap = NULL;
//    HFONT hOldFont = NULL;
//    HBITMAP hOldBmp = NULL;
//    GLuint texture = 0;
//
//    __try {
//        // Tạo DC tạm
//        hDC = CreateCompatibleDC(NULL);
//        if (!hDC) return;
//
//        SetMapMode(hDC, MM_TEXT);
//
//        // Tạo bitmap
//        BITMAPINFO bmi = { 0 };
//        bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//        bmi.bmiHeader.biWidth = 1024;
//        bmi.bmiHeader.biHeight = -1024;
//        bmi.bmiHeader.biPlanes = 1;
//        bmi.bmiHeader.biBitCount = 32;
//        bmi.bmiHeader.biCompression = BI_RGB;
//
//        void* pBits = NULL;
//        hBitmap = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
//        if (!hBitmap) return;
//
//        hOldBmp = (HBITMAP)SelectObject(hDC, hBitmap);
//        hOldFont = (HFONT)SelectObject(hDC, m_Font);
//
//        // Vẽ text
//        SetTextColor(hDC, RGB(255, 255, 255));
//        SetBkColor(hDC, RGB(0, 0, 0));
//        SetTextAlign(hDC, TA_TOP);
//        TextOutW(hDC, 0, 0, text, wcslen(text));
//
//        // Tạo texture
//        glGenTextures(1, &texture);
//        glBindTexture(GL_TEXTURE_2D, texture);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1024, 1024, 0,
//            GL_BGRA_EXT, GL_UNSIGNED_BYTE, pBits);
//
//        // Vẽ
//        glEnable(GL_TEXTURE_2D);
//        glEnable(GL_BLEND);
//        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//        float r = GetRValue(color) / 255.0f;
//        float g = GetGValue(color) / 255.0f;
//        float b = GetBValue(color) / 255.0f;
//        glColor4f(r, g, b, 1.0f);
//
//        // Tính kích thước
//        SIZE size = { 0 };
//        GetTextExtentPoint32W(hDC, text, wcslen(text), &size);
//
//        glBegin(GL_QUADS);
//        glTexCoord2f(0, 1); glVertex2i(x, y);
//        glTexCoord2f(1, 1); glVertex2i(x + size.cx, y);
//        glTexCoord2f(1, 0); glVertex2i(x + size.cx, y + size.cy);
//        glTexCoord2f(0, 0); glVertex2i(x, y + size.cy);
//        glEnd();
//    }
//    __finally {
//        // Dọn dẹp
//        if (texture) {
//            glDeleteTextures(1, &texture);
//        }
//        if (hDC) {
//            if (hOldBmp) SelectObject(hDC, hOldBmp);
//            if (hOldFont) SelectObject(hDC, hOldFont);
//            DeleteDC(hDC);
//        }
//        if (hBitmap) {
//            DeleteObject(hBitmap);
//        }
//    }
//}
//ok2
//void CGlFont::DrawUnicode(int x, int y, COLORREF color, const wchar_t* text)
//{
//    // Debug: Log tham số đầu vào
//    char debugMsg[256];
//    sprintf(debugMsg, "DrawUnicode called: x=%d, y=%d, text=%ls", x, y, text);
//    pDrawMessage(debugMsg, 1);
//
//    if (!IsValid()) {
//        pDrawMessage("DrawUnicode: Font is invalid", 1);
//        return;
//    }
//
//    if (!text || !*text) {
//        pDrawMessage("DrawUnicode: Null or empty text", 1);
//        return;
//    }
//
//    HDC hDC = CreateCompatibleDC(NULL);
//    if (!hDC) {
//        pDrawMessage("DrawUnicode: Failed to create DC", 1);
//        return;
//    }
//
//    // Đo kích thước text thực tế
//    SIZE textSize;
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//    if (!GetTextExtentPoint32W(hDC, text, wcslen(text), &textSize)) {
//        pDrawMessage("DrawUnicode: Failed to get text size", 1);
//        DeleteDC(hDC);
//        return;
//    }
//
//    // Debug: Log kích thước text
//    sprintf(debugMsg, "Text size: %dx%d", textSize.cx, textSize.cy);
//    pDrawMessage(debugMsg, 1);
//
//    // Tạo bitmap vừa đủ
//    BITMAPINFO bmi = { 0 };
//    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//    bmi.bmiHeader.biWidth = textSize.cx;
//    bmi.bmiHeader.biHeight = -textSize.cy;
//    bmi.bmiHeader.biPlanes = 1;
//    bmi.bmiHeader.biBitCount = 32;
//    bmi.bmiHeader.biCompression = BI_RGB;
//
//    void* pBits = nullptr;
//    HBITMAP hBitmap = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
//    if (!hBitmap) {
//        pDrawMessage("DrawUnicode: Failed to create DIB", 1);
//        SelectObject(hDC, hOldFont);
//        DeleteDC(hDC);
//        return;
//    }
//
//    // Vẽ text vào bitmap
//    HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBitmap);
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkColor(hDC, RGB(0, 0, 0));
//    SetTextAlign(hDC, TA_TOP);
//
//    if (!TextOutW(hDC, 0, 0, text, wcslen(text))) {
//        DWORD err = GetLastError();
//        sprintf(debugMsg, "TextOutW failed, error: %lu", err);
//        pDrawMessage(debugMsg, 1);
//    }
//
//    // Tạo và bind texture
//    GLuint texture;
//    glGenTextures(1, &texture);
//    glBindTexture(GL_TEXTURE_2D, texture);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//
//    // Debug OpenGL state
//    GLenum glErr = glGetError();
//    if (glErr != GL_NO_ERROR) {
//        sprintf(debugMsg, "OpenGL error before texImage: 0x%X", glErr);
//        pDrawMessage(debugMsg, 1);
//    }
//
//    //// Sử dụng GL_BGR thay vì GL_BGRA_EXT để tương thích hơn
//    //glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, textSize.cx, textSize.cy,
//    //    0, GL_BGR, GL_UNSIGNED_BYTE, pBits);
//    //// Thay dòng:
//    //glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, textSize.cx, textSize.cy,
//    //    0, GL_BGR, GL_UNSIGNED_BYTE, pBits);
//
//    // Thành:
//    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, textSize.cx, textSize.cy,
//        0, GL_BGRA_EXT, GL_UNSIGNED_BYTE, pBits);
//
//    glErr = glGetError();
//    if (glErr != GL_NO_ERROR) {
//        sprintf(debugMsg, "OpenGL error after texImage: 0x%X", glErr);
//        pDrawMessage(debugMsg, 1);
//    }
//
//    // Vẽ quad
//    glEnable(GL_TEXTURE_2D);
//    glEnable(GL_BLEND);
//    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//    float r = GetRValue(color) / 255.0f;
//    float g = GetGValue(color) / 255.0f;
//    float b = GetBValue(color) / 255.0f;
//    glColor4f(r, g, b, 1.0f);
//
//    glBegin(GL_QUADS);
//    glTexCoord2f(0, 0); glVertex2i(x, y);
//    glTexCoord2f(1, 0); glVertex2i(x + textSize.cx, y);
//    glTexCoord2f(1, 1); glVertex2i(x + textSize.cx, y + textSize.cy);
//    glTexCoord2f(0, 1); glVertex2i(x, y + textSize.cy);
//    glEnd();
//
//    // Dọn dẹp
//    glDeleteTextures(1, &texture);
//    SelectObject(hDC, hOldBmp);
//    SelectObject(hDC, hOldFont);
//    DeleteObject(hBitmap);
//    DeleteDC(hDC);
//}
//void CGlFont::DrawUnicode(int x, int y, COLORREF color, const wchar_t* text)
//{
//    pDrawMessage(">> Entering DrawUnicode", 1);
//
//    // 1. Kiểm tra điều kiện cơ bản
//    if (!IsValid()) {
//        pDrawMessage("!! Invalid font state", 1);
//        return;
//    }
//
//    if (!text || !*text) {
//        pDrawMessage("!! Null or empty text", 1);
//        return;
//    }
//
//    // 2. Tạo DC và bitmap
//    HDC hDC = CreateCompatibleDC(NULL);
//    if (!hDC) {
//        pDrawMessage("!! Failed to create DC", 1);
//        return;
//    }
//
//    // 3. Chọn font vào DC
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//
//    // 4. Tính kích thước text
//    SIZE textSize;
//    if (!GetTextExtentPoint32W(hDC, text, wcslen(text), &textSize)) {
//        pDrawMessage("!! Failed to get text size", 1);
//        SelectObject(hDC, hOldFont);
//        DeleteDC(hDC);
//        return;
//    }
//
//    char debugMsg[256];
//    sprintf(debugMsg, "Text size: %dx%d", textSize.cx, textSize.cy);
//    pDrawMessage(debugMsg, 1);
//
//    // 5. Tạo DIB section
//    BITMAPINFO bmi = { 0 };
//    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//    bmi.bmiHeader.biWidth = textSize.cx;
//    bmi.bmiHeader.biHeight = -textSize.cy;
//    bmi.bmiHeader.biPlanes = 1;
//    bmi.bmiHeader.biBitCount = 32;
//    bmi.bmiHeader.biCompression = BI_RGB;
//
//    void* pBits = nullptr;
//    HBITMAP hBitmap = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
//    if (!hBitmap) {
//        pDrawMessage("!! Failed to create DIB", 1);
//        SelectObject(hDC, hOldFont);
//        DeleteDC(hDC);
//        return;
//    }
//
//    // 6. Vẽ text
//    HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBitmap);
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkColor(hDC, RGB(0, 0, 0));
//    SetTextAlign(hDC, TA_TOP);
//
//    if (!TextOutW(hDC, 0, 0, text, wcslen(text))) {
//        DWORD err = GetLastError();
//        sprintf(debugMsg, "!! TextOutW failed (Error: %lu)", err);
//        pDrawMessage(debugMsg, 1);
//    }
//    else {
//        pDrawMessage("TextOutW succeeded", 1);
//    }
//
//    // 7. Kiểm tra OpenGL
//    GLenum err = glGetError();
//    if (err != GL_NO_ERROR) {
//        sprintf(debugMsg, "!! OpenGL error before drawing: 0x%X", err);
//        pDrawMessage(debugMsg, 1);
//    }
//
//    // 8. Tạo texture
//    GLuint texture;
//    glGenTextures(1, &texture);
//    glBindTexture(GL_TEXTURE_2D, texture);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//
//    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
//        textSize.cx, textSize.cy, 0,
//        GL_BGRA_EXT, GL_UNSIGNED_BYTE, pBits);
//
//    err = glGetError();
//    if (err != GL_NO_ERROR) {
//        sprintf(debugMsg, "!! OpenGL texture error: 0x%X", err);
//        pDrawMessage(debugMsg, 1);
//    }
//
//    // 9. Vẽ
//    glEnable(GL_TEXTURE_2D);
//    glEnable(GL_BLEND);
//    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//    float r = GetRValue(color) / 255.0f;
//    float g = GetGValue(color) / 255.0f;
//    float b = GetBValue(color) / 255.0f;
//    glColor4f(r, g, b, 1.0f);
//
//    glBegin(GL_QUADS);
//    glTexCoord2f(0, 0); glVertex2i(x, y);
//    glTexCoord2f(1, 0); glVertex2i(x + textSize.cx, y);
//    glTexCoord2f(1, 1); glVertex2i(x + textSize.cx, y + textSize.cy);
//    glTexCoord2f(0, 1); glVertex2i(x, y + textSize.cy);
//    glEnd();
//
//    pDrawMessage("GL drawing commands executed", 1);
//
//    // 10. Dọn dẹp
//    glDeleteTextures(1, &texture);
//    SelectObject(hDC, hOldBmp);
//    SelectObject(hDC, hOldFont);
//    DeleteObject(hBitmap);
//    DeleteDC(hDC);
//
//    pDrawMessage("<< Leaving DrawUnicode", 1);
//}
//ok 3
//void CGlFont::DrawUnicode(int x, int y, COLORREF color, const wchar_t* text)
//{
//
//    if (!IsValid() || !text || !*text) return;
//
//    HDC hDC = CreateCompatibleDC(NULL);
//    if (!hDC) return;
//
//    // 1. Chọn font và đo kích thước
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//    SIZE textSize;
//    if (!GetTextExtentPoint32W(hDC, text, wcslen(text), &textSize)) {
//        SelectObject(hDC, hOldFont);
//        DeleteDC(hDC);
//        return;
//    }
//
//    char debugMsg[256];
//    sprintf(debugMsg, "Drawing at %d,%d Size %dx%d", x, y, textSize.cx, textSize.cy);
//    pDrawMessage(debugMsg, 1);
//
//    GLenum err = glGetError();
//    if (err != GL_NO_ERROR) {
//        sprintf(debugMsg, "OpenGL error: 0x%X", err);
//        pDrawMessage(debugMsg, 1);
//    }
//
//    // 2. Tạo bitmap vừa đủ kích thước
//    BITMAPINFO bmi = { 0 };
//    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//    bmi.bmiHeader.biWidth = textSize.cx;
//    bmi.bmiHeader.biHeight = -textSize.cy;
//    bmi.bmiHeader.biPlanes = 1;
//    bmi.bmiHeader.biBitCount = 32;
//    bmi.bmiHeader.biCompression = BI_RGB;
//
//    void* pBits = nullptr;
//    HBITMAP hBitmap = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
//    if (!hBitmap) {
//        SelectObject(hDC, hOldFont);
//        DeleteDC(hDC);
//        return;
//    }
//
//    // 3. Vẽ text vào bitmap
//    HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBitmap);
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkColor(hDC, RGB(0, 0, 0));
//    SetTextAlign(hDC, TA_TOP);
//    TextOutW(hDC, 0, 0, text, wcslen(text));
//
//    // 4. Tạo texture từ bitmap
//    GLuint texture;
//    glGenTextures(1, &texture);
//    glBindTexture(GL_TEXTURE_2D, texture);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//
//    // Sửa đổi quan trọng: Dùng GL_RGBA và chuyển đổi dữ liệu
//    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
//        textSize.cx, textSize.cy, 0,
//        GL_BGRA_EXT, GL_UNSIGNED_BYTE, pBits);
//
//    // 5. Vẽ quad
//    glEnable(GL_TEXTURE_2D);
//    glEnable(GL_BLEND);
//    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//    float r = GetRValue(color) / 255.0f;
//    float g = GetGValue(color) / 255.0f;
//    float b = GetBValue(color) / 255.0f;
//    glColor4f(r, g, b, 1.0f);
//
//    glBegin(GL_QUADS);
//    glTexCoord2f(0, 0); glVertex2i(x, y);
//    glTexCoord2f(1, 0); glVertex2i(x + textSize.cx, y);
//    glTexCoord2f(1, 1); glVertex2i(x + textSize.cx, y + textSize.cy);
//    glTexCoord2f(0, 1); glVertex2i(x, y + textSize.cy);
//    glEnd();
//
//    // 6. Dọn dẹp
//    glDeleteTextures(1, &texture);
//    SelectObject(hDC, hOldBmp);
//    SelectObject(hDC, hOldFont);
//    DeleteObject(hBitmap);
//    DeleteDC(hDC);
//    
//}
//ok 4
void CGlFont::DrawUnicode(int x, int y, COLORREF color, const wchar_t* text) {
    if (!text || !m_Font) return;

    // 1. Tạo DC tạm
    HDC hDC = CreateCompatibleDC(NULL);
    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);

    // 2. Tính kích thước text
    SIZE size;
    GetTextExtentPoint32W(hDC, text, wcslen(text), &size);

    // 3. Tạo bitmap 32-bit
    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = size.cx;
    bmi.bmiHeader.biHeight = -size.cy; // Top-down
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;

    void* pBits;
    HBITMAP hBmp = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
    HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBmp);

    // 4. Vẽ text vào bitmap (màu trắng trên nền đen)
    SetTextColor(hDC, RGB(255, 255, 255));
    SetBkColor(hDC, RGB(0, 0, 0));
    TextOutW(hDC, 0, 0, text, wcslen(text));

    // 5. Tạo texture OpenGL
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size.cx, size.cy, 0,
        GL_BGRA_EXT, GL_UNSIGNED_BYTE, pBits);

    // 6. Vẽ quad
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor3ub(GetRValue(color), GetGValue(color), GetBValue(color));

    glBegin(GL_QUADS);
    glTexCoord2f(0, 1); glVertex2i(x, y);
    glTexCoord2f(1, 1); glVertex2i(x + size.cx, y);
    glTexCoord2f(1, 0); glVertex2i(x + size.cx, y + size.cy);
    glTexCoord2f(0, 0); glVertex2i(x, y + size.cy);
    glEnd();

    // 7. Dọn dẹp
    SelectObject(hDC, hOldBmp);
    SelectObject(hDC, hOldFont);
    DeleteObject(hBmp);
    DeleteDC(hDC);
}
//add
// Hàm ANSI
//void CGlFont::DrawColorA(int x, int y, COLORREF color, const char* text) {
//    float r = GetRValue(color) / 255.0f;
//    float g = GetGValue(color) / 255.0f;
//    float b = GetBValue(color) / 255.0f;
//    glColor4f(r, g, b, 1.0f);
//    Print(x, y, (char*)text); // Giả sử có hàm Print ANSI
//}

//void CGlFont::DrawColorA(int x, int y, COLORREF color, const char* text)
//{
//    if (!text || !IsValid()) return;
//
//    glEnable(GL_TEXTURE_2D);
//    glBindTexture(GL_TEXTURE_2D, texture_);
//
//    glEnable(GL_BLEND);
//    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//    glColor3ub(GetRValue(color), GetGValue(color), GetBValue(color));
//
//    glBegin(GL_QUADS);
//    glTexCoord2f(0, 0); glVertex2i(x, y);
//    glTexCoord2f(1, 0); glVertex2i(x + strlen(text) * 8, y);  // Ước lượng width
//    glTexCoord2f(1, 1); glVertex2i(x + strlen(text) * 8, y + 15);
//    glTexCoord2f(0, 1); glVertex2i(x, y + 15);
//    glEnd();
//
//    glDisable(GL_TEXTURE_2D);
//}
//void CGlFont::DrawColorA(int x, int y, COLORREF color, const char* text)
//{
//    if (!text || !m_Font) return;
//
//    HDC hDC = wglGetCurrentDC();
//    if (!hDC) return;
//
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//    SetTextColor(hDC, color);
//    SetBkMode(hDC, TRANSPARENT);
//    TextOutA(hDC, x, y, text, strlen(text));
//    SelectObject(hDC, hOldFont);
//}

//void CGlFont::DrawColorA(int x, int y, COLORREF color, const char* text) {
//    if (!text || !m_Font || !wglGetCurrentContext()) return;
//
//    // 1. Tạo bitmap tạm chứa text
//    HDC hDC = CreateCompatibleDC(NULL);
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//
//    // 2. Đo kích thước text
//    SIZE size;
//    GetTextExtentPoint32A(hDC, text, strlen(text), &size);
//
//    // 3. Tạo DIB section để lưu dữ liệu pixel
//    BITMAPINFO bmi = { 0 };
//    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//    bmi.bmiHeader.biWidth = size.cx;
//    bmi.bmiHeader.biHeight = -size.cy; // Top-down
//    bmi.bmiHeader.biPlanes = 1;
//    bmi.bmiHeader.biBitCount = 32; // RGBA
//
//    void* pBits;
//    HBITMAP hBmp = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
//    HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBmp);
//
//    // 4. Vẽ text vào bitmap
//    SetTextColor(hDC, RGB(255, 255, 255)); // Màu trắng (dùng alpha để blend)
//    SetBkColor(hDC, RGB(0, 0, 0));
//    TextOutA(hDC, 0, 0, text, strlen(text));
//
//    // 5. Tạo texture OpenGL từ dữ liệu bitmap
//    glEnable(GL_TEXTURE_2D);
//    glBindTexture(GL_TEXTURE_2D, texture_);
//    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size.cx, size.cy, 0,
//        GL_BGRA_EXT, GL_UNSIGNED_BYTE, pBits);
//
//    // 6. Vẽ quad với texture
//    glEnable(GL_BLEND);
//    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//    glColor3ub(GetRValue(color), GetGValue(color), GetBValue(color));
//
//    glBegin(GL_QUADS);
//    glTexCoord2f(0, 0); glVertex2i(x, y);
//    glTexCoord2f(1, 0); glVertex2i(x + size.cx, y);
//    glTexCoord2f(1, 1); glVertex2i(x + size.cx, y + size.cy);
//    glTexCoord2f(0, 1); glVertex2i(x, y + size.cy);
//    glEnd();
//
//    // 7. Dọn dẹp
//    SelectObject(hDC, hOldBmp);
//    SelectObject(hDC, hOldFont);
//    DeleteObject(hBmp);
//    DeleteDC(hDC);
//}
//void CGlFont::DrawColorA(int x, int y, COLORREF color, const char* text) {
//    if (!text || !m_Font || !wglGetCurrentContext()) return;
//
//    // 1. Tạo DC và bitmap tạm
//    HDC hDC = CreateCompatibleDC(NULL);
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//
//    // 2. Đo kích thước text
//    SIZE size;
//    GetTextExtentPoint32A(hDC, text, strlen(text), &size);
//    if (size.cx <= 0 || size.cy <= 0) {
//        SelectObject(hDC, hOldFont);
//        DeleteDC(hDC);
//        return;
//    }
//
//    // 3. Tạo DIB section 32-bit (BGRA)
//    BITMAPINFO bmi = { 0 };
//    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//    bmi.bmiHeader.biWidth = size.cx;
//    bmi.bmiHeader.biHeight = -size.cy; // Top-down
//    bmi.bmiHeader.biPlanes = 1;
//    bmi.bmiHeader.biBitCount = 32;
//
//    void* pBits;
//    HBITMAP hBmp = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
//    HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBmp);
//
//    // 4. Vẽ text lên bitmap (màu trắng trên nền đen)
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkColor(hDC, RGB(0, 0, 0));
//    SetBkMode(hDC, OPAQUE);
//    TextOutA(hDC, 0, 0, text, strlen(text));
//    // Sau dòng TextOutA(...)
//    FILE* fp = fopen("debug_text.raw", "wb");
//    fwrite(pBits, size.cx * size.cy * 4, 1, fp); // Lưu dữ liệu pixel
//    fclose(fp);
//
//    // 5. Chuyển dữ liệu bitmap sang OpenGL texture
//    glBindTexture(GL_TEXTURE_2D, texture_);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size.cx, size.cy, 0,
//        GL_BGRA_EXT, GL_UNSIGNED_BYTE, pBits);
//
//    // 6. Vẽ quad với texture
//    glEnable(GL_TEXTURE_2D);
//    glEnable(GL_BLEND);
//    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//    glColor3ub(GetRValue(color), GetGValue(color), GetBValue(color));
//
//    glBegin(GL_QUADS);
//    glTexCoord2f(0, 1); glVertex2i(x, y);                // Bottom-left
//    glTexCoord2f(1, 1); glVertex2i(x + size.cx, y);       // Bottom-right
//    glTexCoord2f(1, 0); glVertex2i(x + size.cx, y + size.cy); // Top-right
//    glTexCoord2f(0, 0); glVertex2i(x, y + size.cy);       // Top-left
//    glEnd();
//
//    // 7. Dọn dẹp
//    SelectObject(hDC, hOldBmp);
//    SelectObject(hDC, hOldFont);
//    DeleteObject(hBmp);
//    DeleteDC(hDC);
//}

//void CGlFont::DrawColorA_OK(int x, int y, COLORREF color, const char* text) {
//    if (!text || !m_Font || !wglGetCurrentContext()) return;
//
//    // 1. Thiết lập GDI để vẽ text
//    HDC hDC = wglGetCurrentDC();
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkMode(hDC, TRANSPARENT);
//
//    // 2. Vẽ trực tiếp lên buffer OpenGL bằng glBitmap
//    glColor3ub(GetRValue(color), GetGValue(color), GetBValue(color));
//    glRasterPos2i(x, y + 15); // Offset y để căn chỉnh
//
//    // Sử dụng wglUseFontBitmaps để tạo bitmap font
//    if (!wglUseFontBitmaps(hDC, 0, 255, 1000)) {
//        pDrawMessage("wglUseFontBitmaps failed!", 1);
//    }
//    glListBase(1000); // Base display list ID
//    glCallLists(strlen(text), GL_UNSIGNED_BYTE, text);
//
//    // 3. Dọn dẹp
//    SelectObject(hDC, hOldFont);
//
//    if (SelectObject(hDC, m_Font) == NULL) {
//        pDrawMessage("Failed to select font into DC!", 1);
//    }
//}
//1. Tối ưu hàm DrawColorA() (đã hoạt động)
void CGlFont::DrawColorA(int x, int y, COLORREF color, const char* text) {
    if (!text || !m_Font || !wglGetCurrentContext()) return;

    // Lưu trạng thái OpenGL
    glPushAttrib(GL_CURRENT_BIT | GL_LIST_BIT);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();

    // Thiết lập font
    HDC hDC = wglGetCurrentDC();
    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
    SetTextColor(hDC, RGB(255, 255, 255));
    SetBkMode(hDC, TRANSPARENT);

    // Render text
    glColor3ub(GetRValue(color), GetGValue(color), GetBValue(color));
    glRasterPos2i(x, y + 14); // Căn chỉnh theo baseline font
    wglUseFontBitmaps(hDC, 0, 255, 1000);
    glListBase(1000);
    glCallLists(strlen(text), GL_UNSIGNED_BYTE, text);

    // Khôi phục trạng thái
    SelectObject(hDC, hOldFont);
    glPopMatrix();
    glPopAttrib();
}

void CGlFont::DrawTextGL(int x, int y, const char* text)
{
    if (!text || !m_Font) return;

    // 1. Tạo bitmap tạm
    HDC hDC = CreateCompatibleDC(NULL);
    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);

    // 2. Tính kích thước text
    SIZE size;
    GetTextExtentPoint32A(hDC, text, strlen(text), &size);

    // 3. Tạo DIB section
    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = size.cx;
    bmi.bmiHeader.biHeight = -size.cy;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;

    void* pBits;
    HBITMAP hBmp = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
    SelectObject(hDC, hBmp);

    // 4. Vẽ text vào bitmap
    SetTextColor(hDC, RGB(255, 255, 255));
    SetBkColor(hDC, RGB(0, 0, 0));
    TextOutA(hDC, 0, 0, text, strlen(text));

    // 5. Tạo texture OpenGL
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size.cx, size.cy, 0,
        GL_BGRA_EXT, GL_UNSIGNED_BYTE, pBits);

    // 6. Vẽ texture
    glEnable(GL_TEXTURE_2D);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 1); glVertex2i(x, y);
    glTexCoord2f(1, 1); glVertex2i(x + size.cx, y);
    glTexCoord2f(1, 0); glVertex2i(x + size.cx, y + size.cy);
    glTexCoord2f(0, 0); glVertex2i(x, y + size.cy);
    glEnd();

    // 7. Dọn dẹp
    glDeleteTextures(1, &texture);
    SelectObject(hDC, hOldFont);
    DeleteObject(hBmp);
    DeleteDC(hDC);
}

// Hàm Unicode
//void CGlFont::DrawColorW(int x, int y, COLORREF color, const wchar_t* text) {
//
//    if (!text || !IsValid() || !wglGetCurrentContext()) {
//        pDrawMessage("DrawColorW: Invalid parameters!", 1);
//        return;
//    }
//
//    // Thêm kiểm tra DC và font
//    HDC hDC = CreateCompatibleDC(NULL);
//    if (!hDC) return;
//
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//    if (!hOldFont) {
//        DeleteDC(hDC);
//        return;
//    }
//    // Kiểm tra text input
//    if (!text || wcslen(text) == 0) {
//        pDrawMessage("Empty text in DrawColorW", 1);
//        return;
//    }
//
//    char debugMsg[256];
//    sprintf(debugMsg, "DrawColorW: Font=%p, Text=%p, Len=%d",
//        m_Font, text, text ? wcslen(text) : 0);
//    pDrawMessage(debugMsg, 1);
//
//    // 1. Tạo DC tạm
//    //HDC hDC = CreateCompatibleDC(NULL);
//    //HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//
//    // 2. Tính kích thước
//    SIZE size;
//    GetTextExtentPoint32W(hDC, text, wcslen(text), &size);
//
//    // 3. Tạo bitmap
//    BITMAPINFO bmi = { 0 };
//    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//    bmi.bmiHeader.biWidth = size.cx;
//    bmi.bmiHeader.biHeight = -size.cy;
//    bmi.bmiHeader.biPlanes = 1;
//    bmi.bmiHeader.biBitCount = 32;
//
//    void* pBits;
//    HBITMAP hBitmap = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
//    HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBitmap);
//
//    // 4. Vẽ text
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkColor(hDC, RGB(0, 0, 0));
//    TextOutW(hDC, 0, 0, text, wcslen(text));
//
//    // 5. Tạo texture
//    GLuint texture;
//    glGenTextures(1, &texture);
//    glBindTexture(GL_TEXTURE_2D, texture);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size.cx, size.cy, 0,
//        GL_BGRA_EXT, GL_UNSIGNED_BYTE, pBits);
//
//    // 6. Vẽ
//    glEnable(GL_TEXTURE_2D);
//    glEnable(GL_BLEND);
//    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//    float r = GetRValue(color) / 255.0f;
//    float g = GetGValue(color) / 255.0f;
//    float b = GetBValue(color) / 255.0f;
//    glColor4f(r, g, b, 1.0f);
//
//    glBegin(GL_QUADS);
//    glTexCoord2f(0, 0); glVertex2i(x, y);
//    glTexCoord2f(1, 0); glVertex2i(x + size.cx, y);
//    glTexCoord2f(1, 1); glVertex2i(x + size.cx, y + size.cy);
//    glTexCoord2f(0, 1); glVertex2i(x, y + size.cy);
//    glEnd();
//
//    // 7. Dọn dẹp
//    glDeleteTextures(1, &texture);
//    SelectObject(hDC, hOldBmp);
//    SelectObject(hDC, hOldFont);
//    DeleteObject(hBitmap);
//    DeleteDC(hDC);
//
//};
//void CGlFont::DrawColorW(int x, int y, COLORREF color, const wchar_t* text) {
//
//    // 1. Kiểm tra nghiêm ngặt
//    if (!this || !IsValid()) {
//        pDrawMessage("DrawColorW: Invalid font object", 1);
//        return;
//    }
//
//    if (!text || !*text) {
//        pDrawMessage("DrawColorW: Empty text", 1);
//        return;
//    }
//
//    if (!wglGetCurrentContext()) {
//        pDrawMessage("DrawColorW: No OpenGL context", 1);
//        return;
//    }
//
//    // 2. Debug log chi tiết
//    // Trong hàm DrawColorW
//    wchar_t debugMsg[256];
//    swprintf(debugMsg, L"DrawColorW: Rendering '%s' at (%d,%d)", text, x, y);
//
//    // Chuyển sang ANSI để gọi pDrawMessage
//    char ansiDebugMsg[512];
//    WideCharToMultiByte(
//        CP_ACP,                     // Code page ANSI
//        0,                          // Flags
//        debugMsg,                   // Chuỗi Unicode nguồn
//        -1,                         // Tự động tính độ dài
//        ansiDebugMsg,               // Buffer đích ANSI
//        sizeof(ansiDebugMsg),       // Kích thước buffer
//        NULL, NULL                  // Optional
//    );
//    pDrawMessage(ansiDebugMsg, 1);  // Gọi hàm gốc
//
//    // 3. Tạo DC và chọn font
//    HDC hDC = CreateCompatibleDC(NULL);
//    if (!hDC) {
//        pDrawMessage("DrawColorW: Failed to create DC", 1);
//        return;
//    }
//
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//    if (!hOldFont) {
//        pDrawMessage("DrawColorW: Failed to select font", 1);
//        DeleteDC(hDC);
//        return;
//    }
//
//    // 4. Đo kích thước text thực tế
//    SIZE textSize;
//    if (!GetTextExtentPoint32W(hDC, text, wcslen(text), &textSize)) {
//        pDrawMessage("DrawColorW: Failed to get text size", 1);
//        SelectObject(hDC, hOldFont);
//        DeleteDC(hDC);
//        return;
//    }
//
//    // 5. Phần còn lại của hàm vẽ (giữ nguyên phần OpenGL)
//    // ... [code hiện có của bạn]
//    // 2. Tính kích thước
//    SIZE size;
//    GetTextExtentPoint32W(hDC, text, wcslen(text), &size);
//
//    // 3. Tạo bitmap
//    BITMAPINFO bmi = { 0 };
//    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//    bmi.bmiHeader.biWidth = size.cx;
//    bmi.bmiHeader.biHeight = -size.cy;
//    bmi.bmiHeader.biPlanes = 1;
//    bmi.bmiHeader.biBitCount = 32;
//
//    void* pBits;
//    HBITMAP hBitmap = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
//    HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBitmap);
//
//    // 4. Vẽ text
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkColor(hDC, RGB(0, 0, 0));
//    TextOutW(hDC, 0, 0, text, wcslen(text));
//
//    // 5. Tạo texture
//    GLuint texture;
//    glGenTextures(1, &texture);
//    glBindTexture(GL_TEXTURE_2D, texture);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size.cx, size.cy, 0,
//        GL_BGRA_EXT, GL_UNSIGNED_BYTE, pBits);
//
//    // 6. Vẽ
//    glEnable(GL_TEXTURE_2D);
//    glEnable(GL_BLEND);
//    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//    float r = GetRValue(color) / 255.0f;
//    float g = GetGValue(color) / 255.0f;
//    float b = GetBValue(color) / 255.0f;
//    glColor4f(r, g, b, 1.0f);
//
//    glBegin(GL_QUADS);
//    glTexCoord2f(0, 0); glVertex2i(x, y);
//    glTexCoord2f(1, 0); glVertex2i(x + size.cx, y);
//    glTexCoord2f(1, 1); glVertex2i(x + size.cx, y + size.cy);
//    glTexCoord2f(0, 1); glVertex2i(x, y + size.cy);
//    glEnd();
//
//    // 7. Dọn dẹp
//    glDeleteTextures(1, &texture);
//    SelectObject(hDC, hOldBmp);
//    SelectObject(hDC, hOldFont);
//    DeleteObject(hBitmap);
//    DeleteDC(hDC);
//
//}
//void CGlFont::DrawColorW(int x, int y, COLORREF color, const wchar_t* text) {
//    // 1. Kiểm tra nghiêm ngặt
//    if (!text || !*text || !IsValid()) {
//        pDrawMessage("DrawColorW: Invalid params", 1);
//        return;
//    }
//
//    // 2. Debug log (giữ nguyên Unicode trong Output)
//    wchar_t debugMsg[256];
//    swprintf(debugMsg, L"Drawing: %s at (%d,%d)", text, x, y);
//    OutputDebugStringW(debugMsg);
//
//    // 3. Tạo DC và chọn font
//    HDC hDC = CreateCompatibleDC(NULL);
//    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
//
//    // 4. Tính kích thước thực
//    SIZE size;
//    GetTextExtentPoint32W(hDC, text, wcslen(text), &size);
//
//    // 5. Tạo bitmap render
//    BITMAPINFO bmi = { 0 };
//    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
//    bmi.bmiHeader.biWidth = size.cx;
//    bmi.bmiHeader.biHeight = -size.cy;
//    bmi.bmiHeader.biPlanes = 1;
//    bmi.bmiHeader.biBitCount = 32;
//
//    void* pBits;
//    HBITMAP hBmp = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
//    HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBmp);
//
//    // 6. Vẽ text vào bitmap
//    SetTextColor(hDC, RGB(255, 255, 255));
//    SetBkColor(hDC, RGB(0, 0, 0));
//    TextOutW(hDC, 0, 0, text, wcslen(text));
//
//    // 7. Tạo texture OpenGL (SỬA QUAN TRỌNG)
//    GLuint texture;
//    glGenTextures(1, &texture);
//    glBindTexture(GL_TEXTURE_2D, texture);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//
//    // Đảm bảo dùng GL_BGRA và kiểu UNSIGNED_BYTE
//    /*glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size.cx, size.cy, 0,
//        GL_BGRA_EXT, GL_UNSIGNED_BYTE, pBits);*/
//    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size.cx, size.cy, 0,
//        GL_RGBA, GL_UNSIGNED_BYTE, pBits);
//
//    // 8. Vẽ đúng cách (khắc phục ô vuông trắng)
//    glEnable(GL_TEXTURE_2D);
//    glEnable(GL_BLEND);
//    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//    glBegin(GL_QUADS);
//    glTexCoord2f(0, 1); glVertex2i(x, y);
//    glTexCoord2f(1, 1); glVertex2i(x + size.cx, y);
//    glTexCoord2f(1, 0); glVertex2i(x + size.cx, y + size.cy);
//    glTexCoord2f(0, 0); glVertex2i(x, y + size.cy);
//    glEnd();
//
//    // 9. Dọn dẹp
//    glDeleteTextures(1, &texture);
//    SelectObject(hDC, hOldBmp);
//    SelectObject(hDC, hOldFont);
//    DeleteObject(hBmp);
//    DeleteDC(hDC);
//}
//2. Thêm hỗ trợ Unicode (nếu cần)
void CGlFont::DrawColorW(int x, int y, COLORREF color, const wchar_t* text) {
    if (!text || !m_Font) return;

    HDC hDC = wglGetCurrentDC();
    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);

    // Thiết lập OpenGL
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glColor3ub(GetRValue(color), GetGValue(color), GetBValue(color));

    // Render từng ký tự Unicode
    for (int i = 0; text[i]; i++) {
        wglUseFontOutlines(hDC, text[i], 1, 1000 + i, 0.1f, 0.1f, WGL_FONT_POLYGONS, nullptr);
        glCallList(1000 + i);
        glTranslatef(10.0f, 0.0f, 0.0f); // Dịch chuyển vị trí kế tiếp
    }

    // Dọn dẹp
    SelectObject(hDC, hOldFont);
    glPopAttrib();
}

bool CGlFont::IsValid() const
{
    return m_Font != NULL && texture_ != 0;
}
//------------
void CGlFont::DrawUnicodeText(int x, int y, COLORREF color, const wchar_t* text) {
    if (!text || !m_Font) return;

    // Chuyển Unicode sang UTF-8 (hoặc mã hóa phù hợp)
    char utf8Text[256];
    WideCharToMultiByte(CP_UTF8, 0, text, -1, utf8Text, 256, NULL, NULL);

    // Vẽ bằng GDI (nếu dùng OpenGL, xem bước 3)
    HDC hDC = wglGetCurrentDC();
    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);
    SetTextColor(hDC, color);
    SetBkMode(hDC, TRANSPARENT);
    TextOutA(hDC, x, y, utf8Text, strlen(utf8Text)); // Dùng ANSI hàm nhưng text là UTF-8
    SelectObject(hDC, hOldFont);
}
void CGlFont::DrawUnicodeGL(int x, int y, COLORREF color, const wchar_t* text) {
    HDC hDC = wglGetCurrentDC();
    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);

    glColor3ub(GetRValue(color), GetGValue(color), GetBValue(color));
    glRasterPos2i(x, y);

    for (int i = 0; text[i]; i++) {
        GLYPHMETRICSFLOAT gm;
        wglUseFontOutlinesW(hDC, text[i], 1, 1000 + i, 0.0f, 0.1f, WGL_FONT_POLYGONS, &gm);
        glCallList(1000 + i);
        glTranslatef(10.0f, 0.0f, 0.0f); // Dịch chuyển vị trí tiếp theo
    }

    SelectObject(hDC, hOldFont);
}
void CGlFont::DrawUnicodeTexture(int x, int y, COLORREF color, const wchar_t* text) {
    HDC hDC = CreateCompatibleDC(NULL);
    HFONT hOldFont = (HFONT)SelectObject(hDC, m_Font);

    // Đo kích thước text
    SIZE size;
    GetTextExtentPoint32W(hDC, text, wcslen(text), &size);

    // Tạo bitmap 32-bit
    BITMAPINFO bmi = { 0 };
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = size.cx;
    bmi.bmiHeader.biHeight = -size.cy;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 32;

    void* pBits;
    HBITMAP hBmp = CreateDIBSection(hDC, &bmi, DIB_RGB_COLORS, &pBits, NULL, 0);
    HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBmp);

    // Vẽ text vào bitmap
    SetTextColor(hDC, RGB(255, 255, 255));
    SetBkColor(hDC, RGB(0, 0, 0));
    TextOutW(hDC, 0, 0, text, wcslen(text));

    // Tạo texture OpenGL
    glBindTexture(GL_TEXTURE_2D, texture_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, size.cx, size.cy, 0, GL_BGRA_EXT, GL_UNSIGNED_BYTE, pBits);

    // Vẽ quad
    glEnable(GL_TEXTURE_2D);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 1); glVertex2i(x, y);
    glTexCoord2f(1, 1); glVertex2i(x + size.cx, y);
    glTexCoord2f(1, 0); glVertex2i(x + size.cx, y + size.cy);
    glTexCoord2f(0, 0); glVertex2i(x, y + size.cy);
    glEnd();

    // Dọn dẹp
    SelectObject(hDC, hOldBmp);
    SelectObject(hDC, hOldFont);
    DeleteObject(hBmp);
    DeleteDC(hDC);
}