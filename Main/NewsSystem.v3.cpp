#include "stdafx.h"
#include "NewsSystem.h"

#include "Interface.h"
#include "Text.h"
#include "config.h"
#include "macros.h"

#include "Import.h"

#include "defines.h"
#include "Extras.h"

#include <sstream>
#include <iostream>
#include <string>
#include <codecvt>
#include <atlconv.h> // Thêm ở đầu file
#include <string>
#define SAFE_DELETE(p) { if(p) { delete (p); (p) = NULL; } }


#pragma optimize("g", on)

CNewsSystem* g_NewsSystem = new CNewsSystem;
/**********************************************************************************/

//tue add
//void __fastcall CNewsSystem::LoadGraphics()
//{
//	char pszFaceName[32];
//	GetPrivateProfileStringA("FontConfig", "FontNameFontName", "Arial", pszFaceName, sizeof(pszFaceName), ".\\Settings.ini");
//	//// Sử dụng font Arial với charset VIETNAMESE_CHARSET (hoặc DEFAULT_CHARSET)
//	//char FontName[] = "Arial";
//	//int BaseFontSize = 0;
//
//	//// Tạo font với charset tiếng Việt
//	//g_Font2[ARIAL_8] = new CGlFont(FontName, BaseFontSize + 8, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
//	//g_Font2[ARIAL_12] = new CGlFont(FontName, BaseFontSize + 12, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
//	//g_Font2[ARIAL_14] = new CGlFont(FontName, BaseFontSize + 14, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
//
//
//	// Sử dụng font hỗ trợ Unicode (Arial Unicode MS hoặc Microsoft Sans Serif)
//	const wchar_t* fontName = L"Microsoft Sans Serif";
//	int baseSize = 0;
//	const wchar_t* testFonts[] = {
//	L"Microsoft Sans Serif",
//	L"Tahoma",
//	L"Times New Roman",
//	L"Segoe UI"
//	};
//	// Tạo font với VIETNAMESE_CHARSET và clear type
//	/*g_Font2[ARIAL_14] = new CGlFont(fontName,
//		baseSize + 14,
//		FW_NORMAL,
//		FALSE,
//		FALSE,
//		VIETNAMESE_CHARSET);*/
//	// Trong hàm LoadGraphics()
//	//g_Font2[ARIAL_14] = new CGlFont(L"Arial Unicode MS", 14, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
//	//g_Font2[ARIAL_14] = new CGlFont(testFonts[1], 14, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
//	//g_Font2[ARIAL_14] = new CGlFont(
//	//	"Arial",          // Tên font ANSI
//	//	14,
//	//	FW_NORMAL,
//	//	FALSE,
//	//	FALSE,
//	//	VIETNAMESE_CHARSET // Quan trọng
//	//);
//	//g_Font2[ARIAL_14] = new CGlFont(L"Arial Unicode MS", 14, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
//	//if (!g_Font2[ARIAL_14]->IsValid()) {
//	//	// Fallback font
//	//	g_Font2[ARIAL_14] = new CGlFont(L"Microsoft Sans Serif", 14, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
//	//}
//	 
//	//g_Font2[ARIAL_14] = new CGlFont(
//	//	"Arial",          // Tên font ANSI
//	//	14,
//	//	FW_NORMAL,
//	//	FALSE,
//	//	FALSE,
//	//	VIETNAMESE_CHARSET // Quan trọng
//	//);
//
//	// Sử dụng font Unicode mạnh mẽ nhất
//	/*const wchar_t* fontNames[] = {
//		L"Arial Unicode MS",
//		L"Microsoft YaHei",
//		L"Segoe UI",
//		L"Tahoma"
//	};*/
//
//	// ...
//	//// Trong LoadGraphics()
//	//const wchar_t* fontPriority[] = {
//	//	L"Microsoft YaHei",
//	//	L"Arial Unicode MS",
//	//	L"Segoe UI",
//	//	L"Tahoma",
//	//	L"Arial"
//	//};
//
//	//bool bFontCreated = false;
//	//for (int i = 0; i < sizeof(fontPriority) / sizeof(fontPriority[0]); i++) {
//	//	g_Font2[ARIAL_14] = new CGlFont(fontPriority[i], 14, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
//
//	//	if (g_Font2[ARIAL_14] != NULL && g_Font2[ARIAL_14]->IsValid()) {
//	//		char logMsg[256];
//	//		_snprintf(logMsg, sizeof(logMsg), "Using font: %S", fontPriority[i]); // %S cho wide char
//	//		pDrawMessage(logMsg, 1);
//	//		bFontCreated = true;
//	//		break;
//	//	}
//
//	//	if (g_Font2[ARIAL_14]) {
//	//		delete g_Font2[ARIAL_14];
//	//		g_Font2[ARIAL_14] = NULL;
//	//	}
//	//}
//
//	//if (!bFontCreated) {
//	//	pDrawMessage("Falling back to ANSI Arial", 1);
//	//	g_Font2[ARIAL_14] = new CGlFont("Arial", 14, FW_NORMAL, FALSE, FALSE, DEFAULT_CHARSET);
//	//}
//
//
//	//// Kiểm tra và log kết quả
//	//if (!g_Font2[ARIAL_14]->IsValid()) {
//	//	pDrawMessage("Failed to create ARIAL_14 font", 1);
//	//}
//	//else {
//	//	pDrawMessage("Successfully created ARIAL_14 font", 1);
//	//}
//
//	const wchar_t* fontPriority[] = {
//	L"Microsoft YaHei",
//	L"Arial Unicode MS",
//	L"Segoe UI",
//	L"Tahoma",
//	L"Arial"
//	};
//
//	bool bFontCreated = false;
//	for (int i = 0; i < sizeof(fontPriority) / sizeof(fontPriority[0]); i++) {
//		g_Font2[ARIAL_14] = new CGlFont(fontPriority[i], 14, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
//
//		if (g_Font2[ARIAL_14] != NULL && g_Font2[ARIAL_14]->IsValid()) {
//			char logMsg[256];
//			_snprintf(logMsg, sizeof(logMsg), "Using font: %S", fontPriority[i]); // %S cho wide char
//			pDrawMessage(logMsg, 1);
//			bFontCreated = true;
//			break;
//		}
//
//		if (g_Font2[ARIAL_14]) {
//			delete g_Font2[ARIAL_14];
//			g_Font2[ARIAL_14] = NULL;
//		}
//	}
//
//	if (!bFontCreated) {
//		pDrawMessage("Falling back to ANSI Arial", 1);
//		g_Font2[ARIAL_14] = new CGlFont("Arial", 14, FW_NORMAL, FALSE, FALSE, DEFAULT_CHARSET);
//	}
//
//
//	/*g_Font2[ARIAL_BLACK_10] = new CGlFont(FontName, BaseFontSize + 10, FW_BOLD, FALSE, FALSE);
//
//	g_Font2[ARIAL_BLACK_12] = new CGlFont(FontName, BaseFontSize + 12, FW_BOLD, FALSE, FALSE);
//	g_Font2[ARIAL_BLACK_14] = new CGlFont(FontName, BaseFontSize + 14, FW_BOLD, FALSE, FALSE);
//	g_Font2[ARIAL_BLACK_15] = new CGlFont(FontName, BaseFontSize + 15, FW_BOLD, FALSE, FALSE);
//	g_Font2[ARIAL_BLACK_16] = new CGlFont(FontName, BaseFontSize + 16, FW_BOLD, FALSE, FALSE);
//
//	g_Font2[ARIAL_UNDERLINE_10] = new CGlFont(FontName, BaseFontSize + 10, FW_NORMAL, FALSE, TRUE);
//	g_Font2[ARIAL_UNDERLINE_12] = new CGlFont(FontName, BaseFontSize + 12, FW_NORMAL, FALSE, TRUE);
//	g_Font2[ARIAL_UNDERLINE_14] = new CGlFont(FontName, BaseFontSize + 14, FW_NORMAL, FALSE, TRUE);
//	g_Font2[ARIAL_UNDERLINE_15] = new CGlFont(FontName, BaseFontSize + 15, FW_NORMAL, FALSE, TRUE);
//	g_Font2[ARIAL_UNDERLINE_16] = new CGlFont(FontName, BaseFontSize + 16, FW_NORMAL, FALSE, TRUE);
//
//	g_Font2[ARIAL_ITALIC_10] = new CGlFont(FontName, BaseFontSize + 8, FW_NORMAL, TRUE, FALSE);
//	g_Font2[ARIAL_ITALIC_12] = new CGlFont(FontName, BaseFontSize + 12, FW_NORMAL, TRUE, FALSE);
//	g_Font2[ARIAL_ITALIC_14] = new CGlFont(FontName, BaseFontSize + 14, FW_NORMAL, TRUE, FALSE);
//	g_Font2[ARIAL_ITALIC_15] = new CGlFont(FontName, BaseFontSize + 15, FW_NORMAL, TRUE, FALSE);
//	g_Font2[ARIAL_ITALIC_16] = new CGlFont(FontName, BaseFontSize + 16, FW_NORMAL, TRUE, FALSE);*/
//
//
//	pLoadImage("IGC\\IGCUI\\Panel.tga", 0x6000, GL_LINEAR, GL_REPEAT, 1, 0);
//	pLoadImage("IGC\\IGCUI\\btn_up.tga", 0x6001, GL_LINEAR, GL_REPEAT, 1, 0);
//	pLoadImage("IGC\\IGCUI\\btn_down.tga", 0x6002, GL_LINEAR, GL_REPEAT, 1, 0);
//	pLoadImage("IGC\\IGCUI\\IGC_LOGO.tga", 0x6003, GL_LINEAR, GL_REPEAT, 1, 0);
//}
//----------------
//void __fastcall CNewsSystem::LoadGraphics()
//{
//	// Danh sách font ưu tiên (Unicode tốt nhất đầu tiên)
//	const wchar_t* fontPriority[] = {
//		L"Microsoft YaHei",
//		L"Arial Unicode MS",
//		L"Segoe UI",
//		L"Tahoma",
//		L"Arial"
//	};
//
//	bool bFontCreated = false;
//	for (int i = 0; i < sizeof(fontPriority) / sizeof(fontPriority[0]); i++)
//	{
//		g_Font2[ARIAL_14] = new CGlFont(fontPriority[i], 14, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
//
//		if (g_Font2[ARIAL_14] != NULL && g_Font2[ARIAL_14]->IsValid())
//		{
//			char logMsg[256];
//			_snprintf(logMsg, sizeof(logMsg), "Font created: %S", fontPriority[i]);
//			pDrawMessage(logMsg, 1);
//			bFontCreated = true;
//			break;
//		}
//
//		if (g_Font2[ARIAL_14])
//		{
//			delete g_Font2[ARIAL_14];
//			g_Font2[ARIAL_14] = NULL;
//		}
//	}
//
//	if (!bFontCreated)
//	{
//		pDrawMessage("WARNING: Using fallback ANSI font", 1);
//		g_Font2[ARIAL_14] = new CGlFont("Arial", 14, FW_NORMAL, FALSE, FALSE, DEFAULT_CHARSET);
//	}
//
//	// Load các texture cần thiết
//	pLoadImage("IGC\\IGCUI\\Panel.tga", 0x6000, GL_LINEAR, GL_REPEAT, 1, 0);
//	pLoadImage("IGC\\IGCUI\\btn_up.tga", 0x6001, GL_LINEAR, GL_REPEAT, 1, 0);
//	pLoadImage("IGC\\IGCUI\\btn_down.tga", 0x6002, GL_LINEAR, GL_REPEAT, 1, 0);
//}
//void __fastcall CNewsSystem::LoadGraphics()
//{
//	// Phần 1: Tạo font đơn giản (chỉ dùng Arial)
//	g_Font2[ARIAL_14] = new CGlFont("Arial", 14, FW_NORMAL, FALSE, FALSE, DEFAULT_CHARSET);
//
//	if (!g_Font2[ARIAL_14]->IsValid()) {
//		SAFE_DELETE(g_Font2[ARIAL_14]);
//		pDrawMessage("Failed to create Arial font", 1);
//		return;
//	}
//	pDrawMessage("Arial font created successfully", 1);
//
//	// Phần 2: Load texture cơ bản
//	if (!pLoadImage("IGC\\IGCUI\\Panel.tga", 0x6000, GL_LINEAR, GL_REPEAT, 1, 0)) {
//		pDrawMessage("Failed to load Panel.tga", 1);
//	}
//}
void __fastcall CNewsSystem::LoadGraphics()
{
	// 1. Tạo font cực kỳ đơn giản
	  // Chỉ khởi tạo font, không load texture ở đây
	//g_Font2[ARIAL_14] = new CGlFont("Arial", 14, FW_NORMAL, FALSE, FALSE, VIETNAMESE_CHARSET);
	
	// Danh sách font ưu tiên
	const char* fontPriority[] = {
		//"Arial Unicode MS",
		"Tahoma",
		"Arial"
	};
	int numFonts = sizeof(fontPriority) / sizeof(fontPriority[0]);

	// Thử lần lượt các font
	for (int i = 0; i < numFonts; i++) {
		g_Font2[ARIAL_14] = new CGlFont(fontPriority[i], 14);
		if (g_Font2[ARIAL_14] && g_Font2[ARIAL_14]->IsValid()) {
			char debugMsg[256];
			sprintf(debugMsg, "Using font: %s", fontPriority[i]);
			pDrawMessage(debugMsg, 1);
			break;
		}
	}
	// 2. Load lại toàn bộ texture
	pLoadImage("IGC\\IGCUI\\Panel.tga", 0x6000, GL_LINEAR, GL_REPEAT, 1, 0);
	pLoadImage("IGC\\IGCUI\\btn_up.tga", 0x6001, GL_LINEAR, GL_REPEAT, 1, 0);
	pLoadImage("IGC\\IGCUI\\btn_down.tga", 0x6002, GL_LINEAR, GL_REPEAT, 1, 0);
}



