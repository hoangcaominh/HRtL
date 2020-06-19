#pragma once

#include <fstream>
#include <Windows.h>

class Replay
{
public:
	Replay(const char* filename, bool replaymode);
	Replay(const Replay&) = delete;
	Replay& operator= (const Replay&) = delete;
	~Replay();

	struct KEYSTATE
	{
		unsigned char keycode;
		bool is_pressed;
	};

	bool IsReplayMode();
	void Read();
	void Write(KEYSTATE& key);
	void Write(unsigned char keycode, bool is_pressed);
private:
	std::fstream file;
	bool is_replay_mode;
	KEYSTATE temp;
	INPUT send;
};