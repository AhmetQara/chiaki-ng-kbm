// SPDX-License-Identifier: LicenseRef-AGPL-3.0-only-OpenSSL
#ifndef CHIAKI_KBMDRIVING_H
#define CHIAKI_KBMDRIVING_H

#include <chiaki/controller.h>
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace KbmDriving
{
constexpr double SensitivityMin = 0.05;
constexpr double SensitivityMax = 40.0;
constexpr double FootSensitivity = 15.0;
constexpr double VehicleSensitivity = 16.0;
constexpr double AimSensitivity = 20.0;
constexpr double Deadzone = 0.05;

inline double Sensitivity(double value, double fallback)
{
	return std::isfinite(value) ? std::clamp(value, SensitivityMin, SensitivityMax) : fallback;
}

inline uint8_t Throttle(bool vehicle, bool accelerating, bool boost, uint8_t hold,
	int initial_percent, bool ramp, bool smooth, int duration_ms, int64_t elapsed_ms)
{
	if(!vehicle || (!accelerating && !hold))
		return 0;
	if(boost)
		return 255;
	double value = 0;
	if(accelerating)
	{
		value = std::clamp(initial_percent, 0, 100);
		if(ramp && elapsed_ms >= 0)
		{
			const double progress = std::clamp(double(elapsed_ms) / std::clamp(duration_ms, 500, 10000), 0.0, 1.0);
			if(smooth)
				value += (100.0 - value) * progress;
			else if(progress >= 1.0)
				value = 100.0;
		}
	}
	return std::max(hold, static_cast<uint8_t>(std::lround(value * 255.0 / 100.0)));
}

inline bool CancelHold(const ChiakiControllerState &state, bool braking, bool physical_input)
{
	const uint32_t cancel_buttons = CHIAKI_CONTROLLER_BUTTON_CROSS | CHIAKI_CONTROLLER_BUTTON_PYRAMID
		| CHIAKI_CONTROLLER_BUTTON_OPTIONS | CHIAKI_CONTROLLER_BUTTON_PS | CHIAKI_CONTROLLER_BUTTON_TOUCHPAD;
	return braking || physical_input || state.l2_state || (state.buttons & cancel_buttons);
}

struct InputState
{
	bool accelerating = false;
	bool braking = false;
	bool boost = false;
	bool horn = false;
	uint8_t held = 0;

	void Reset()
	{
		accelerating = braking = boost = horn = false;
		held = 0;
	}

	bool Cancel(const ChiakiControllerState &state, bool physical_input, bool interrupted)
	{
		if(!held || (!interrupted && !CancelHold(state, braking, physical_input)))
			return false;
		held = 0;
		return true;
	}
};

inline bool PhysicalInput(const ChiakiControllerState &state)
{
	// Ignore stick drift and sensor noise; deliberate controller use takes over.
	return state.buttons || state.l2_state || state.r2_state
		|| std::abs(int(state.left_x)) > 4096 || std::abs(int(state.left_y)) > 4096
		|| std::abs(int(state.right_x)) > 4096 || std::abs(int(state.right_y)) > 4096;
}

inline int MouseProfile(bool vehicle, bool aiming)
{
	return vehicle ? 1 : aiming ? 2 : 0;
}
}
#endif
