// SPDX-FileCopyrightText: 2026 Pascal Klose
// SPDX-License-Identifier: MIT

#include "contrast.h"

#include <algorithm>
#include <cmath>

namespace
{
    constexpr double ReadableRatio = 4.5;
    constexpr int Steps = 20;

    // The relative luminance of WCAG 2, from 0 (black) to 1 (white).
    double luminance(const QColor& color)
    {
        const auto linear = [](double value)
        { return value <= 0.04045 ? value / 12.92 : std::pow((value + 0.055) / 1.055, 2.4); };

        return 0.2126 * linear(color.redF()) + 0.7152 * linear(color.greenF()) + 0.0722 * linear(color.blueF());
    }
} // namespace

namespace Istar::Quick
{
    double Contrast::ratio(const QColor& first, const QColor& second)
    {
        const auto [darker, lighter] = std::minmax({luminance(first), luminance(second)});

        return (lighter + 0.05) / (darker + 0.05);
    }

    QColor Contrast::readable(const QColor& color, const QColor& background)
    {
        const double target = ratio(Qt::black, background) > ratio(Qt::white, background) ? 0.0 : 1.0;
        QColor mixed = color;

        for (int step = 1; step <= Steps && ratio(mixed, background) < ReadableRatio; ++step)
        {
            const double share = static_cast<double>(step) / Steps;
            const auto towards = [target, share](float value)
            { return static_cast<float>(value + (target - value) * share); };

            mixed = QColor::fromRgbF(towards(color.redF()), towards(color.greenF()), towards(color.blueF()));
        }

        return mixed;
    }
} // namespace Istar::Quick
