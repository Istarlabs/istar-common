// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

import QtQuick
import QtTest
import org.kde.kirigami as Kirigami
import net.kurokyuu.istar

Item {
    id: root

    width: 1200
    height: 600

    ConfirmDialog {
        id: dialog

        parent: root
        title: "Delete \"Rally\"?"
        subtitle: "The profile is deleted for good. ".repeat(20)
        verb: "Delete"
        verbIcon: "edit-delete"
    }

    SignalSpy {
        id: accepted

        target: dialog
        signalName: "accepted"
    }

    SignalSpy {
        id: rejected

        target: dialog
        signalName: "rejected"
    }

    TestCase {
        name: "ConfirmDialog"
        when: windowShown

        function init(): void {
            accepted.clear();
            rejected.clear();
            dialog.open();
            tryCompare(dialog, "opened", true);
            tryVerify(() => dialog.standardButton(Kirigami.Dialog.Cancel).activeFocus);
        }

        function cleanup(): void {
            dialog.close();
            tryCompare(dialog, "visible", false);
        }

        function test_theButtonCarriesTheVerb(): void {
            const button = dialog.standardButton(Kirigami.Dialog.Ok);

            compare(button.text, "Delete");
            compare(button.icon.name, "edit-delete");

            dialog.verb = "Overwrite";
            compare(button.text, "Overwrite");
            dialog.verb = "Delete";
        }

        // Qt sets the word of a standard button again on its own.
        function test_theVerbComesBack(): void {
            const button = dialog.standardButton(Kirigami.Dialog.Ok);

            button.text = "OK";
            compare(button.text, "Delete");
        }

        function test_theVerbAccepts(): void {
            mouseClick(dialog.standardButton(Kirigami.Dialog.Ok));

            compare(accepted.count, 1);
            compare(rejected.count, 0);
        }

        function test_enterDoesNotAccept_data(): var {
            return [{tag: "Return", key: Qt.Key_Return}, {tag: "Enter", key: Qt.Key_Enter}];
        }

        function test_enterDoesNotAccept(data: var): void {
            keyClick(data.key);

            compare(accepted.count, 0);
        }

        function test_escapeCancels(): void {
            keyClick(Qt.Key_Escape);

            tryCompare(rejected, "count", 1);
            compare(accepted.count, 0);
        }

        function test_aLongConsequenceWraps(): void {
            verify(dialog.width <= Kirigami.Units.gridUnit * 25);
            verify(dialog.height > Kirigami.Units.gridUnit * 8);
        }
    }
}
