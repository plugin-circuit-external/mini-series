/*
 * Safety for the DISTRHO Mini-Series: what goes into and comes out of the plugins
 *
 * This program is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Lesser General Public License for more details.
 *
 * For a full copy of the license see the LICENSE file.
 */

#ifndef MINI_SAFETY_HPP_INCLUDED
#define MINI_SAFETY_HPP_INCLUDED

#include <cmath>

// A sample that is no finite number counts as 0, and none is louder than 40 dBFS. One bad sample would stay in the filters for good.
static inline float safeInput(const float v)
{
    return std::isfinite(v) ? std::fmin(std::fmax(v, -100.0f), 100.0f) : 0.0f;
}

// Just below 100: some hosts take a sample of 100 or more for a fault and silence it.
static inline float safeOutput(const float v)
{
    const float highest = std::nextafter(100.0f, 0.0f);
    return std::fmin(std::fmax(v, -highest), highest);
}

// The pole of a one-pole filter. At 0 Hz it is 1: nothing gets in, but what is in the filter would stay there for good,
// as a constant offset. It fades as at 1 Hz instead.
static inline float fadingPole(const float x, const float sampleRate)
{
    return x < 1.0f ? x : std::exp(-6.283185307f / sampleRate);
}

#endif // MINI_SAFETY_HPP_INCLUDED