CNewsSystem::CNewsSystem()
{
	/*	hPanelFont = CreateFontA(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, g_ServerInfo->GetCharset(),
			OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, 3, DEFAULT_PITCH|FF_DONTCARE, "Arial Black");

		hDateFont = CreateFontA(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, g_ServerInfo->GetCharset(),
			OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, 3, DEFAULT_PITCH|FF_DONTCARE, "Arial Black");
		hTitleFont = CreateFontA(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, g_ServerInfo->GetCharset(),
			OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, 3, DEFAULT_PITCH|FF_DONTCARE, "Arial Black");
		hTextFont = CreateFontA(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, g_ServerInfo->GetCharset(),
			OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, 3, DEFAULT_PITCH|FF_DONTCARE, "Arial");
	*/
	panelX = 448.0f + 10;
	panelY = 40.0f;
	panelW = 181.0f;
	panelH = 311.0f;

	scroll = 0.0f;
	tolerance = 20;

	startX = (int)(panelX)+17;
	startY = (int)(panelY)+42;

	endX = (int)(panelX)+(int)(panelW)-27;
	endY = (int)(panelY)+(int)(panelH)-37;

	siteUrl = "www.igcn.mu";
	signature = "Server Powered by IGC-Network";

	newsTitle.clear();
	
}

