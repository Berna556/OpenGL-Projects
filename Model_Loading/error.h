#pragma once

inline void ShowError(const char* title, const char* message, ...)
{
	char buffer[256];
	va_list args;
	va_start(args, message);
	vsprintf_s(buffer, message, args);

	MessageBox(nullptr, buffer, title, MB_ICONERROR | MB_OK);

	va_end(args);
}