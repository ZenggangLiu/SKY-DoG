/// System headers
#include <algorithm> /// std::find
#include <new>
/// Library headers
#include "Assert/RuntimeAssert.hpp"
#include "Memory/BlockAllocator.hpp"
#include "SceneGraph/Camera/OrthogonalCamera.hpp"
#include "SceneGraph/Camera/PerspectiveCamera.hpp"
#include "SceneGraph/Geometry/GeometryData.hpp"
#include "SceneGraph/Light/PointLight.hpp"
#include "SceneGraph/Light/SpotLight.hpp"
#include "SceneGraph/Light/SunLight.hpp"
#include "SceneGraph/SceneObject.hpp"
#include "SceneGraph/TransformMarker.hpp"
/// Self header
#include "SceneGraph/RenderScene.hpp"


/// 全局的唯一的当前(活跃的)关卡
static RenderScene * g_active_scene = nullptr;


RenderScene *
RenderScene::active_scene ()
{
    return g_active_scene;
}


RenderScene *
RenderScene::create_empty_scene ()
{
    RenderScene * const empty_scene = new (std::nothrow) RenderScene();
    if (empty_scene)
    {
        /// 如果有Active Scene, 先销毁它
        if (g_active_scene)
        {
            delete g_active_scene;
        }

        g_active_scene = empty_scene;
    }
    return empty_scene;
}


SceneObject *
RenderScene::create_object (
    SceneObject * const father)
{
    /// 首先: 申请内存
    void * const new_object =
        BlockAllocator<SceneObject, INIT_SCENEOBJECT_COUNT>::ref().allocate();
    if (new_object)
    {
        /// 其次: 构建实例
        new(new_object) SceneObject(this, father);
        /// 最后: 加入列表
        m_object_list.push_back((SceneObject*)new_object);
    }

    return (SceneObject*)new_object;
}


void
RenderScene::destroy_object (
    SceneObject *& scene_object)
{
    if (scene_object)
    {
        const auto found_object =
            std::find(m_object_list.begin(), m_object_list.end(), scene_object);
        /// 有效实例
        if (found_object != m_object_list.end())
        {
            // FIXED: 如下行为:
            // 先创建对象A, 再创建对象B. 在m_object_list中, A在B前方保存.
            // 将A设置为B的子对象
            // 销毁B时, B的析构函数先销毁并移除A
            // 由于A位于B前方, found_object为对B的参考. 移除A会使found_object迭代器失效
            // 随后的m_object_list.erase(found_object)产生未定义行为
            // 因此在调用析构器之前先操作m_object_list

            SceneObject * const destroying_object = scene_object;
            /// 首先: 保存待销毁实例并清除外部参考
            scene_object = nullptr;
            /// 其次: 移除列表
            m_object_list.erase(found_object);
            /// 然后: 调用析构函数
            destroying_object->~SceneObject();
            /// 最后: 释放内存
            BlockAllocator<SceneObject, INIT_SCENEOBJECT_COUNT>::ref().deallocate(
                destroying_object);
        }
    }
}


void
RenderScene::set_main_camera (
    SceneObject & camera_object)
{
    const auto found_camera_object =
        std::find(m_camera_list.begin(), m_camera_list.end(), &camera_object);
    if (found_camera_object != m_camera_list.end())
    {
        m_main_camera = &camera_object;
    }
    else
    {
        RUNTIME_ASSERT(false, "The given camera object is not in the camera list!!");
    }
}


void
RenderScene::render ()
{
    if (m_main_camera)
    {

    }
}


RenderScene::RenderScene ()
:
    m_main_camera(nullptr)
{

}


RenderScene::~RenderScene ()
{
    destroy_all_objects();

    /// 移除全局参考
    if (g_active_scene == this)
    {
        g_active_scene = nullptr;
    }
}


void
RenderScene::register_camera (
    SceneObject & camera_object)
{
    // NOTE: 由于register_camera()由CameraMarker的构造器调用,
    //       但是register_camera()使用find_marker()来验证相机,
    //       但SceneObject要等构造完成后才把对应类型的Marker加入m_marker_list
    //       因此ASSERT永远触发
    // RUNTIME_ASSERT(camera_object.find_marker<OrthogonalCamera>() ||
    //                camera_object.find_marker<PerspectiveCamera>(),
    //                "No an camera object!!");

    // NOTE: 可以保证参数带有CameraMarker(由CameraMarker构造器使用)
    RUNTIME_ASSERT(std::find(
                       m_camera_list.begin(), m_camera_list.end(),
                       &camera_object) == m_camera_list.end(),
                   "Same camera object can not be inserted into "
                   "the camera list more than once!!");
    m_camera_list.push_back(&camera_object);
}