/**********************************************************************************/

void __fastcall CNewsSystem::Reset(char* ServerName)
{
	newsTitle = std::string(ServerName);
	for (int i = 0; i < vNews.size(); i++)
	{
		vNews[i].title.clear();
		vNews[i].text.clear();
	}
	vNews.clear();

	scroll = 0.0f;
}

/**********************************************************************************/

void __fastcall CNewsSystem::AddNews(NEWS* pNews)
{
	vNews.push_back(*pNews);
}

/**********************************************************************************/

void __fastcall CNewsSystem::ParseText(std::wstring in, std::wstring* out) {
	std::wstringstream ss(in);
	std::wstring line;

	while (std::getline(ss, line)) {
		if (g_Font2[ARIAL_14]->GetTextWidthW(line.c_str()) < (endX - startX)) {
			*out += line + L'\n';
		}
		else {
			// Xử lý xuống dòng nếu dòng quá dài
			std::wstring currentLine;
			std::wstring word;
			std::wstringstream lineStream(line);

			while (lineStream >> word) {
				if (g_Font2[ARIAL_14]->GetTextWidthW((currentLine + word).c_str()) < (endX - startX)) {
					currentLine += word + L' ';
				}
				else {
					*out += currentLine + L'\n';
					currentLine = word + L' ';
				}
			}

			if (!currentLine.empty()) {
				*out += currentLine + L'\n';
			}
		}
	}
}

void __fastcall CNewsSystem::ParseNews(int day, int month, int year,
	std::wstring title, std::wstring text,
	COLORREF dateColor, COLORREF titleColor, COLORREF textColor) {
	NEWS tempNews;
	tempNews.date.day = day;
	tempNews.date.month = month;
	tempNews.date.year = year;
	tempNews.title = title;

	ParseText(text, &tempNews.text);

	tempNews.dateColor = dateColor;
	tempNews.titleColor = titleColor;
	tempNews.textColor = textColor;

	vNews.push_back(tempNews);
}
/**********************************************************************************/

void CNewsSystem::DrawPanel()
{
	//pDrawMessage("void CNewsSystem::DrawPanel() called", 1);
	glColor4f(1.0f, 1.0f, 1.0f, 0.8f);
	gInterface.muDrawImage(0x6000, panelX, panelY, panelW, panelH, 0, 0, 0.52f, 0.53f, 1, 1, 0);

	//DrawButtons();
}

/**********************************************************************************/

void CNewsSystem::DrawButtons()
{
	int mouse[2];
	gInterface.muGetMousePos(mouse);
	if (mouse[0] > 612 && mouse[0] < 624 && mouse[1] > 85 && mouse[1] < 104)
	{
		if (GetAsyncKeyState(VK_LBUTTON))
		{
			glColor4f(1.0f, 0.0f, 0.0f, 1.0f);
			gInterface.muDrawImage(0x6001, 610.0f, 83.0f, 15.0f, 20.0f, 0, 0, 1.0f, 0.62f, 1, 1, 0);
			if (scroll < 0)
				scroll += 2.0f;
		}
		else {
			glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
			gInterface.muDrawImage(0x6001, 610.0f, 83.0f, 15.0f, 20.0f, 0, 0, 1.0f, 0.62f, 1, 1, 0);
		}
	}
	else {
		glColor4f(1.0f, 1.0f, 1.0f, 0.8f);
		gInterface.muDrawImage(0x6001, 610.0f, 83.0f, 15.0f, 20.0f, 0, 0, 1.0f, 0.62f, 1, 1, 0);
	}


	if (mouse[0] > 612 && mouse[0] < 624 && mouse[1] > 300 && mouse[1] < 320)
	{
		if (GetAsyncKeyState(VK_LBUTTON))
		{
			glColor4f(1.0f, 0.0f, 0.0f, 1.0f);
			gInterface.muDrawImage(0x6002, 610.0f, 300.0f, 15.0f, 20.0f, 0, 0, 1.0f, 0.62f, 1, 1, 0);
			scroll -= 2.0f;
		}
		else {
			glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
			gInterface.muDrawImage(0x6002, 610.0f, 300.0f, 15.0f, 20.0f, 0, 0, 1.0f, 0.62f, 1, 1, 0);
		}
	}
	else {
		glColor4f(1.0f, 1.0f, 1.0f, 0.8f);
		gInterface.muDrawImage(0x6002, 610.0f, 300.0f, 15.0f, 20.0f, 0, 0, 1.0f, 0.62f, 1, 1, 0);
	}
}

