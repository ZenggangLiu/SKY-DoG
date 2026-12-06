/// Library headers
#include "Assert/RuntimeAssert.hpp"
#include "SceneGraph/MarkerTypeDepot.hpp"
/// Self header
#include "SceneGraph/MarkerTypeInfo.hpp"


MarkerTypeInfo::MarkerTypeInfo (
#if (BUILD_MODE == DEBUG_BUILD_MODE)
    const char * const    marker_name,
#else
    const StaticStringIdT marker_name_id,
#endif
    CSuperMarkerInfoPtrT  super_info,
    const CreateFuncPtr   create_func,
    const DestroyFuncPtr  destroy_func,
    const bool            support_multiple)
:
    m_super_type(super_info),
    m_create_func(create_func),
    m_destroy_func(destroy_func),
#if (BUILD_MODE == DEBUG_BUILD_MODE)
    m_marker_name(marker_name),
#else
    m_marker_name_id(marker_name_id),
#endif
    m_support_multiple(support_multiple)
{
#if (BUILD_MODE == DEBUG_BUILD_MODE)
    const StaticStringIdT marker_name_id = m_marker_name.id();
#endif
    /// 注册此类型
    MarkerTypeDepot::ref().register_type(marker_name_id, *this);
}


bool
MarkerTypeInfo::isa (
    const StaticStringIdT exp_type_name_id) const
{
    /// SpotLight::MarkerTypeInfo::isa(LightMarker)
    /// ObjectMarker <-- LightMarker <-- RangedLight <-- SpotLight
    ///
    const MarkerTypeInfo * testing_type = this;
    while (testing_type)
    {
        /// 同一类型
        if (testing_type->marker_name_id() == exp_type_name_id)
        {
            return true;
        }
        /// 尝试检查父类型
        else
        {
            testing_type = testing_type->m_super_type;
        }
    }
    return false;
}


bool
MarkerTypeInfo::is_abstract () const
{
    return m_create_func == nullptr || m_destroy_func == nullptr;
}


const MarkerTypeInfo *
MarkerTypeInfo::super_type_info () const
{
    return m_super_type;
}


CreateFuncPtr
MarkerTypeInfo::create_function () const
{
    return m_create_func;
}


DestroyFuncPtr
MarkerTypeInfo::destroy_function () const
{
    return m_destroy_func;
}


#if (BUILD_MODE == DEBUG_BUILD_MODE)
StaticStringIdT
MarkerTypeInfo::marker_name_id() const
{
    return m_marker_name.id();
}
#else
StaticStringIdT
MarkerTypeInfo::marker_name_id () const
{
    return m_marker_name_id;
}
#endif


bool
MarkerTypeInfo::support_multiple () const
{
    /// 确保m_support_multiple设置正确:
    /// - 如果SuperType::m_support_multiple为FALSE, 此处必须为FALSE
    RUNTIME_ASSERT(m_super_type == nullptr          || /// 无SuperType
                   m_super_type->support_multiple() || /// SuperType::support_multi为TRUE
                   m_support_multiple == false,        /// 自己的support_multi为FALSE
                   "A Marker type can not support multiple instances when "
                   "its super type does not!!");

    return m_support_multiple;
}