void
RenderScene::unregister_camera (
    SceneObject & camera_object)
{
    // NOTE: 可以保证参数带有CameraMarker(由CameraMarker析构器使用)
    RUNTIME_ASSERT(std::find(
                       m_camera_list.begin(), m_camera_list.end(),
                       &camera_object) != m_camera_list.end(),
                   "The given camera object is not in the camera list!!");

    const auto found_camera_object =
        std::find(m_camera_list.begin(), m_camera_list.end(), &camera_object);
    if (found_camera_object != m_camera_list.end())
    {
        if (m_main_camera == &camera_object)
        {
            m_main_camera = nullptr;
        }
        m_camera_list.erase(found_camera_object);
    }
}


void
RenderScene::register_geometry_data (
    SceneObject & geometry_object)
{
    // NOTE: 可以保证参数带有GeometryData Marker(由GeometryData Marker构造器使用)
    RUNTIME_ASSERT(std::find(
                       m_geometry_list.begin(), m_geometry_list.end(),
                       &geometry_object) == m_geometry_list.end(),
                   "Same geometry object can not be inserted into "
                   "the geometry list more than once!!");
    m_geometry_list.push_back(&geometry_object);
}


void
RenderScene::unregister_geometry_data (
    SceneObject & geometry_object)
{
    // NOTE: 可以保证参数带有GeometryData Marker(由GeometryData Marker析构器使用)
    RUNTIME_ASSERT(std::find(
                       m_geometry_list.begin(), m_geometry_list.end(),
                       &geometry_object) != m_geometry_list.end(),
                   "The given geometry object is not in the geometry list!!");

    const auto found_geometry_object =
        std::find(m_geometry_list.begin(), m_geometry_list.end(), &geometry_object);
    if (found_geometry_object != m_geometry_list.end())
    {
        m_geometry_list.erase(found_geometry_object);
    }
}


void
RenderScene::register_light (
    SceneObject & light_object)
{
    // NOTE: 可以保证参数带有LightMarker(由LightMarker构造器使用)
    RUNTIME_ASSERT(std::find(
                       m_light_list.begin(), m_light_list.end(),
                       &light_object) == m_light_list.end(),
                   "Same light object can not be inserted into "
                   "the light list more than once!!");
    m_light_list.push_back(&light_object);
}


void
RenderScene::unregister_light (
    SceneObject & light_object)
{
    // NOTE: 可以保证参数带有LightMarker(由LightMarker析构器使用)
    RUNTIME_ASSERT(std::find(
                       m_light_list.begin(), m_light_list.end(),
                       &light_object) != m_light_list.end(),
                   "The given light object is not in the light list!!");

    const auto found_light_object =
        std::find(m_light_list.begin(), m_light_list.end(), &light_object);
    if (found_light_object != m_light_list.end())
    {
        m_light_list.erase(found_light_object);
    }
}


void
RenderScene::register_toplevel_object (
    SceneObject & scene_object)
{
    RUNTIME_ASSERT(std::find(
                       m_toplevel_object_list.begin(),
                       m_toplevel_object_list.end(),
                       &scene_object) == m_toplevel_object_list.end(),
                   "Same scene object can not be inserted into "
                   "the toplevel list more than once!!");
    m_toplevel_object_list.push_back(&scene_object);
}


void
RenderScene::unregister_toplevel_object (
    SceneObject & scene_object)
{
    const auto found_toplevel_object =
        std::find(m_toplevel_object_list.begin(),
                  m_toplevel_object_list.end(),
                  &scene_object);
    RUNTIME_ASSERT(found_toplevel_object != m_toplevel_object_list.end(),
                   "The given scene object is not a toplevel object!!");

    if (found_toplevel_object != m_toplevel_object_list.end())
    {
        m_toplevel_object_list.erase(found_toplevel_object);
    }
}


void
RenderScene::destroy_all_objects ()
{
    /// 从列表尾至头依次销毁每个SceneObject: 使用创建时相反的顺序
    while (m_object_list.size() > 0)
    {
        destroy_object(m_object_list.back());
    }

    /// 清除List
    m_object_list.clear();
    m_camera_list.clear();
    m_geometry_list.clear();
    m_light_list.clear();
    m_toplevel_object_list.clear();

    m_main_camera = nullptr;
}
