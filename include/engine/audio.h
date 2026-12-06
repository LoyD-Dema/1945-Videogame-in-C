#ifndef AUDIO_H
#define AUDIO_H

void InitAudio();
Sound LoadAudioSound(const char* name);
Music LoadAudioMusic(const char* name);
void Mute();
void UnMute();

#endif // AUDIO_H