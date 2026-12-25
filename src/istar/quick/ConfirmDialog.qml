// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

import QtQuick
import org.kde.kirigami as Kirigami

/// The question before something that cannot be undone: `title` names the thing, `subtitle` the consequence, and the
/// button carries the `verb`. `accepted` is the answer; Cancel has the focus, so Enter does not give it.
Kirigami.PromptDialog {
    id: dialog

    required property string verb
    property string verbIcon

    // Standard buttons, so that the desktop decides on their order and "Cancel" comes translated.
    standardButtons: Kirigami.Dialog.Ok | Kirigami.Dialog.Cancel
    focus: true
    // A long consequence wraps instead of making the dialog as wide as its text on one line.
    maximumWidth: Kirigami.Units.gridUnit * 25

    onOpened: dialog.standardButton(Kirigami.Dialog.Cancel).forceActiveFocus()

    // The buttons exist only once the dialog is complete, and standardButton() tells no binding about it.
    Component.onCompleted: {
        verbText.target = dialog.standardButton(Kirigami.Dialog.Ok);
        verbSymbol.target = verbText.target;
    }

    // Qt can give a standard button its own word again: seen in gputaskman-qt, where the verb was "OK" once the window
    // was up. The binding does not notice, since the verb itself did not change.
    Connections {
        target: verbText.target

        function onTextChanged(): void {
            verbText.target.text = dialog.verb;
        }
    }

    Binding {
        id: verbText

        property: "text"
        value: dialog.verb
    }

    Binding {
        id: verbSymbol

        property: "icon.name"
        value: dialog.verbIcon
    }
}
