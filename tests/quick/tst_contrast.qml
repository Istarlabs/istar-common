// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

import QtQuick
import QtTest
import net.kurokyuu.istar

TestCase {
    name: "Contrast"

    function test_ratio(): void {
        fuzzyCompare(Contrast.ratio("black", "white"), 21, 0.001);
        fuzzyCompare(Contrast.ratio("white", "black"), 21, 0.001);
        fuzzyCompare(Contrast.ratio("#707d8a", "#707d8a"), 1, 0.001);
        // The reference example of WCAG: the lightest grey that text may have on white.
        fuzzyCompare(Contrast.ratio("#767676", "white"), 4.54, 0.01);
    }

    function test_readable_data(): var {
        // The colours Breeze has for positive, neutral, negative and link, on its light and its dark window.
        const rows = [];

        for (const background of ["#eff0f1", "#202326", "white", "black", "#808080"]) {
            for (const color of ["#27ae60", "#f67400", "#da4453", "#2980b9", "#808080", "white", "black"]) {
                rows.push({tag: `${color} on ${background}`, color, background});
            }
        }

        return rows;
    }

    function test_readable(data: var): void {
        const color = Contrast.readable(data.color, data.background);

        verify(Contrast.ratio(color, data.background) >= 4.5, `${color}: ${Contrast.ratio(color, data.background)}`);
    }

    function test_whatCanBeReadStays(): void {
        compare(Contrast.readable("#000080", "white"), Qt.color("#000080"));
    }

    function test_theHueStays(): void {
        const green = Contrast.readable("#27ae60", "#eff0f1");

        verify(green.g > green.r && green.g > green.b);
        verify(green.g > 0.3);
    }
}
