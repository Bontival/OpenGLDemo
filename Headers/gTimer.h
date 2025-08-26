#include "../Headers/Dependencies.h"
#pragma once

#ifndef GAMEgTimer_H
#define GAMEgTimer_H

class gTimer
{
public:
	gTimer();

	float TotalTime()const; // in seconds
	float DeltaTime()const; // in seconds
	// long long TotalTimeInt64()const;

	void Reset(); // Call before message loop.
	void Start(); // Call when unpaused.
	void Stop();  // Call when paused.
	void Tick();  // Call every frame.

private:
	double mSecondsPerCount;
	double mDeltaTime;
	
	std::chrono::steady_clock::duration mPausedTime;

	std::chrono::time_point<std::chrono::steady_clock> mBaseTime;
	std::chrono::time_point<std::chrono::steady_clock> mStopTime;
	std::chrono::time_point<std::chrono::steady_clock> mPrevTime;
	std::chrono::time_point<std::chrono::steady_clock> mCurrTime;

	bool mStopped;
};

#endif // GAMEgTimer_H