#include "../Headers/gTimer.h"

gTimer::gTimer()
	: mSecondsPerCount(0.0), mDeltaTime(-1.0), mStopped(false), mPausedTime(std::chrono::nanoseconds::zero())
{
	std::chrono::time_point currTime = std::chrono::steady_clock::now();
	mBaseTime = currTime;
	mPrevTime = currTime;
	mCurrTime = currTime;
	mStopTime = currTime;
	// int64_t countsPerSec;
	// QueryPerformanceFrequency((LARGE_INTEGER*)&countsPerSec);
	// mSecondsPerCount = 1.0 / (double)countsPerSec;
}

// Returns the total time elapsed since Reset() was called, NOT counting any
// time when the clock is stopped.
float gTimer::TotalTime()const
{
	if (mStopped)
    {
		return std::chrono::duration<float>(mStopTime - mBaseTime - mPausedTime).count();
    } else
    {
        return std::chrono::duration<float>(mCurrTime - mBaseTime - mPausedTime).count();
    }
}

float gTimer::DeltaTime()const
{
	return (float)mDeltaTime;
}

void gTimer::Reset()
{
	// int64_t currTime;
    std::chrono::time_point currTime = std::chrono::steady_clock::now();

	mBaseTime = currTime;
	mPrevTime = currTime;
	mStopTime = currTime;
	mStopped = false;
	mPausedTime = std::chrono::nanoseconds::zero();
}

void gTimer::Start()
{
	// Accumulate the time elapsed between stop and start pairs.
	//
	//                     |<-------d------->|
	// ----*---------------*-----------------*------------> time
	//  mBaseTime       mStopTime        startTime     

	if (mStopped)
	{
		std::chrono::time_point currTime = std::chrono::steady_clock::now();
		mPausedTime += std::chrono::duration_cast<std::chrono::nanoseconds>(currTime - mStopTime);

		mPrevTime = currTime;
		mStopTime = std::chrono::time_point<std::chrono::steady_clock>();
		mStopped = false;
	}
}

void gTimer::Stop()
{
	if (!mStopped)
	{
		std::chrono::time_point currTime = std::chrono::steady_clock::now();
		mStopTime = currTime;
		mStopped = true;
	}
}

void gTimer::Tick()
{
	if (mStopped)
	{
		mDeltaTime = 0.0;
		return;
	}

	std::chrono::time_point currTime = std::chrono::steady_clock::now();
	mCurrTime = currTime;

	// Time difference between this frame and the previous.
	mDeltaTime = std::chrono::duration<double>(mCurrTime - mPrevTime).count();

	// Prepare for next frame.
	mPrevTime = mCurrTime;

	// Force nonnegative.  The DXSDK's CDXUTgTimer mentions that if the 
	// processor goes into a power save mode or we get shuffled to another
	// processor, then mDeltaTime can be negative.
	if (mDeltaTime < 0.0)
	{
		mDeltaTime = 0.0;
	}
}

