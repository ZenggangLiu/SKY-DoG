/***************************************************************************************
                                                                                        
        *          .               *                              .               *     
        ███████╗██╗  ██╗██╗   ██╗        ██████╗  ██████╗  ██████╗         *            
        ██╔════╝██║ ██╔╝╚██╗ ██╔╝        ██╔══██╗██╔═══██╗██╔════╝                      
        ███████╗█████╔╝  ╚████╔╝         ██║  ██║██║   ██║██║  ███╗        .            
        ╚════██║██╔═██╗   ╚██╔╝          ██║  ██║██║   ██║██║   ██║                     
        ███████║██║  ██╗    ██║           ██████╔╝╚██████╔╝╚██████╔╝         *          
        ╚══════╝╚═╝  ╚═╝    ╚═╝           ╚═════╝  ╚═════╝  ╚═════╝                     
                                                                                        
        <~~~               .        SKY Dog Game                      ~~~>        *     
                                Real-Time | Cross-Platform           .                  
----------------------------------------------------------------------------------------
                                                                                        
                                  ,,                                                    
                  __           o-°°|\_____/)                                            
    Author:   (___()'`; Zee...  \_/|_)     )                                            
              /,    /`             \  __  /                                             
              \\"--\\              (_/ (_/                                              
    Created:  5/12/26  @  2:56 PM
    FileName: MarkerTypeInfo.hpp @ RedSoUL Project
    History:
             - created by: 5/12/26: Zenggang LIU
                                                                                        
***************************************************************************************/


#pragma once


/// Library headers
#include "Common/CompilerDefines.hpp" /// BUILD_MODE
#include "Text/StaticStringId.hpp"
#include "Text/StaticString.hpp"


class ObjectMarker;
class SceneObject;


/// 物体属性(ObjectMarker)的创建函数
///
/// @param[in]  marker_owner
///     Marker的所有者
/// @return
///     SUCCESS, 新创建的ObjectMarker实例
///     FAILED,  nullptr
typedef ObjectMarker * (*CreateFuncPtr)(SceneObject & marker_owner);

/// 物体属性(ObjectMarker)的销毁函数
///
/// @param[in]  marker_object
///     Marker的实例
typedef bool (*DestroyFuncPtr)(ObjectMarker * & marker_object);


/// 物体属性(ObjectMarker)类型信息
///
class MarkerTypeInfo
{
public:
    using CSuperMarkerInfoPtrT = const MarkerTypeInfo * const;

    MarkerTypeInfo (
#if (BUILD_MODE == DEBUG_BUILD_MODE)
    const char * const    marker_name,
#else
    const StaticStringIdT marker_name_id,
#endif
    CSuperMarkerInfoPtrT  super_info,
    const CreateFuncPtr   create_func,
    const DestroyFuncPtr  destroy_func,
    const bool            support_multiple);

    /// 检查当前类型是否为指定类型/类型的子类
    ///
    /// @param[in]  exp_type_name_id
    ///     期待的类型名称Id
    bool
    isa (
        const StaticStringIdT exp_type_name_id) const;

    /// 检查当前类型是否为抽象类型信息(即, 无创建/销毁函数)
    bool
    is_abstract () const;

    /// 获取父类型的信息
    ///
    /// @return
    ///     nullptr, 如果当前类型为根类型(ROOT ObjectMarker)
    const MarkerTypeInfo *
    super_type_info () const;

    CreateFuncPtr
    create_function () const;

    DestroyFuncPtr
    destroy_function () const;

    StaticStringIdT
    marker_name_id () const;

    /// 检查是否允许创建多个实例
    bool
    support_multiple () const;


private:
    /// 父类型的信息
    // NOTE: it can be NULL
    CSuperMarkerInfoPtrT  m_super_type;
    /// Abstract类型: Create/Destroy Function为NULL
    // NOTE: it can be NULL
    const CreateFuncPtr   m_create_func;
    const DestroyFuncPtr  m_destroy_func;
#if (BUILD_MODE == DEBUG_BUILD_MODE)
    const StaticString    m_marker_name;
#else
    const StaticStringIdT m_marker_name_id;
#endif
    /// 标记SceneObject是否允许创建多个当前类型的实例
    // NOTE: 如果SuperType::m_support_multiple为FALSE, 此处必须为FALSE
    const bool            m_support_multiple;
};


/// 声明ObjectMarker类型信息
#define DECLARE_MARKER_TYPE_INFO() \
    static const MarkerTypeInfo ms_type_info;