/**********************************************************************************/
//
//void __fastcall CNewsSystem::OutLine(wchar_t* text, int line, CGlFont* hFont, COLORREF color) {
//	int posX = startX;
//	int posY = startY + (line * 9) + (int)(scroll);
//
//	if (posY < startY) {
//		if (posY < (startY - tolerance)) return;
//		float per = (float)(posY - startY + 20) / (float)tolerance;
//		hFont->DrawColorW(posX, posY, AddAValue(color, (int)(255.0f * per)), text);
//	}
//	else if (posY > endY) {
//		if (posY > (endY + tolerance)) return;
//		float per = (float)(endY - posY + 20) / (float)tolerance;
//		hFont->DrawColorW(posX, posY, AddAValue(color, (int)(255.0f * per)), text);
//	}
//	else {
//		hFont->DrawColorW(posX, posY, AddAValue(color, 255), text);
//	}
//}
void __fastcall CNewsSystem::OutLine(wchar_t* text, int line, CGlFont* hFont, COLORREF color) {
	if (!hFont || !hFont->IsValid() || !text) return;

	int posX = startX;
	int posY = startY + (line * 9) + (int)(scroll);

	glGetError(); // Clear error state
	// Gọi DrawUnicode
	GLenum err = glGetError();
	if (err != GL_NO_ERROR) {
		char msg[256];
		sprintf(msg, "OpenGL error: 0x%X", err);
		pDrawMessage(msg, 1);
	}

	if (!wglGetCurrentContext()) {
		return;
	}

	if (!g_Font2[ARIAL_14] || !g_Font2[ARIAL_14]->IsValid()) {
		pDrawMessage("Font not initialized!", 1);
		return;
	}
	///Kiểm tra OpenGL state trước khi vẽ :
	//glDisable(GL_DEPTH_TEST);
	//glDisable(GL_LIGHTING);
	//glMatrixMode(GL_MODELVIEW);
	//glLoadIdentity();
	//glMatrixMode(GL_PROJECTION);
	//glLoadIdentity();
	//glOrtho(0, 800, 600, 0, -1, 1); // Điều chỉnh theo kích thước window
	///--------------------------------------------------
	hFont->DrawUnicode(posX, posY, color, text);
	
}

int __fastcall CNewsSystem::OutMultiline(wchar_t* text, int line, CGlFont* hFont, COLORREF color) {
	int lines = 0;
	std::wstring buff;
	int len = wcslen(text);

	for (int i = 0; i < len; i++) {
		if (text[i] != L'\n') {
			buff += text[i];
		}
		else {
			OutLine((wchar_t*)buff.c_str(), line + lines, hFont, color);
			lines++;
			buff.clear();
		}
	}

	if (!buff.empty()) {
		OutLine((wchar_t*)buff.c_str(), line + lines, hFont, color);
		lines++;
	}

	return lines;
}

/**********************************************************************************/

bool loaded = false;

extern float Red2 = 0.0f;
extern float Green2 = 45.0f;
extern float Blue2 = 90.0f;




//void CNewsSystem::Render()
//{	
//	// Thêm tin tức Unicode ví dụ
//	NEWS news1;
//	news1.date.day = 15;
//	news1.date.month = 4;
//	news1.date.year = 2023;
//	news1.title = L"Công nghệ AI đạt bước tiến mới";
//	news1.text = L"Trí tuệ nhân tạo đang phát triển với tốc độ chóng mặt...";
//	news1.dateColor = RGB(128, 128, 128);
//	news1.titleColor = RGB(0, 0, 255);
//	news1.textColor = RGB(0, 0, 0);
//	vNews.push_back(news1);
//	vNews.push_back(news1);
//
//
//	// Tiếp tục thêm các tin khác...
//
//	pDrawMessage("void CNewsSystem::Render() called", 1);
//	int newsCount = vNews.size();
//
//	if(newsCount == 0)
//		return;
//
//	DrawPanel();
//
//
//	//int line = 0;
//
//	//int rv = (int)((sin(Red2) * sin(Red2)) * 255.0f);
//	//int gv = (int)((sin(Green2) * sin(Green2)) * 255.0f);
//	//int bv = (int)((sin(Blue2) * sin(Blue2)) * 255.0f);
//
//	//Red2 += 0.02;
//	//Green2 += 0.03;
//	//Blue2 += 0.045;
//
//	////	g_Text->SetBack(RGBA(0, 0, 0, 0));
//	//int titlesize = g_Font2[ARIAL_BLACK_14]->GetTextWidth((char*)newsTitle.c_str());
//	////	muSetTextFontColor((char*)newsTitle.c_str(), 534-(titlesize/2), 47, hPanelFont, RGBA(255, 217, 0, 255));
//	//g_Font2[ARIAL_BLACK_16]->DrawColor((panelX + (panelW / 2.0f)) - (titlesize / 2), 47, RGBA(255, 217, 0, 255), (char*)newsTitle.c_str());
//
//	////	glMatrixMode(GL_PROJECTION);
//	////	glPushMatrix();
//	////	glLoadIdentity();
//	////	gluOrtho2D(0.0f, 800.0f, 600.0f, 0.0f);
//	//	//glDisable(GL_BLEND);
//	////	glPopMatrix();
//	////	glMatrixMode(GL_MODELVIEW);
//
//	////	muSetTextFontColor("IGC News", 514, 47, hPanelFont, RGBA(rv, gv, bv, 255));
//	////	muDrawImage(0x6003, 512.0f, 47.0f, 30.0f,30.0f, 0, 0, 1.0f, 0.62f, 1, 1, 0);
//	//glEnable(GL_BLEND);
//
//
//	// Vẽ các tin tức
//	int line = 0;
//	for (size_t i = 0; i < vNews.size(); i++) {
//		wchar_t date[32];
//		swprintf(date, L"%02d-%02d-%04d", vNews[i].date.day, vNews[i].date.month, vNews[i].date.year);
//
//		OutLine(date, line, g_Font2[ARIAL_BLACK_14], vNews[i].dateColor);
//		line++;
//
//		OutLine((wchar_t*)vNews[i].title.c_str(), line, g_Font2[ARIAL_BLACK_14], vNews[i].titleColor);
//		line += 2;
//
//		line += OutMultiline((wchar_t*)vNews[i].text.c_str(), line, g_Font2[ARIAL_14], vNews[i].textColor);
//		line += 2;
//	}
//
//
//	DrawLink();
//
//}

