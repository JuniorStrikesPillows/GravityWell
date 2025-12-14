#pragma once

/// <summary>
/// A class to handle time change when doing simulation
/// </summary>
class Timer {
	//private attributes
	unsigned int prevTicks = 0;
	unsigned int currTicks = 0;

public:
	/// <summary>
	/// Constructor
	/// </summary>
	Timer() {}

	/// Destructor.
	~Timer() {}

	/// <summary>
	/// Start the timer
	/// </summary>
	void Start();

	/// <summary>
	/// Update the tick
	/// </summary>
	void UpdateFrameTicks();
	
	/// <summary>
	/// Calculate the delta time
	/// </summary>
	/// <returns>The time different between the previous tick and
	/// the current tick</returns>
	float GetDeltaTime() const;
	
	/// <summary>
	/// Calculate the amount of time the program should sleep (in milliseconds) 
	/// between frames in order to achieve a desired frames per second (fps) rate
	/// </summary>
	/// <param name="fps">The frame per second</param>
	/// <returns>The sleep time</returns>
	unsigned int GetSleepTime(const unsigned int fps) const;

};
