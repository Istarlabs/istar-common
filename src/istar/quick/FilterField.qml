// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

import QtQuick
import org.kde.kirigami as Kirigami

/// The search field above a list. Ctrl+F reaches it, the first Escape empties it and only the next one closes the
/// dialog around it, and Down asks for the list below.
Kirigami.SearchField {
    id: field

    signal listRequested()

    // Kirigami's shortcut looks at the field's own visibility and leaves two fields that are both there ambiguous, and
    // an ambiguous shortcut does nothing: the field of a hidden tab or a closed dialog gives its shortcut up.
    focusSequences: field.visible ? [StandardKey.Find] : []

    Keys.onEscapePressed: event => {
        event.accepted = field.text !== "";
        field.clear();
    }
    Keys.onDownPressed: field.listRequested()
}
