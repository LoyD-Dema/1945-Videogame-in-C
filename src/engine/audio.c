#include "raylib.h"
#include "my_collection.h"
#include "string.h"
#include "audio.h"

float __volume;
static const char* AUDIO_PATH = "resources/audio/";

void InitAudio()
{
    __volume = 0.8f;
    UnMute();
}

Sound LoadAudioSound(const char* name)
{
    return LoadSound(TextFormat("%s%s.wav", AUDIO_PATH, name));
}

Music LoadAudioMusic(const char* name)
{
    return LoadMusicStream(TextFormat("%s%s.mp3", AUDIO_PATH, name));
}

void Mute()
{
    SetMasterVolume(0);
}

void UnMute()
{
    SetMasterVolume(__volume);
}
