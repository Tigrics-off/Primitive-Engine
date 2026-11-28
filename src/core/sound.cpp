#include "sound.hpp"
#include "objects/object.hpp"
#include "utils/debug.hpp"
#include "utils/placeholders.hpp"
#include <filesystem>

audio::audio
(
    ma_engine& eng,
    const std::string& path,
    float volume,
    float min_distance,
    float max_distance
)
    : _eng(eng),
    _path(path),
    _volume(volume),
    _min_di(min_distance),
    _max_di(max_distance)
{
    if (!std::filesystem::exists(path))
    {
        debug::warn("Failed load sound {}. He will replaced in debug", path);
        if (std::filesystem::exists(PLACEHOLDER_SOUND))
            _path = PLACEHOLDER_SOUND;
        else
            debug::error("failed load debug sound");
    }

    if
    (
        ma_sound_init_from_file
        (
            &_eng, 
            _path.c_str(), 
            0, 
            nullptr, 
            nullptr, 
            &_sound
        )
    )
    {
        debug::error("Failed init sound {}", _path);
    }

    ma_sound_set_position
    (
        &_sound, 
        this->_pos.x, 
        this->_pos.y, 
        this->_pos.z
    );
    ma_sound_set_spatialization_enabled(&_sound, true);
    ma_sound_set_min_distance(&_sound, _min_di);
    ma_sound_set_max_distance(&_sound, _max_di);
    ma_sound_set_volume(&_sound, _volume);
    ma_sound_set_rolloff(&_sound, 1.f);
    ma_sound_set_looping(&_sound, false);
}
audio::~audio()
{
    ma_sound_stop(&_sound);
    ma_sound_uninit(&_sound);
}

void audio::play()
{
    ma_sound_seek_to_pcm_frame(&_sound, 0);
    ma_sound_start(&_sound);
}
void audio::set_volume(float vol)
{
    _volume = vol;
    ma_sound_set_volume(&_sound, _volume);
}

void audio::set_pos(const glm::vec3& pos) 
{
    object::set_pos(pos);
    ma_sound_set_position(&_sound, _pos.x, _pos.y, _pos.z);
}
void audio::set_pos(float x, float y, float z)
{
    object::set_pos(x, y, z);
    ma_sound_set_position(&_sound, _pos.x, _pos.y, _pos.z);
}

void audio::translate(const glm::vec3& pos)
{
    object::translate(pos);
    ma_sound_set_position(&_sound, _pos.x, _pos.y, _pos.z);
}
void audio::translate(float x, float y, float z)
{
    object::translate(x, y, z);
    ma_sound_set_position(&_sound, _pos.x, _pos.y, _pos.z);
}

music::music(ma_engine& eng, const std::string& path, float volume)
    : _eng(eng),
    _path(path),
    _volume(volume)
{
    if (!std::filesystem::exists(path))
    {
        debug::warn("Failed load music \"{}\". He will replaced in debug", path);
        if (std::filesystem::exists(PLACEHOLDER_MUSIC))
            _path = PLACEHOLDER_MUSIC;
        else
            debug::error("failed load debug music");
    }

    if
    (
        ma_sound_init_from_file
        (
            &_eng, 
            _path.c_str(), 
            0, 
            nullptr, 
            nullptr, 
            &_sound
        )
    )
    {
        debug::error("Failed init music \"{}\"", _path);
    }

    ma_sound_set_spatialization_enabled(&_sound, false);
    ma_sound_set_volume(&_sound, _volume);
    ma_sound_set_looping(&_sound, true);
}
music::~music()
{
    ma_sound_stop(&_sound);
    ma_sound_uninit(&_sound);
}

void music::play()
{
    ma_sound_seek_to_pcm_frame(&_sound, 0);
    ma_sound_start(&_sound);
}
void music::set_volume(float vol)
{
    _volume = vol;
    ma_sound_set_volume(&_sound, _volume);
}