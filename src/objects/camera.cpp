#include "camera.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_transform.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/trigonometric.hpp"
#include "graphics/shader.hpp"
#include "object.hpp"

glm::vec3 camera::front() const
{
    const float yaw = glm::radians(_rot.y);
    const float pitch = glm::radians(_rot.x);

    glm::vec3 dir;
    dir.x = std::cos(yaw) * std::cos(pitch);
    dir.y = std::sin(pitch);
    dir.z = std::sin(yaw) * std::cos(pitch);
    return glm::normalize(dir);
}
glm::vec3 camera::up() const
{
    const glm::vec3 f = front();
    const glm::vec3 world_up{0.f, 1.f, 0.f};
    const glm::vec3 right = glm::normalize(glm::cross(f, world_up));
    return glm::normalize(glm::cross(right, f));
}


void camera::sync_params()
{
    const glm::vec3 f = front();
    const glm::vec3 u = up();

    ma_engine_listener_set_position(&_engine, 0, _pos.x, _pos.y, _pos.z);
    ma_engine_listener_set_direction(&_engine, 0, f.x, f.y, f.z);
    ma_engine_listener_set_world_up(&_engine, 0, u.x, u.y, u.z);

    glm::mat4 new_view{1}, new_proj{1};

    new_view = glm::rotate(new_view, glm::radians(-_rot.x), glm::vec3(1, 0, 0));
    new_view = glm::rotate(new_view, glm::radians(-_rot.y), glm::vec3(0, 1, 0));
    new_view = glm::rotate(new_view, glm::radians(-_rot.z), glm::vec3(0, 0, 1));

    new_view = glm::translate(new_view, -_pos);

    view = new_view;
    proj = glm::perspective(glm::radians(_fov), _aspect, _near, _far);
}

camera::camera(ma_engine& engine, float fov, float aspect, float near, float far)
    : _engine(engine), 
    _fov(fov), _aspect(aspect), 
    _near(near), _far(far)
{
    this->set_pos(0, 0, 3);
}

float camera::fov() const
    {return _fov;}
float camera::aspect() const
    {return _aspect;}
float camera::near() const
    {return _near;}
float camera::far() const
    {return _far;}


void camera::set_pos(const glm::vec3& pos)
{
    object::set_pos(pos);
    sync_params();
}
void camera::set_pos(float x, float y, float z)
{
    object::set_pos(x, y, z);
    sync_params();
}
void camera::translate(const glm::vec3& pos)
{
    object::translate(pos);
    sync_params();
}
void camera::translate(float x, float y, float z)
{
    object::translate(x, y, z);
    sync_params();
}
void camera::set_rot(const glm::vec3& rot)
{
    object::set_rot(rot);
    sync_params();
}
void camera::set_rot(float x, float y, float z)
{
    object::set_rot(x, y, z);
    sync_params();
}
void camera::rotate(const glm::vec3& rot)
{
    object::rotate(rot);
    sync_params();
}
void camera::rotate(float x, float y, float z)
{
    object::rotate(x, y, z);
    sync_params();
}
void camera::set_scale(const glm::vec3& scale)
{
    object::set_scale(scale);
    sync_params();
}
void camera::set_scale(float x, float y, float z)
{
    object::set_scale(x, y, z);
    sync_params();
}
void camera::size(const glm::vec3& scale)
{
    object::size(scale);
    sync_params();
}
void camera::size(float x, float y, float z)
{
    object::size(x, y, z);
    sync_params();
}

void camera::set_fov(float fov)
{
    _fov = fov;
    sync_params();
}
void camera::set_aspect(float x, float y)
{
    _aspect = x/y;
    sync_params();
}
void camera::set_near(float near)
{
    _near = near;
    sync_params();
}
void camera::set_far(float far)
{
    _far = far;
    sync_params();
}

void camera::render(shaders& shader)
{
    shader.set_mat4("u_view", view);
    shader.set_mat4("u_proj", proj);
}