// Sửa hàm Render()
//void CNewsSystem::Render()
//{
//	
//
//
//	/// Thêm đoạn debug này vào hàm Render()
//		pDrawMessage("--- Start Debug ---", 1);
//
//	// 1. Kiểm tra OpenGL context
//	if (!wglGetCurrentContext()) {
//		pDrawMessage("ERROR: No OpenGL context", 1);
//	}
//	else {
//		pDrawMessage("OpenGL context OK", 1);
//	}
//
//	// 2. Kiểm tra font
//	if (!g_Font2[ARIAL_14]) {
//		pDrawMessage("ERROR: Font pointer is NULL", 1);
//	}
//	else if (!g_Font2[ARIAL_14]->IsValid()) {
//		pDrawMessage("ERROR: Font is invalid", 1);
//	}
//	else {
//		pDrawMessage("Font is valid", 1);
//
//		// 3. Thử vẽ đơn giản nhất
//		glColor4f(1.0f, 0.0f, 0.0f, 1.0f); // Màu đỏ
//		glBegin(GL_QUADS);
//		glVertex2i(100, 100);
//		glVertex2i(200, 100);
//		glVertex2i(200, 200);
//		glVertex2i(100, 200);
//		glEnd();
//		pDrawMessage("Drawn test quad (should see red square)", 1);
//
//		// 4. Thử vẽ text
//		const wchar_t* testText = L"TEST ABC 123";
//		g_Font2[ARIAL_14]->DrawUnicode(100, 50, RGB(255, 255, 0), testText);
//		// Thử với màu sắc tương phản mạnh
//		g_Font2[ARIAL_14]->DrawUnicode(startX + 20, startY + 10, RGB(255, 0, 0), L"TEST RED");
//		// Reset OpenGL state trước khi vẽ
//		glDisable(GL_DEPTH_TEST);
//		glDisable(GL_LIGHTING);
//		glMatrixMode(GL_MODELVIEW);
//		glLoadIdentity();
//		// Thử với tọa độ đơn giản
//		g_Font2[ARIAL_14]->DrawUnicode(50, 50, RGB(0, 255, 0), L"TEST POSITION");
//		pDrawMessage("Called DrawUnicode with basic text", 1);
//	}
//
//	pDrawMessage("--- End Debug ---", 1);
//
//	////--tue dev bug
//	//// Trong hàm Render()
//	//DebugOpenGLState();
//	//TestBasicFontRendering();
//
//	//// Thử vẽ Unicode qua GDI
//	//SafeDrawUnicodeText(50, 250, L"Unicode Test: Tiếng Việt");
//
//	//// Khôi phục bản vẽ ANSI cũ
//	//const char* copyrightText = "TEST 2015 IGC-Network & Webzen.";
// //   std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter2;
// //   std::wstring wCopyrightText = converter2.from_bytes(copyrightText);
// //   g_Font2[ARIAL_14]->DrawColorW(0x200, 0x1E0 - 0xD + 50, RGB(255, 255, 0), wCopyrightText.c_str());
//	////g_Font2[ARIAL_14]->DrawColor(0x200, 0x1E0 - 0xD, RGB(255, 255, 0), copyrightText2);
//	////--tue dev bug
//
//
//
//	// Kiểm tra OpenGL context
//	if (!wglGetCurrentContext()) {
//		pDrawMessage("No OpenGL context!", 1);
//		return;
//	}
//
//	// Kiểm tra font
//	if (!g_Font2[ARIAL_14] || !g_Font2[ARIAL_14]->IsValid()) {
//		pDrawMessage("ARIAL_14 font is invalid!", 1);
//		return;
//	}
//
//	// Debug: Kiểm tra khả năng hiển thị Unicode
//	const wchar_t* testText = L"ẲẴẶẸẺẼỀỂỄỆỐỒỔỖỘ";
//	SIZE testSize = { 0 };
//
//	HDC hdc = CreateCompatibleDC(NULL);
//	if (!hdc) {
//		pDrawMessage("Failed to create DC for font test", 1);
//		return;
//	}
//
//	// Lấy font handle thông qua hàm public mới
//	HFONT hFont = g_Font2[ARIAL_14]->GetHFONT();
//	HFONT oldFont = (HFONT)SelectObject(hdc, hFont);
//
//	if (GetTextExtentPoint32W(hdc, testText, wcslen(testText), &testSize)) {
//		char msg[256];
//		sprintf(msg, "Unicode test text size: %dx%d", testSize.cx, testSize.cy);
//		pDrawMessage(msg, 1);
//	}
//	else {
//		pDrawMessage("Failed to measure Unicode text", 1);
//	}
//
//	SelectObject(hdc, oldFont);
//	DeleteDC(hdc);
//
//	// ... phần render bình thường ...
//	
//	// Chỉ thêm tin tức nếu vector rỗng
//	if (vNews.empty()) {
//		// Thêm tin tức Unicode ví dụ
//		NEWS news1;
//		news1.date.day = 15;
//		news1.date.month = 4;
//		news1.date.year = 2023;
//		news1.title = L"Công nghệ AI đạt bước tiến mới";
//		news1.text = L"Trí tuệ nhân tạo đang phát triển với tốc độ chóng mặt...";
//		news1.dateColor = RGB(128, 128, 128);
//		news1.titleColor = RGB(0, 0, 255);
//		news1.textColor = RGB(0, 0, 0);
//		vNews.push_back(news1);
//
//		NEWS news2;
//		news2.date.day = 20;
//		news2.date.month = 5;
//		news2.date.year = 2023;
//		news2.title = L"Giá dầu thế giới tăng mạnh";
//		news2.text = L"Giá dầu thô Brent đã tăng lên mức cao nhất trong vòng 3 tháng...";
//		news2.dateColor = RGB(128, 128, 128);
//		news2.titleColor = RGB(255, 0, 0);
//		news2.textColor = RGB(0, 0, 0);
//		vNews.push_back(news2);
//	}
//
//	//DrawPanel();
//	//////////////////////////////
//	// 1. Thiết lập OpenGL base state
//	glDisable(GL_DEPTH_TEST);
//	glDisable(GL_LIGHTING);
//	glEnable(GL_BLEND);
//	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//	// 2. Vẽ các thành phần cơ bản trước
//	DrawPanel();
//
//	// 3. Vẽ text ANSI (đảm bảo hoạt động)
//	// Trong hàm Render :
//	// Thêm ép kiểu (nếu bạn chắc chắn về kiểu TCHAR)
//	const char* copyrightText = "TEST 2015 IGC-Network & Webzen.";
//	g_Font2[ARIAL_14]->DrawColor(0x200, 0x1E0 - 0xD, RGB(255, 255, 0), (TCHAR*)copyrightText);
//
//	// 4. Vẽ test Unicode (Tiếng Việt)
//	if (g_Font2[ARIAL_14]->IsValid()) {
//		g_Font2[ARIAL_14]->DrawUnicode(50, 300, RGB(255, 0, 0), L"Tiếng Việt Unicode Test");
//
//		// Debug: Hiển thị thông tin font
//		char debugMsg[256];
//		sprintf(debugMsg, "Font Status: %s", g_Font2[ARIAL_14]->IsValid() ? "Valid" : "Invalid");
//		g_Font2[ARIAL_8]->DrawColor(50, 350, RGB(255, 255, 255), debugMsg);
//	}
//
//	// Vẽ ANSI text (cũ)
//	g_Font2[ARIAL_14]->DrawColorA(100, 100, RGB(255, 0, 0), "ANSI Text");
//
//	// Vẽ Unicode text (mới)
//	g_Font2[ARIAL_14]->DrawColorW(100, 150, RGB(0, 255, 0), L"Tiếng Việt");
//
//	// 5. Khôi phục OpenGL state
//	glEnable(GL_DEPTH_TEST);
//
//	//////////////////////////////
//
//
//
//	// Vẽ tiêu đề
//	std::wstring_convert<std::codecvt_utf8_utf16<wchar_t>> converter;
//	std::wstring wTitle = converter.from_bytes(newsTitle);
//	int titlesize = g_Font2[ARIAL_BLACK_14]->GetTextWidthW(wTitle.c_str());
//	g_Font2[ARIAL_BLACK_16]->DrawColorW((panelX + (panelW / 2.0f)) - (titlesize / 2), 47,
//		RGBA(255, 217, 0, 255), wTitle.c_str());
//
//	// Vẽ các tin tức
//	int line = 0;
//	for (size_t i = 0; i < vNews.size(); i++) {
//		wchar_t date[32];
//		swprintf(date, L"%02d-%02d-%04d", vNews[i].date.day, vNews[i].date.month, vNews[i].date.year);
//
//		OutLine(date, line, g_Font2[ARIAL_BLACK_14], vNews[i].dateColor);
//		line++;
//
//		OutLine(const_cast<wchar_t*>(vNews[i].title.c_str()), line,
//			g_Font2[ARIAL_BLACK_14], vNews[i].titleColor);
//		line += 2;
//
//		line += OutMultiline(const_cast<wchar_t*>(vNews[i].text.c_str()), line,
//			g_Font2[ARIAL_14], vNews[i].textColor);
//		line += 2;
//	}
//
//	DrawLink();
//}
//void CNewsSystem::Render()
//{
//	if (!g_Font2[ARIAL_14] || !g_Font2[ARIAL_14]->IsValid())
//	{
//		pDrawMessage("CRITICAL: No valid font!", 1);
//		return;
//	}
//
//	// Vẽ panel nền
//	glColor4f(1.0f, 1.0f, 1.0f, 0.8f);
//	gInterface.muDrawImage(0x6000, panelX, panelY, panelW, panelH, 0, 0, 0.52f, 0.53f, 1, 1, 0);
//
//	// Thiết lập OpenGL để vẽ text
//	glDisable(GL_DEPTH_TEST);
//	glEnable(GL_BLEND);
//	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//
//	// Vẽ text Unicode
//	const wchar_t* sampleText = L"Tiếng Việt Unicode Test";
//	g_Font2[ARIAL_14]->DrawColorW(100, 100, RGB(255, 0, 0), sampleText);
//
//	// Vẽ text ANSI (fallback)
//	g_Font2[ARIAL_14]->DrawColor(100, 150, RGB(0, 255, 0), "ANSI Text Test");
//
//	// Khôi phục trạng thái OpenGL
//	glEnable(GL_DEPTH_TEST);
//
//	DrawLink();
//}

