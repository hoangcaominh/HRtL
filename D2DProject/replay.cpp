#include "pch.h"
#include "replay.h"

Replay::Replay(const char* filename, bool replaymode) : is_replay_mode(replaymode)
{
	if (replaymode)
	{
		file.open(filename, std::ios::binary | std::ios::in);
	}
	else
	{
		file.open(filename, std::ios::binary | std::ios::out);
	}

	temp = {};
	send = {};
	send.type = INPUT_KEYBOARD;
}

Replay::~Replay()
{
	if (file.is_open())
	{
		file.close();
	}
}

bool Replay::IsReplayMode()
{
	return is_replay_mode;
}

void Replay::Read()
{
	if (file.eof())
	{
		send = {};
		SendInput(1, &send, sizeof(INPUT));
		return;
	}

	file.read(reinterpret_cast<char*>(&temp), sizeof(temp));
	if (temp.keycode > 0)
	{
		send.ki.wVk = temp.keycode;
		send.ki.dwFlags = (temp.is_pressed) ? 0 : KEYEVENTF_KEYUP;
		SendInput(1, &send, sizeof(INPUT));
	}
}

void Replay::Write(KEYSTATE& key)
{
	file.write(reinterpret_cast<char*>(&key), sizeof(key));
}

void Replay::Write(unsigned char keycode, bool is_pressed)
{
	KEYSTATE keystate = { keycode, is_pressed };
	Write(keystate);
}
