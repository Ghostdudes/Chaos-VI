/* Chaos VI's sound player (v0.14.5): miniaudio 0.11.26 (mackron, public domain or MIT-0) playing MP3, WAV and FLAC, with
   stb_vorbis 1.25 (Sean Barrett, public domain or MIT) for OGG. Both are in ..\audio-lib. Built once into its own object
   by build.bat; Chaos VI calls the two functions at the end. Sounds stream from their file (nothing is loaded whole), up
   to 16 at once; a finished one's slot is reused. The sound device is opened on the first play. */
#define MA_NO_ENCODING
#define MA_NO_GENERATION
#define STB_VORBIS_HEADER_ONLY
#include "../audio-lib/stb_vorbis.c"
#define MINIAUDIO_IMPLEMENTATION
#include "../audio-lib/miniaudio.h"
#undef STB_VORBIS_HEADER_ONLY
#include "../audio-lib/stb_vorbis.c"

#define CVI_SLOTS 16
static ma_engine g_engine;
static int g_state = 0; /* 0: not opened yet, 1: ready, -1: no sound device */
static ma_sound g_sound[CVI_SLOTS];
static int g_used[CVI_SLOTS];

/* 0: playing; -1: no sound device; -2: 16 already playing; -3: the file couldn't be opened or read. */
int cvi_audio_play(const wchar_t* path, float volume) {
    int i, slot = -1;
    if (g_state == 0) g_state = ma_engine_init(NULL, &g_engine) == MA_SUCCESS ? 1 : -1;
    if (g_state < 0) return -1;
    for (i = 0; i < CVI_SLOTS; ++i)
        if (g_used[i] && !ma_sound_is_playing(&g_sound[i])) {
            ma_sound_uninit(&g_sound[i]);
            g_used[i] = 0;
        }
    for (i = 0; i < CVI_SLOTS && slot < 0; ++i)
        if (!g_used[i]) slot = i;
    if (slot < 0) return -2;
    if (ma_sound_init_from_file_w(&g_engine, path, MA_SOUND_FLAG_STREAM | MA_SOUND_FLAG_NO_SPATIALIZATION, NULL, NULL,
                                  &g_sound[slot]) != MA_SUCCESS)
        return -3;
    ma_sound_set_volume(&g_sound[slot], volume < 0.f ? 0.f : volume > 1.f ? 1.f : volume);
    if (ma_sound_start(&g_sound[slot]) != MA_SUCCESS) {
        ma_sound_uninit(&g_sound[slot]);
        return -3;
    }
    g_used[slot] = 1;
    return 0;
}

/* v0.14.10: the sound device closed and its thread ended (it runs inside Chaos VI's code), before the plugin is
   unloaded: left running, it crashed the game on a plugin reload (Insert). Opened again on the next play. */
void cvi_audio_shutdown(void) {
    int i;
    for (i = 0; i < CVI_SLOTS; ++i)
        if (g_used[i]) {
            ma_sound_uninit(&g_sound[i]);
            g_used[i] = 0;
        }
    if (g_state == 1) ma_engine_uninit(&g_engine);
    g_state = 0;
}

/* Every sound stops. */
void cvi_audio_stop_all(void) {
    int i;
    for (i = 0; i < CVI_SLOTS; ++i)
        if (g_used[i]) {
            ma_sound_uninit(&g_sound[i]);
            g_used[i] = 0;
        }
}
