// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL
#ifndef CHIAKI_KBMKEYBINDINGS_H
#define CHIAKI_KBMKEYBINDINGS_H
#include <QKeySequence>
#include <QString>

// The same single-key vocabulary as the launcher's QtName (empty disables a key).
inline int KbmKeyFromName(QString name)
{
	name = name.trimmed();
	if(name.isEmpty()) return 0;
	if(name.compare(QStringLiteral("shift"), Qt::CaseInsensitive) == 0) return Qt::Key_Shift;
	if(name.compare(QStringLiteral("ctrl"), Qt::CaseInsensitive) == 0 || name.compare(QStringLiteral("control"), Qt::CaseInsensitive) == 0) return Qt::Key_Control;
	if(name.compare(QStringLiteral("alt"), Qt::CaseInsensitive) == 0) return Qt::Key_Alt;
	const QKeySequence sequence(name);
	if(sequence.count() != 1 || sequence[0].keyboardModifiers() != Qt::NoModifier)
		return 0;
	const int key = sequence[0].key();
	if((key >= Qt::Key_A && key <= Qt::Key_Z) || (key >= Qt::Key_0 && key <= Qt::Key_9)
		|| (key >= Qt::Key_F1 && key <= Qt::Key_F24))
		return key;
	switch(key)
	{
		case Qt::Key_Space: case Qt::Key_Tab: case Qt::Key_Escape: case Qt::Key_Return:
		case Qt::Key_Backspace: case Qt::Key_Up: case Qt::Key_Down: case Qt::Key_Left:
		case Qt::Key_Right: case Qt::Key_Home: case Qt::Key_End: case Qt::Key_PageUp:
		case Qt::Key_PageDown: case Qt::Key_Insert: case Qt::Key_Delete: case Qt::Key_CapsLock:
			return key;
		default: return 0;
	}
}
#endif
