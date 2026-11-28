#pragma once
#include "objects/object.hpp"
#include <string>
#include <miniaudio.h>

class audio : public object
{
private:
    std::string _path;
    ma_engine& _eng;
    ma_sound _sound{};
    float
        _volume{1.0f},
        _min_di{0.1f},
        _max_di{10.f};
public:
    audio
    (
        ma_engine& eng,
        const std::string& path = "",
        float volume = 1.0f,
        float min_distance = 0.1f,
        float max_distance = 25.f
    );
    ~audio() override;

    audio(const audio&) = delete;
    audio& operator=(const audio&) = delete;

    void play();
    void set_volume(float vol);

    void set_pos(const glm::vec3& pos) override;
    void set_pos(float x, float y, float z) override;

    void translate(const glm::vec3& pos) override;
    void translate(float x, float y, float z) override;

    void render(shaders&) override {}
};

class music : public object
{
private:
    std::string _path;
    ma_engine& _eng;
    ma_sound _sound{};
    float _volume{1.0f};
public:
    music
    (
        ma_engine& eng,
        const std::string& path = "",
        float volume = 1.0f
    );
    ~music() override;

    music(const music&) = delete;
    music& operator=(const music&) = delete;

    void play();
    void set_volume(float vol);

    void render(shaders&) override {}
};