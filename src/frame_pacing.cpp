#include "frame_pacing.h"
#include "log.h"
#include <Windows.h>
#include <algorithm>
#include <iostream>

namespace
{
double Now()
{
    static const double frequency = []
    {
        LARGE_INTEGER f;
        QueryPerformanceFrequency(&f);
        return double(f.QuadPart);
    }();
    LARGE_INTEGER t;
    QueryPerformanceCounter(&t);
    return double(t.QuadPart) / frequency;
}

constexpr int kMaxDivisor = 3;
constexpr int kLateWindow = 15;        // frames: two late ones in it -> one step slower
constexpr int kLateToSlowDown = 2;
constexpr int kFitToSpeedUp = 90;      // frames in a row that would fit the faster rate
constexpr double kFitMargin = 0.75;    // of the faster rate's frame time
constexpr double kHoldMin = 3.0;       // s after slowing down before speeding up again
constexpr double kHoldMax = 60.0;
constexpr double kRetryWithin = 5.0;   // s: slowing down this soon after speeding up doubles the hold

bool g_Active = false;
double g_Period = 0;
int g_Divisor = 1;
double g_LastRelease = 0;  // when WaitGetPoses returned last, 0: not yet
int g_Frames = 0, g_Late = 0;
int g_FitStreak = 0;
double g_Hold = kHoldMin;
double g_HoldUntil = 0;
double g_SpedUpAt = -1e9;

void Reset()
{
    g_Active = false;
    g_Divisor = 1;
    g_LastRelease = 0;
    g_Frames = g_Late = g_FitStreak = 0;
}

void LogRate(const char *why, double value)
{
    if (VerboseLog())
        std::cout << "[VR] Wine pacing: " << int(1.0 / (g_Period * g_Divisor) + 0.5) << " fps (display / " << g_Divisor << "), "
                  << why << " " << value << "\n";
}
}

void FramePacing::BeforeWaitGetPoses(bool active, float hz)
{
    if (!active || hz < 30.0f)
    {
        Reset();
        return;
    }
    static bool logged = false;
    if (!logged)
    {
        std::cout << "[VR] Wine: frame pacing at " << hz << " Hz divided by 1, 2 or 3, whichever the game keeps up with\n";
        logged = true;
    }
    g_Active = true;
    g_Period = 1.0 / hz;
    if (g_LastRelease == 0)
        return;

    const double now = Now();
    // Game, rendering and Submit: what the frame needed, without waiting.
    const double work = now - g_LastRelease;

    if (g_Frames >= kLateWindow)
    {
        if (g_Late >= kLateToSlowDown && g_Divisor < kMaxDivisor)
        {
            // Slowed down again soon after speeding up: wait longer before the next try.
            g_Hold = now - g_SpedUpAt < kRetryWithin ? std::min(g_Hold * 2.0, kHoldMax) : kHoldMin;
            g_HoldUntil = now + g_Hold;
            ++g_Divisor;
            g_FitStreak = 0;
            LogRate("late frames of 15:", g_Late);
        }
        g_Frames = g_Late = 0;
    }

    if (g_Divisor > 1)
    {
        g_FitStreak = work <= (g_Divisor - 1) * g_Period * kFitMargin ? g_FitStreak + 1 : 0;
        if (g_FitStreak >= kFitToSpeedUp && now >= g_HoldUntil)
        {
            --g_Divisor;
            g_FitStreak = 0;
            g_Frames = g_Late = 0;
            g_SpedUpAt = now;
            LogRate("work ms:", work * 1000.0);
        }
    }

    // WaitGetPoses returns at the next refresh: wait until half a refresh before the one wanted.
    if (g_Divisor > 1)
    {
        const double until = g_LastRelease + (g_Divisor - 0.5) * g_Period;
        while (Now() < until - 0.002)
            Sleep(1);
        while (Now() < until)
            SwitchToThread();
    }
}

void FramePacing::AfterWaitGetPoses()
{
    if (!g_Active)
        return;
    const double now = Now();
    if (g_LastRelease != 0)
    {
        ++g_Frames;
        if (now - g_LastRelease > (g_Divisor + 0.5) * g_Period)
            ++g_Late;
    }
    g_LastRelease = now;
}
