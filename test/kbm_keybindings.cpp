// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL
#include <kbmkeybindings.h>
#include <cstdio>
int main()
{
	const char *names[] = { "V", "Shift", "H", "T", "F5", "CapsLock", "Space", "Tab", "Esc",
		"Return", "Backspace", "Up", "Down", "Left", "Right", "Home", "End", "PgUp", "PgDown", "Ins", "Del", "Ctrl", "Alt" };
	const int keys[] = { Qt::Key_V, Qt::Key_Shift, Qt::Key_H, Qt::Key_T, Qt::Key_F5, Qt::Key_CapsLock,
		Qt::Key_Space, Qt::Key_Tab, Qt::Key_Escape, Qt::Key_Return, Qt::Key_Backspace,
		Qt::Key_Up, Qt::Key_Down, Qt::Key_Left, Qt::Key_Right, Qt::Key_Home, Qt::Key_End,
		Qt::Key_PageUp, Qt::Key_PageDown, Qt::Key_Insert, Qt::Key_Delete, Qt::Key_Control, Qt::Key_Alt };
	for(unsigned i = 0; i < sizeof(keys) / sizeof(*keys); ++i)
		if(KbmKeyFromName(QString::fromLatin1(names[i])) != keys[i])
		{ std::fprintf(stderr, "Key name mismatch: %s\n", names[i]); return 1; }
	for(const char *name : { "", "none", "unknown key", "Ctrl+A", "A, B", ";" })
		if(KbmKeyFromName(QString::fromLatin1(name)))
		{ std::fprintf(stderr, "Accepted invalid key: %s\n", name); return 1; }
	for(int i = 1; i <= 24; ++i)
		if(KbmKeyFromName("F" + QString::number(i)) != Qt::Key_F1 + i - 1) return 1;
	std::puts("KBM native key parser checks passed.");
	return 0;
}
