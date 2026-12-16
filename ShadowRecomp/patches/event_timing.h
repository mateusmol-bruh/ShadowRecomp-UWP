#pragma once

#include <algorithm>
#include <cstdint>

struct EventTiming
{
	uint32_t clip = 0;
	double pendingSeconds = 0.0;

	float Advance(uint32_t currentClip, float elapsed, bool paused)
	{
		if (clip != currentClip || paused)
		{
			clip = currentClip;
			pendingSeconds = 0.0;
		}
		if (!(elapsed > 0.0f))
			return 0.0f;
		// A gameplay pause can coexist with a running event. Keep its normal
		// timing but never queue the paused interval for catch-up.
		if (paused)
			return std::min(elapsed, 1.0f);

		// Keep the existing one-second limit for a single animation update.
		// Recover time lost to a stall over subsequent frames while audio runs.
		const double step = std::min(1.0, elapsed + std::min(pendingSeconds, 0.1));
		pendingSeconds += elapsed - step;
		return static_cast<float>(step);
	}
};