//void CNewsSystem::Render()
//{
//	if (g_Font2[ARIAL_14]) {
//		pDrawMessage("Font ARIAL_14 exists!", 1); // Debug log
//		if (g_Font2[ARIAL_14]->IsValid()) {
//			pDrawMessage("Font is valid!", 1);
//		}
//		else {
//			pDrawMessage("Font is INVALID!", 1); // Nếu log này xuất hiện -> texture_ chưa được khởi tạo
//		}
//	}
//
//	// Lưu lại state hiện tại
//	glPushAttrib(GL_ALL_ATTRIB_BITS);
//	glMatrixMode(GL_PROJECTION);
//	glPushMatrix();
//	glMatrixMode(GL_MODELVIEW);
//	glPushMatrix();
//
//	// Thiết lập 2D orthographic projection
//	glViewport(0, 0, 800, 600);
//	glMatrixMode(GL_PROJECTION);
//	glLoadIdentity();
//	gluOrtho2D(0, 800, 600, 0);
//	glMatrixMode(GL_MODELVIEW);
//	glLoadIdentity();
//
//	// Vẽ khung viền đỏ (để kiểm tra tọa độ)
//	glDisable(GL_TEXTURE_2D);
//	glColor3f(1.0f, 0.0f, 0.0f);
//	glBegin(GL_LINE_LOOP);
//	glVertex2i(50, 50);
//	glVertex2i(200, 50);
//	glVertex2i(200, 100);
//	glVertex2i(50, 100);
//	glEnd();
//
//	// Vẽ text (đảm bảo nằm trong khung đỏ)
//	if (g_Font2[ARIAL_14]) {
//		g_Font2[ARIAL_14]->DrawColorA(60, 70, RGB(255, 255, 0), "STABLE TEXT");
//		g_Font2[ARIAL_14]->DrawColorA(300, 300, RGB(255, 0, 255), "ABC");
//	}
//
//	// Khôi phục state
//	glMatrixMode(GL_PROJECTION);
//	glPopMatrix();
//	glMatrixMode(GL_MODELVIEW);
//	glPopMatrix();
//	glPopAttrib();
//
//	GLenum err = glGetError();
//	if (err != GL_NO_ERROR) {
//		char msg[256];
//		sprintf(msg, "OpenGL error: 0x%X", err);
//		pDrawMessage(msg, 1);
//	}
//
//	/*const char* copyrightText = "TEST 2015 IGC-Network & Webzen.";
//
//	if (!g_Font2[ARIAL_14] || !g_Font2[ARIAL_14]->IsValid()) {
//		pDrawMessage("Font not initialized!", 1);
//		return;
//	}
//
//	SIZE textSize;
//	g_Font2[ARIAL_14]->GetTextSize((char*)copyrightText, textSize);
//	g_Font2[ARIAL_14]->DrawColor(0x200, 0x1E0 - 0xD, RGBA(255, 255, 0, 255), (char*)copyrightText);*/
//
//}
//void CNewsSystem::Render() {
//	
//	//// 1. Lưu state hiện tại
//	//glPushAttrib(GL_ALL_ATTRIB_BITS);
//	//glMatrixMode(GL_PROJECTION);
//	//glPushMatrix();
//	//glLoadIdentity();
//	//gluOrtho2D(0, 800, 600, 0); // Tọa độ 2D
//
//	//// 2. Vẽ khung debug (đỏ)
//	//glDisable(GL_TEXTURE_2D);
//	//glColor3f(1, 0, 0);
//	//glBegin(GL_LINE_LOOP);
//	//glVertex2i(50, 50); glVertex2i(200, 50);
//	//glVertex2i(200, 100); glVertex2i(50, 100);
//	//glEnd();
//
//	//// 3. Vẽ text (vàng)
//	//if (g_Font2[ARIAL_14]) {
//	//	g_Font2[ARIAL_14]->DrawColorA(60, 70, RGB(255, 255, 0), "STABLE TEXT A");
//	//}
//
//	//// 4. Khôi phục state
//	//glPopMatrix();
//	//glPopAttrib();
//
//	// Trong CNewsSystem::Render()
//	glPushMatrix();
//	glLoadIdentity();
//	glOrtho(0, 800, 600, 0, -1, 1); // Thiết lập tọa độ 2D
//
//	// Vẽ khung debug
//	glDisable(GL_TEXTURE_2D);
//	glColor3f(1.0f, 0.0f, 0.0f);
//	glBegin(GL_LINE_LOOP);
//	glVertex2i(50, 50); glVertex2i(200, 50); glVertex2i(200, 100); glVertex2i(50, 100);
//	glEnd();
//
//	// Vẽ text (màu vàng)
//	if (g_Font2[ARIAL_14]) {
//		g_Font2[ARIAL_14]->DrawColorA(100, 75, RGB(255, 255, 0), "STABLE TEXT");
//		//g_Font2[ARIAL_14]->DrawColorW(10, 10, RGB(255, 255, 0), L"Mu Tuệ");
//	}
//
//	glPopMatrix();
//}
void CNewsSystem::Render() {
	// === Phần 1: Lưu toàn bộ trạng thái OpenGL hiện tại ===
	glPushAttrib(GL_ALL_ATTRIB_BITS); // Lưu màu sắc, texture, blend...
	glMatrixMode(GL_PROJECTION);
	glPushMatrix(); // Lưu ma trận projection hiện tại
	glMatrixMode(GL_MODELVIEW);
	glPushMatrix(); // Lưu ma trận model-view hiện tại

	// === Phần 2: Thiết lập tọa độ 2D ===
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(0, 800, 600, 0); // Tọa độ (0,0) ở góc trái trên, (800,600) ở góc phải dưới
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	// === Phần 3: Vẽ khung viền đỏ ===
	glDisable(GL_TEXTURE_2D); // Tắt texture để vẽ hình thuần màu
	glColor3f(1.0f, 0.0f, 0.0f); // Màu đỏ
	glBegin(GL_LINE_LOOP);
	glVertex2i(50, 50);   // Top-left
	glVertex2i(200, 50);  // Top-right
	glVertex2i(200, 100); // Bottom-right
	glVertex2i(50, 100);  // Bottom-left
	glEnd();

	// === Phần 4: Vẽ text "STABLE TEXT" ===
	//if (g_Font2[ARIAL_14]) {
	//	// Đảm bảo blend và màu sắc được thiết lập đúng
	//	glEnable(GL_BLEND);
	//	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	//	g_Font2[ARIAL_14]->DrawColorA(60, 70, RGB(255, 255, 0), "STABLE TEXT A");
	//}

	// Vẽ Unicode (ví dụ: Tiếng Việt)
	if (g_Font2[ARIAL_14]) {
		// Chuyển chuỗi ANSI sang Unicode (nếu cần)
		const wchar_t* unicodeText = L"Tiếng Việt Unicode";
		g_Font2[ARIAL_14]->DrawUnicodeText(100, 150, RGB(0, 255, 0), unicodeText);
		g_Font2[ARIAL_14]->DrawUnicode(150, 150, RGB(0, 255, 0), unicodeText);
	}


	// === Phần 5: Khôi phục trạng thái gốc ===
	glMatrixMode(GL_PROJECTION);
	glPopMatrix(); // Khôi phục ma trận projection
	glMatrixMode(GL_MODELVIEW);
	glPopMatrix(); // Khôi phục ma trận model-view
	glPopAttrib(); // Khôi phục các thuộc tính OpenGL
}

