// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

import QtQuick
import QtTest
import net.kurokyuu.istar

Item {
    id: root

    property int escapes: 0

    width: 400
    height: 300
    focus: true

    Keys.onEscapePressed: root.escapes++

    Column {
        FilterField {
            id: shown
        }

        FilterField {
            id: hidden

            visible: false
        }
    }

    SignalSpy {
        id: listRequested

        target: shown
        signalName: "listRequested"
    }

    TestCase {
        name: "FilterField"
        when: windowShown

        function init(): void {
            root.escapes = 0;
            shown.clear();
            root.forceActiveFocus();
        }

        function test_ctrlFReachesTheVisibleOne(): void {
            keyClick(Qt.Key_F, Qt.ControlModifier);

            verify(shown.activeFocus);
        }

        function test_escapeEmptiesFirst(): void {
            shown.forceActiveFocus();
            shown.text = "floorp";

            keyClick(Qt.Key_Escape);
            compare(shown.text, "");
            compare(root.escapes, 0);

            keyClick(Qt.Key_Escape);
            compare(root.escapes, 1);
        }

        function test_downAsksForTheList(): void {
            shown.forceActiveFocus();

            keyClick(Qt.Key_Down);
            compare(listRequested.count, 1);
        }
    }
}
