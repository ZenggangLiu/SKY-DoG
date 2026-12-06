/// Library headers
#include "Assert/RuntimeAssert.hpp"
#include "Common/CompilerDefines.hpp" /// BUILD_MODE
#include "SceneGraph/Camera/OrthogonalCamera.hpp"
#include "SceneGraph/Camera/PerspectiveCamera.hpp"
#include "SceneGraph/MarkerTypeDepot.hpp"
#include "SceneGraph/TransformMarker.hpp"
#include "Text/StaticString.hpp"
/// Self header
#include "SceneGraph/SceneObject.hpp"


SceneObject::MessageTableT SceneObject::ms_message_table;


MessageId
SceneObject::next_marker_message_id ()
{
    static MessageId current_message_id{ 1 };

    return MessageId{ current_message_id.value++ };
}


const RenderScene &
SceneObject::owner_scene () const
{
    return m_owner_scene;
}


RenderScene &
SceneObject::owner_scene ()
{
    return const_cast<RenderScene&>(((const SceneObject*)this)->owner_scene());
}


const TransformMarker &
SceneObject::transform () const
{
    const TransformMarker * const transform_marker = find_marker<TransformMarker>();
    RUNTIME_ASSERT(transform_marker, "SceneObject has no TransformMarker!!");

    return *transform_marker;
}


TransformMarker &
SceneObject::transform ()
{
    return const_cast<TransformMarker&>(((const SceneObject*)this)->transform());
}


OrthogonalCamera *
SceneObject::add_orthogonal_camera (
    const float view_width,
    const float aspect_ratio,
    const float near_plane_dist,
    const float far_plane_dist)
{
    OrthogonalCamera * const camera_marker = add_marker<OrthogonalCamera>();
    if (camera_marker)
    {
        camera_marker->set_view_volume_width(view_width);
        camera_marker->set_aspect_ratio(aspect_ratio);
        camera_marker->set_near_plane_distance(near_plane_dist);
        camera_marker->set_far_plane_distance(far_plane_dist);
    }

    return camera_marker;
}


PerspectiveCamera *
SceneObject::add_perspective_camera (
    const float fov_degrees,
    const float aspect_ratio,
    const float near_plane_dist)
{
    PerspectiveCamera * const camera_marker = add_marker<PerspectiveCamera>();
    if (camera_marker)
    {
        camera_marker->set_field_of_view(fov_degrees);
        camera_marker->set_aspect_ratio(aspect_ratio);
        camera_marker->set_near_plane_distance(near_plane_dist);
    }

    return camera_marker;
}


void
SceneObject::register_message_observer (
    const MessageId       message_id,
    ObjectMarker * const  marker_objc,
    const MessageFunction message_func)
{
    /// 创建Message Key
    const MessageKey msg_key(this, message_id);
    /// 查找是否有监听器注册在此Id上
    const MessageTableT::iterator observer_list = ms_message_table.find(msg_key);
    if (observer_list == ms_message_table.end())
    {
        MessageObserverInfoListT new_list;
        new_list.push_back(MessageObserverInfo(marker_objc, message_func));
        ms_message_table.emplace(msg_key, new_list);
    }
    /// 有监听器注册在此Id上: 确保监听器不可以重复注册
    else
    {
        MessageObserverInfoListT & registered_observers = observer_list->second;
#if (BUILD_MODE == DEBUG_BUILD_MODE)
        for (const auto & observer : registered_observers)
        {
            RUNTIME_ASSERT(observer.marker_objc != marker_objc,
                           "Double message observer registration!!");
        }
#endif
        registered_observers.push_back(MessageObserverInfo(marker_objc, message_func));
    }
}


void
SceneObject::remove_message_observer (
    const MessageId      message_id,
    ObjectMarker * const marker_objc)
{
    /// 创建Message Key
    const MessageKey msg_key(this, message_id);
    /// 查找是否有注册的监听器
    const MessageTableT::iterator observer_list = ms_message_table.find(msg_key);
    if (observer_list == ms_message_table.end())
    {
        RUNTIME_ASSERT(false, "The message observer is not registered!!");
    }
    else
    {
        MessageObserverInfoListT & registered_observers = observer_list->second;
        for (MessageObserverInfoListT::iterator observer = registered_observers.begin();
             observer != registered_observers.end(); ++observer)
        {
            if (observer->marker_objc == marker_objc)
            {
                registered_observers.erase(observer);
                if (registered_observers.empty())
                {
                    ms_message_table.erase(msg_key);
                }
                return;
            }
        }
        RUNTIME_ASSERT(false, "The message observer is not registered!!");
    }
}