void __fastcall CNewsSystem::ProcessMouseWheel(int delta)
{
	int mouse[2];
	gInterface.muGetMousePos(mouse);

	if (mouse[0] > this->panelX && mouse[0] < (this->panelX + this->panelW))
	{
		if (mouse[1] > this->panelY && mouse[1] < (this->panelY + this->panelH))
		{
			if (delta > 0 && scroll >= 0)
				return;
			scroll += delta;
			if (scroll > 0)
				scroll = 0;
		}
	}
}

bool IsFontValid(int fontIndex)
{
	return (fontIndex >= 0 && fontIndex < 100) &&
		g_Font2[fontIndex] != nullptr &&
		g_Font2[fontIndex]->IsValid();
}

bool SafeGetWindowSize(int(&wsize)[2]) {
	if ((DWORD)&gInterface <= 0x10000 || IsBadReadPtr(&gInterface, sizeof(gInterface)))
		return false;

	__try {
		gInterface.muGetWindowSize(wsize);
		return true;
	}
	__except (EXCEPTION_EXECUTE_HANDLER) {
		return false;
	}
}

////ok 1
//void CNewsSystem::DrawLink() {
//	pDrawMessage("CNewsSystem::DrawLink() started", 1);
//
//	// 1. Kiểm tra font
//	if (!IsFontValid(ARIAL_14)) {
//		pDrawMessage("ERROR: ARIAL_14 font not initialized", 1);
//		return;
//	}
//
//	// 2. Lấy kích thước cửa sổ
//	int wsize[2] = { 640, 480 };
//	if (!SafeGetWindowSize(wsize)) {
//		pDrawMessage("Warning: Failed to get window size", 1);
//	}
//
//	// 3. Tính toán vị trí
//	int yPos = 0x1E0 - (0xD * 0x280 / max(1, wsize[1]));
//	char yPosMsg[256];
//	sprintf(yPosMsg, "Calculated yPos: %d", yPos);
//	pDrawMessage(yPosMsg, 1);
//
//	// 4. Vẽ copyright text
//	const char* copyrightText = "TEST 2015 IGC-Network & Webzen.";
//	SIZE textSize;
//	g_Font2[ARIAL_14]->GetTextSize((char*)copyrightText, textSize);
//
//
//	char debugMsg[256];
//	sprintf(debugMsg, "Copyright text size: %dx%d", textSize.cx, textSize.cy);
//	pDrawMessage(debugMsg, 1);
//
//	// Vẽ khung debug
//	int startX = 0x200;
//	int startY = yPos - 5;
//	int endX = startX + textSize.cx;
//	int endY = startY + textSize.cy + 5;
//
//	glDisable(GL_TEXTURE_2D);
//	glColor4f(1.0f, 0.0f, 0.0f, 0.5f);
//	glBegin(GL_QUADS);
//	glVertex2i(startX, startY);
//	glVertex2i(endX, startY);
//	glVertex2i(endX, endY);
//	glVertex2i(startX, endY);
//	glEnd();
//	glEnable(GL_TEXTURE_2D);
//
//	// Vẽ text
//	g_Font2[ARIAL_14]->DrawColor(0x200, yPos, RGBA(255, 255, 0, 255), (char*)copyrightText);
//
//	//tue test debug
//	if (!g_Font2[ARIAL_14] || !g_Font2[ARIAL_14]->IsValid()) {
//		pDrawMessage("Font not initialized!", 1);
//		return;
//	}
//	wchar_t* text2 = L"Tiếng Việt Unicode";
//	g_Font2[ARIAL_14]->DrawUnicode(startX + 20, startY +10, RGBA(255, 255, 0, 255), text2);
//	//--------------------------
//
//
//	pDrawMessage("CNewsSystem::DrawLink() finished", 1);
//}
//ok 2
//void CNewsSystem::DrawLink() {
//	// Chuyển sang Unicode
//	const wchar_t* copyrightText = L"TEST 2015 IGC-Network & Webzen.";
//
//	if (!g_Font2[ARIAL_14] || !g_Font2[ARIAL_14]->IsValid()) {
//		pDrawMessage("Font not initialized!", 1);
//		return;
//	}
//
//	// Lấy kích thước text
//	SIZE textSize;
//	HDC hDC = CreateCompatibleDC(NULL);
//	HFONT hOldFont = (HFONT)SelectObject(hDC, g_Font2[ARIAL_14]->GetHFONT());
//	GetTextExtentPoint32W(hDC, copyrightText, wcslen(copyrightText), &textSize);
//	SelectObject(hDC, hOldFont);
//	DeleteDC(hDC);
//
//	// Vẽ bằng Unicode
//	g_Font2[ARIAL_14]->DrawUnicode(0x200, 0x1E0 - 0xD, RGB(255, 255, 0), copyrightText);
//}
//ok 4
void CNewsSystem::DrawLink() {
	// KHÔI PHỤC VỀ PHIÊN BẢN ANSI ĐÃ TỪNG HOẠT ĐỘNG
	const char* copyrightText = "TEST 2015 IGC-Network & Webzen.";

	if (!g_Font2[ARIAL_14] || !g_Font2[ARIAL_14]->IsValid()) {
		pDrawMessage("Font not initialized!", 1);
		return;
	}

	SIZE textSize;
	g_Font2[ARIAL_14]->GetTextSize((char*)copyrightText, textSize);
	g_Font2[ARIAL_14]->DrawColor(0x200, 0x1E0 - 0xD, RGBA(255, 255, 0, 255), (char*)copyrightText);

	//--->
		// 2. Lấy kích thước cửa sổ
	int wsize[2] = { 640, 480 };
	if (!SafeGetWindowSize(wsize)) {
		pDrawMessage("Warning: Failed to get window size", 1);
	}

	// 3. Tính toán vị trí
	int yPos = 0x1E0 - (0xD * 0x280 / max(1, wsize[1]));
	char yPosMsg[256];
	sprintf(yPosMsg, "Calculated yPos: %d", yPos);
	pDrawMessage(yPosMsg, 1);

	// 4. Vẽ copyright text
	const char* copyrightText2 = "TEST 2015 IGC-Network & Webzen.";
	SIZE textSize2;
	g_Font2[ARIAL_14]->GetTextSize((char*)copyrightText2, textSize2);


	char debugMsg[256];
	sprintf(debugMsg, "Copyright text size: %dx%d", textSize2.cx, textSize2.cy);
	pDrawMessage(debugMsg, 1);

	// Vẽ khung debug
	int startX = 0x200;
	int startY = yPos - 5;
	int endX = startX + textSize2.cx;
	int endY = startY + textSize2.cy + 5;

	glDisable(GL_TEXTURE_2D);
	glColor4f(1.0f, 0.0f, 0.0f, 0.5f);
	glBegin(GL_QUADS);
	glVertex2i(startX, startY);
	glVertex2i(endX, startY);
	glVertex2i(endX, endY);
	glVertex2i(startX, endY);
	glEnd();
	glEnable(GL_TEXTURE_2D);

	// Vẽ text
	g_Font2[ARIAL_14]->DrawColor(0x200, yPos, RGBA(255, 255, 0, 255), (char*)copyrightText2);





}
void CNewsSystem::CheckLinkClick()
{
	if (pMapNumber != 0x49)
		return;

	int wsize[2];
	gInterface.muGetWindowSize(wsize);
	int yPos = (0x1E0 - (0xD * 0x280 / wsize[1])) - 10;

	SIZE size;
	//	muGetTextSizeXY(, hTextFont, &size);
	g_Font2[5]->GetTextSize((char*)siteUrl.c_str(), size);

	int mouse[2];
	gInterface.muGetMousePos(mouse);

	if (mouse[0] > 0x108 + 5 && mouse[0] < (0x108 + size.cx))
	{
		if (mouse[1] > yPos && mouse[1] < (yPos + size.cy))
		{
			ShellExecute(NULL, "open", (char*)siteUrl.c_str(), NULL, NULL, SW_SHOWNORMAL);
		}
	}
}