void
SceneObject::trigger_message (
    const MessageId message_id)
{
    /// 创建Message Key
    const MessageKey msg_key(this, message_id);
    /// 查找是否有注册的监听器
    const MessageTableT::const_iterator observer_list = ms_message_table.find(msg_key);
    if (observer_list != ms_message_table.end())
    {
        for (auto & observer : observer_list->second)
        {
            observer.message_func(message_id, observer.marker_objc);
        }
    }
}


SceneObject::SceneObject (
    RenderScene * const owner_scene,
    SceneObject * const father_object)
:
    m_owner_scene(*owner_scene),
    m_self_name_id(StaticString::get_empty_string_id()),
    m_tag_name_id(StaticString::get_empty_string_id()),
    m_layer_id(0),
    m_is_enabled(true)
{
    TransformMarker * const transform_marker = add_marker<TransformMarker>();
    if (father_object)
    {
        father_object->transform().attach(*transform_marker);
    }
}


SceneObject::~SceneObject ()
{
    /// 使用MarkerTypeDepot来销毁所有属性
    for (auto marker : m_marker_list)
    {
        MarkerTypeDepot::ref().destroy_marker(marker->m_marker_name_id, marker);
    }
    m_marker_list.clear();
}


const ObjectMarker *
SceneObject::find_marker_with_nameid (
    const StaticStringIdT name_id) const
{
    /// LightMarker * const first_light = scene_object->find_marker<LightMarker>();
    /// --> find_marker_with_nameid(LightMarker::MarkerTypeInfo::name_id)
    ///
    const ObjectMarker * found_marker = nullptr;

    if (name_id.is_valid())
    {
        /// 遍历当前SceneObject的所有Marker, 检查是否为指定类型(ISA)
        for (const auto marker : m_marker_list)
        {
            const MarkerTypeInfo * const marker_type_info =
                MarkerTypeDepot::ref().type_info(marker->m_marker_name_id);
            if (marker_type_info)
            {
                if (marker_type_info->isa(name_id))
                {
                    found_marker = marker;
                    break;
                }
            }
            else
            {
                RUNTIME_ASSERT(false, "Current marker does not have a type info!!");
                break;
            }
        }
    }
    else
    {
        RUNTIME_ASSERT(false, "Given marker does not have a valid name!!");
    }

    return found_marker;
}


ObjectMarker *
SceneObject::find_marker_with_nameid (
    const StaticStringIdT name_id)
{
    return const_cast<ObjectMarker*>(
        ((const SceneObject*)this)->find_marker_with_nameid(name_id));
}


ObjectMarker *
SceneObject::add_marker_with_nameid (
    const StaticStringIdT name_id)
{
    /// SpotLight * const new_light = scene_object->add_marker<SpotLight>();
    /// --> add_marker_with_nameid(SpotLight::MarkerTypeInfo::name_id)
    ///
    /// 新创建的Marker实例
    ObjectMarker * new_marker = nullptr;

    /// 获取准备添加的Marker类型信息
    const MarkerTypeInfo * type_info = MarkerTypeDepot::ref().type_info(name_id);
    if (type_info)
    {
        bool can_create_marker = true;
        while (type_info)
        {
            /// 先判断当前SceneObject是否有指定类型(ISA)的Marker
            ObjectMarker * const existing_marker =
                find_marker_with_nameid(type_info->marker_name_id());
            /// 如果有指定类型的Marker: 判断是否指定类型支持多个Marker实例
            if (existing_marker)
            {
                can_create_marker = type_info->support_multiple();
                break;
            }
            else
            {
                /// 检查当前SceneObject的所有Marker, 是否为指定类型子类的类型(ISA(SUPER))
                type_info = type_info->super_type_info();
            }
        }

        if (can_create_marker)
        {
            /// 创建新的Marker实例
            new_marker = MarkerTypeDepot::ref().create_marker(*this, name_id);
            RUNTIME_ASSERT(new_marker, "Can not create a new marker!!");
            if (new_marker)
            {
                m_marker_list.push_back(new_marker);
            }
        }
    }
    else
    {
        RUNTIME_ASSERT(false, "Given marker does not have a type info!!");
    }
    return new_marker;
}