void DebugOpenGLState() {
	pDrawMessage("=== OpenGL State Debug ===", 1);

	// 1. Kiểm tra context
	if (!wglGetCurrentContext()) {
		pDrawMessage("ERROR: No OpenGL context", 1);
	}
	else {
		pDrawMessage("OpenGL context exists", 1);
	}

	// 2. Kiểm tra viewport
	GLint viewport[4];
	glGetIntegerv(GL_VIEWPORT, viewport);
	char msg[256];
	sprintf(msg, "Viewport: %d,%d to %d,%d", viewport[0], viewport[1], viewport[2], viewport[3]);
	pDrawMessage(msg, 1);

	// 3. Kiểm tra lỗi OpenGL
	GLenum err = glGetError();
	if (err != GL_NO_ERROR) {
		sprintf(msg, "OpenGL error: 0x%X", err);
		pDrawMessage(msg, 1);
	}
	else {
		pDrawMessage("No OpenGL errors", 1);
	}
}

void TestBasicFontRendering() {
	// 1. Vẽ hình vuông đơn giản
	glDisable(GL_TEXTURE_2D);
	glColor4f(1.0f, 0.0f, 0.0f, 1.0f); // Màu đỏ
	glBegin(GL_QUADS);
	glVertex2i(50, 50);
	glVertex2i(150, 50);
	glVertex2i(150, 150);
	glVertex2i(50, 150);
	glEnd();
	pDrawMessage("Drawn red quad (should be visible)", 1);

	// 2. Thử vẽ text ANSI cơ bản
	if (g_Font2[ARIAL_14] && g_Font2[ARIAL_14]->IsValid()) {
		g_Font2[ARIAL_14]->DrawColor(50, 200, RGB(255, 255, 0), "ANSI TEST");
		pDrawMessage("Called ANSI text drawing", 1);
	}
}

void SafeDrawUnicodeText(int x, int y, const wchar_t* text) {
	if (!g_Font2[ARIAL_14] || !g_Font2[ARIAL_14]->IsValid()) return;

	HDC hDC = CreateCompatibleDC(NULL);
	if (!hDC) return;

	// 1. Chọn font và đo text
	HFONT hOldFont = (HFONT)SelectObject(hDC, g_Font2[ARIAL_14]->GetHFONT());
	SIZE size;
	if (!GetTextExtentPoint32W(hDC, text, wcslen(text), &size)) {
		SelectObject(hDC, hOldFont);
		DeleteDC(hDC);
		return;
	}

	// 2. Tạo bitmap tạm
	HBITMAP hBmp = CreateCompatibleBitmap(hDC, size.cx, size.cy);
	HBITMAP hOldBmp = (HBITMAP)SelectObject(hDC, hBmp);

	// 3. Vẽ text
	SetTextColor(hDC, RGB(255, 255, 255));
	SetBkColor(hDC, RGB(0, 0, 0));
	TextOutW(hDC, 0, 0, text, wcslen(text));

	// 4. Vẽ trực tiếp qua GDI (bỏ qua OpenGL)
	BitBlt(wglGetCurrentDC(), x, y, size.cx, size.cy, hDC, 0, 0, SRCCOPY);

	// 5. Dọn dẹp
	SelectObject(hDC, hOldBmp);
	SelectObject(hDC, hOldFont);
	DeleteObject(hBmp);
	DeleteDC(hDC);
}

#pragma optimize("g", off)